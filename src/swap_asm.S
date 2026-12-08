/*
 * swap_asm.S - the 8888 and 5551 pixel loops of the direct VRAM path, hand written (not compiled, so the compiler cannot reschedule it).
 *
 *   void uvc_swap_rows(struct uvc_swap_job *job);        struct layout below, must match main.c
 *   unsigned int uvc_wb_flush(void);                     drains the VFPU write buffer
 *
 * The converted pixels leave through the VFPU write buffer: sv.q ..., wb to the UNCACHED alias of the slot. That
 * path is a separate bus master (errata: "VFPU write buffer"), so the CPU's load/store unit and the D-cache are
 * not involved: no cache claim (0x18), no write-back (0x1B), no dirty line for the next VRAM miss to queue
 * behind, and nothing of the slot ever sits in the D-cache. The destination is never read.
 *
 * Stream layout. The pixel stream starts 12 bytes into the slot (behind the UVC header), so a 16-byte quad is
 * out of phase with the 4-pixel groups. Source line L (16 pixels p0..p15, already swapped to 0xFFRRGGBB) fills
 *     quad 0 = [c0 c1 c2 p0]   quad 1 = [p1..p4]   quad 2 = [p5..p8]   quad 3 = [p9..p12]
 * of output line L (64 bytes), where c0..c2 are p13..p15 of the previous line: the carry. It lives in s5..s7
 * between lines, rows and calls (job->carry). The very first carry of a frame is the 12-byte UVC header
 * {hdr0, 0, 0}, so the header goes out through the same quads and the cached header write is not needed.
 * After the last line of the frame the caller stores the final carry at words 0..2 of the line behind it.
 *
 * Per line: 16 loads (the only VRAM access; the first one can miss, the rest hit its 64-byte line), then per
 * pixel ins + wsbw + mtv, so 64 slots, + 4 sv.q,wb + vnop + 5 loop slots. The swap is two ALU instructions:
 *     ins   v1, x, 8, 24     v1 = (v1 & 0xFF) | (x << 8)      v1 bits 7..0 are 0xFF and nothing else writes them
 *     wsbw  x, v1            0xBBGGRRFF -> 0xFFRRGGBB
 * x = 0xAABBGGRR gives 0xFFRRGGBB: red and blue swapped, source alpha dropped, 0xFF alpha from v1's low byte.
 * Two pixels are interleaved through two work registers (v0, v1) so no ALU result is used by the next instruction.
 * VFPU registers: M000. c000 = s000..s003 (quad 0), c010 (quad 1), c020 (quad 2), c030 (quad 3). mtv moves the
 * raw bit pattern (no float conversion), sv.q stores it as is.
 *
 * Errata (VFPU 2.2, 2.4), the reasons for the instruction order:
 *   - after sv.q,wb the next VFPU instruction that writes a register file must be preceded by a vnop (the write
 *     buffer may be full and its stall is not honoured). The only VFPU writers here are the mtv of the next line,
 *     so a vnop follows the last sv.q of every line.
 *   - lv.s / lv.q after sv.q,wb need a vsync2. There is no lv anywhere: the source is read with CPU lw.
 *   - the write buffer is 8 entries deep; a line puts 4 in, and they drain while the next line's loads (the
 *     VRAM miss) run. If it is full, sv.q,wb stalls the pipeline; the debug counter cy[2] shows how much.
 *
 * struct uvc_swap_job (offsets used below):
 *    0 src      (const u32 *)  VRAM address of the first source row's first line (64-byte aligned)
 *    4 step     (int)          bytes from one source row to the next one (negative: the picture is sent flipped)
 *    8 dst      (u32 *)        UNCACHED alias of output line 0 of the first row (64-byte aligned)
 *   12 nrows    (unsigned)     rows (30 lines of 16 pixels each) to convert
 *   16 carry[3] (u32)          in: carry words c0..c2; out: the carry after the last line
 *   28 cy[3]    (u32)          out, debug build only: COP0 Count ticks of the phases of all the lines:
 *                                cy[0] the first 8 loads (the VRAM miss), cy[1] the swap + mtv + the other 8
 *                                loads, cy[2] the 4 sv.q,wb + vnop (the stalls of a full write buffer)
 *
 * Registers: a0 job/src line, a1 step, a2 dst, a3 rows left, v0/v1 swap work regs, t0..t7 data, s3 lines left
 * in the row, s4 first line of the row, s5..s7 carry. Debug: s0..s2 phase sums, t8/t9 timer samples.
 */
	.set	noreorder
	.set	nomacro
	.set	noat

	.text
	.align	6
	.globl	uvc_swap_rows
	.type	uvc_swap_rows, @function
	.ent	uvc_swap_rows
uvc_swap_rows:
	addiu	$sp, $sp, -40
	sw	$s0, 0($sp)
	sw	$s1, 4($sp)
	sw	$s2, 8($sp)
	sw	$s3, 12($sp)
	sw	$s4, 16($sp)
	sw	$s5, 20($sp)
	sw	$s6, 24($sp)
	sw	$s7, 28($sp)
	sw	$a0, 32($sp)		# the job, for the results
	lw	$s4, 0($a0)		# first line of the first row
	lw	$a1, 4($a0)
	lw	$a2, 8($a0)
	lw	$a3, 12($a0)
	lw	$s5, 16($a0)
	lw	$s6, 20($a0)
	lw	$s7, 24($a0)
	addu	$s0, $zero, $zero
	addu	$s1, $zero, $zero
	addu	$s2, $zero, $zero
	addiu	$v0, $zero, 255		# low byte 0xFF in both work registers for the whole call
	beq	$a3, $zero, 9f
	addiu	$v1, $zero, 255

2:					# one source row
	addu	$a0, $s4, $zero
	addiu	$s3, $zero, 30

1:					# one source line of 16 pixels
#if UVC_DEBUG
	mfc0	$t8, $9			# c0
#endif
	lw	$t0, 0($a0)
	lw	$t1, 4($a0)
	lw	$t2, 8($a0)
	lw	$t3, 12($a0)
	lw	$t4, 16($a0)
	lw	$t5, 20($a0)
	lw	$t6, 24($a0)
	lw	$t7, 28($a0)
#if UVC_DEBUG
	mfc0	$t9, $9			# c1
	subu	$t8, $t9, $t8
	addu	$s0, $s0, $t8
#endif
	mtv	$s5, S000		# carry: words 0..2 of the line (behind the vnop of the previous line)
	mtv	$s6, S001
	mtv	$s7, S002
	ins	$v1, $t0, 8, 24
	ins	$v0, $t1, 8, 24
	wsbw	$t0, $v1
	wsbw	$t1, $v0
	mtv	$t0, S003		# p0
	mtv	$t1, S010		# p1
	ins	$v1, $t2, 8, 24
	ins	$v0, $t3, 8, 24
	wsbw	$t2, $v1
	wsbw	$t3, $v0
	mtv	$t2, S011		# p2
	mtv	$t3, S012		# p3
	ins	$v1, $t4, 8, 24
	ins	$v0, $t5, 8, 24
	wsbw	$t4, $v1
	wsbw	$t5, $v0
	mtv	$t4, S013		# p4
	mtv	$t5, S020		# p5
	ins	$v1, $t6, 8, 24
	ins	$v0, $t7, 8, 24
	wsbw	$t6, $v1
	wsbw	$t7, $v0
	mtv	$t6, S021		# p6
	mtv	$t7, S022		# p7
	lw	$t0, 32($a0)
	lw	$t1, 36($a0)
	lw	$t2, 40($a0)
	lw	$t3, 44($a0)
	lw	$t4, 48($a0)
	lw	$t5, 52($a0)
	lw	$t6, 56($a0)
	lw	$t7, 60($a0)
	ins	$v1, $t0, 8, 24
	ins	$v0, $t1, 8, 24
	wsbw	$t0, $v1
	wsbw	$t1, $v0
	mtv	$t0, S023		# p8
	mtv	$t1, S030		# p9
	ins	$v1, $t2, 8, 24
	ins	$v0, $t3, 8, 24
	wsbw	$t2, $v1
	wsbw	$t3, $v0
	mtv	$t2, S031		# p10
	mtv	$t3, S032		# p11
	ins	$v1, $t4, 8, 24
	ins	$v0, $t5, 8, 24
	wsbw	$t4, $v1
	wsbw	$s5, $v0		# p13 -> carry (its mtv already happened at the top of this line)
	mtv	$t4, S033		# p12
	ins	$v1, $t6, 8, 24
	ins	$v0, $t7, 8, 24
	wsbw	$s6, $v1		# p14 -> carry
	wsbw	$s7, $v0		# p15 -> carry
#if UVC_DEBUG
	mfc0	$t8, $9			# c2
	subu	$t9, $t8, $t9
	addu	$s1, $s1, $t9
#endif
	addiu	$s3, $s3, -1
	sv.q	C000, 0($a2), wb	# output line, 4 quads, through the VFPU write buffer
	sv.q	C010, 16($a2), wb
	sv.q	C020, 32($a2), wb
	sv.q	C030, 48($a2), wb
	vnop				# errata: before the next VFPU instruction that writes a register
#if UVC_DEBUG
	mfc0	$t9, $9			# c3
	subu	$t8, $t9, $t8
	addu	$s2, $s2, $t8
#endif
	addiu	$a0, $a0, 64
	bne	$s3, $zero, 1b
	addiu	$a2, $a2, 64		# delay slot

	addiu	$a3, $a3, -1
	addu	$s4, $s4, $a1
	bne	$a3, $zero, 2b
	nop

9:
	lw	$a0, 32($sp)
	sw	$s5, 16($a0)		# carry out
	sw	$s6, 20($a0)
	sw	$s7, 24($a0)
#if UVC_DEBUG
	sw	$s0, 28($a0)
	sw	$s1, 32($a0)
	sw	$s2, 36($a0)
#endif
	lw	$s0, 0($sp)
	lw	$s1, 4($sp)
	lw	$s2, 8($sp)
	lw	$s3, 12($sp)
	lw	$s4, 16($sp)
	lw	$s5, 20($sp)
	lw	$s6, 24($sp)
	lw	$s7, 28($sp)
	jr	$ra
	addiu	$sp, $sp, 40		# delay slot
	.end	uvc_swap_rows
	.size	uvc_swap_rows, .-uvc_swap_rows

/*
 *   void uvc_swap5551_vfpu(struct uvc_swap_job *job);    5551 again, converted in the VFPU, 4 pixels per op
 *
 * Same job, quads, carry and errata rules as uvc_swap_rows. Two lines per loop pass (LINE5551V), 15 passes per row.
 * Per source word pair:
 *     and      drops both alpha bits of a source word, mtv (one per TWO pixels)
 *     vus2i.p  4 pixels -> 4 lanes p << 15
 *     x5 = p / 32, x10 = p / 1024 (vi2f with a scale); F5i = floor(x5), F10i = floor(x10) (vf2id)
 *     F5s = F5i / 32, B = F10i (vi2f with a scale of 5 and 0)
 *     R / 1024 = x10 - F5s, G / 32 = F5s - B        (exact in float)
 *     vscl by 8448, 264 and 8.25 gives R, G, B * 8.25; vf2iz scale 23 (= bit replication, exact)
 *     vi2uc.q  one finished 0xFFRRGGBB pixel, read as a ROW of the group's matrix (the transpose is free),
 *              written straight into its place in the output quads or the carry.
 * M0 output quads. M1..M4 one per group: columns B, G, R, 0x7F800000 (alpha). M5 temporaries, M6 source words,
 * S700 = 264.0, S701 = 8.25, S702 = 8448.0, S720..S722 carry. The 4 groups run in blocks of 4 operations of the
 * same kind, so a result is never needed less than 5 operations after it was made (the VFPU latency).
 * Debug: cy[0] loads + and + mtv, cy[1] conversion, cy[2] sv.q,wb + vnop.
 */
	.macro	LINE5551V soff, doff
#if UVC_DEBUG
	mfc0	$t8, $9
#endif
	lw	$t0, \soff+0($a0)
	lw	$t1, \soff+4($a0)
	lw	$t2, \soff+8($a0)
	lw	$t3, \soff+12($a0)
	lw	$t4, \soff+16($a0)
	lw	$t5, \soff+20($a0)
	lw	$t6, \soff+24($a0)
	lw	$t7, \soff+28($a0)
	and	$t0, $t0, $at
	and	$t1, $t1, $at
	and	$t2, $t2, $at
	and	$t3, $t3, $at
	and	$t4, $t4, $at
	and	$t5, $t5, $at
	and	$t6, $t6, $at
	and	$t7, $t7, $at
	vmov.t	C000, C720	# carry -> words 0..2 of the line (behind the vnop)
	mtv	$t0, S600
	mtv	$t1, S601
	mtv	$t2, S602
	mtv	$t3, S603
	mtv	$t4, S610
	mtv	$t5, S611
	mtv	$t6, S612
	mtv	$t7, S613
#if UVC_DEBUG
	mfc0	$t9, $9
	subu	$t8, $t9, $t8
	addu	$s0, $s0, $t8
#endif
	vus2i.p	C500, C600
	vus2i.p	C510, C602
	vus2i.p	C520, C610
	vus2i.p	C530, C612
	vi2f.q	C110, C500, 20	# p / 32
	vi2f.q	C210, C510, 20	# p / 32
	vi2f.q	C310, C520, 20	# p / 32
	vi2f.q	C410, C530, 20	# p / 32
	vi2f.q	C100, C500, 25	# p / 1024
	vi2f.q	C200, C510, 25	# p / 1024
	vi2f.q	C300, C520, 25	# p / 1024
	vi2f.q	C400, C530, 25	# p / 1024
	vf2id.q	C500, C110, 0	# floor(p / 32)
	vf2id.q	C510, C210, 0	# floor(p / 32)
	vf2id.q	C520, C310, 0	# floor(p / 32)
	vf2id.q	C530, C410, 0	# floor(p / 32)
	vf2id.q	C120, C100, 0	# floor(p / 1024) = B
	vf2id.q	C220, C200, 0	# floor(p / 1024) = B
	vf2id.q	C320, C300, 0	# floor(p / 1024) = B
	vf2id.q	C420, C400, 0	# floor(p / 1024) = B
	vi2f.q	C110, C500, 5	# floor(p / 32) / 32
	vi2f.q	C210, C510, 5	# floor(p / 32) / 32
	vi2f.q	C310, C520, 5	# floor(p / 32) / 32
	vi2f.q	C410, C530, 5	# floor(p / 32) / 32
	vi2f.q	C500, C120, 0	# B
	vi2f.q	C510, C220, 0	# B
	vi2f.q	C520, C320, 0	# B
	vi2f.q	C530, C420, 0	# B
	vsub.q	C120, C100, C110	# R / 1024
	vsub.q	C220, C200, C210	# R / 1024
	vsub.q	C320, C300, C310	# R / 1024
	vsub.q	C420, C400, C410	# R / 1024
	vsub.q	C110, C110, C500	# G / 32
	vsub.q	C210, C210, C510	# G / 32
	vsub.q	C310, C310, C520	# G / 32
	vsub.q	C410, C410, C530	# G / 32
	vscl.q	C100, C500, S701	# B * 8.25
	vscl.q	C200, C510, S701	# B * 8.25
	vscl.q	C300, C520, S701	# B * 8.25
	vscl.q	C400, C530, S701	# B * 8.25
	vscl.q	C120, C120, S702	# R * 8.25
	vscl.q	C220, C220, S702	# R * 8.25
	vscl.q	C320, C320, S702	# R * 8.25
	vscl.q	C420, C420, S702	# R * 8.25
	vscl.q	C110, C110, S700	# G * 8.25
	vscl.q	C210, C210, S700	# G * 8.25
	vscl.q	C310, C310, S700	# G * 8.25
	vscl.q	C410, C410, S700	# G * 8.25
	vf2iz.q	C100, C100, 23
	vf2iz.q	C200, C200, 23
	vf2iz.q	C300, C300, 23
	vf2iz.q	C400, C400, 23
	vf2iz.q	C120, C120, 23
	vf2iz.q	C220, C220, 23
	vf2iz.q	C320, C320, 23
	vf2iz.q	C420, C420, 23
	vf2iz.q	C110, C110, 23
	vf2iz.q	C210, C210, 23
	vf2iz.q	C310, C310, 23
	vf2iz.q	C410, C410, 23
	vi2uc.q	S003, R100	# p0
	vi2uc.q	S010, R101	# p1
	vi2uc.q	S011, R102	# p2
	vi2uc.q	S012, R103	# p3
	vi2uc.q	S013, R200	# p4
	vi2uc.q	S020, R201	# p5
	vi2uc.q	S021, R202	# p6
	vi2uc.q	S022, R203	# p7
	vi2uc.q	S023, R300	# p8
	vi2uc.q	S030, R301	# p9
	vi2uc.q	S031, R302	# p10
	vi2uc.q	S032, R303	# p11
	vi2uc.q	S033, R400	# p12
	vi2uc.q	S720, R401	# p13
	vi2uc.q	S721, R402	# p14
	vi2uc.q	S722, R403	# p15
#if UVC_DEBUG
	mfc0	$t8, $9
	subu	$t9, $t8, $t9
	addu	$s1, $s1, $t9
#endif
	sv.q	C000, \doff+0($a2), wb
	sv.q	C010, \doff+16($a2), wb
	sv.q	C020, \doff+32($a2), wb
	sv.q	C030, \doff+48($a2), wb
	vnop	# errata: before the next VFPU register write
#if UVC_DEBUG
	mfc0	$t9, $9
	subu	$t8, $t9, $t8
	addu	$s2, $s2, $t8
#endif
	.endm

	.align	6
	.globl	uvc_swap5551_vfpu
	.type	uvc_swap5551_vfpu, @function
	.ent	uvc_swap5551_vfpu
uvc_swap5551_vfpu:
	addiu	$sp, $sp, -32
	sw	$s0, 0($sp)
	sw	$s1, 4($sp)
	sw	$s2, 8($sp)
	sw	$s3, 12($sp)
	sw	$s4, 16($sp)
	sw	$a0, 24($sp)
	lw	$s4, 0($a0)
	lw	$a1, 4($a0)
	lw	$a2, 8($a0)
	lw	$a3, 12($a0)
	lw	$t0, 16($a0)
	lw	$t1, 20($a0)
	lw	$t2, 24($a0)
	mtv	$t0, S720	# carry
	mtv	$t1, S721	# carry
	mtv	$t2, S722	# carry
	addu	$s0, $zero, $zero
	addu	$s1, $zero, $zero
	addu	$s2, $zero, $zero
	lui	$t0, 0x4384
	mtv	$t0, S700	# 264.0
	lui	$t0, 0x4104
	mtv	$t0, S701	# 8.25
	lui	$t0, 0x4604
	mtv	$t0, S702	# 8448.0
	lui	$t0, 0x7F80	# 255 << 23
	mtv	$t0, S130
	mtv	$t0, S131
	mtv	$t0, S132
	mtv	$t0, S133
	mtv	$t0, S230
	mtv	$t0, S231
	mtv	$t0, S232
	mtv	$t0, S233
	mtv	$t0, S330
	mtv	$t0, S331
	mtv	$t0, S332
	mtv	$t0, S333
	mtv	$t0, S430
	mtv	$t0, S431
	mtv	$t0, S432
	mtv	$t0, S433
	lui	$at, 0x7FFF
	beq	$a3, $zero, 9f
	ori	$at, $at, 0x7FFF	# delay slot

2:
	addu	$a0, $s4, $zero
	addiu	$s3, $zero, 30

1:
	LINE5551V	0, 0
	LINE5551V	32, 64
	addiu	$s3, $s3, -2
	addiu	$a0, $a0, 64
	bne	$s3, $zero, 1b
	addiu	$a2, $a2, 128	# delay slot

	addiu	$a3, $a3, -1
	addu	$s4, $s4, $a1
	bne	$a3, $zero, 2b
	nop

9:
	lw	$a0, 24($sp)
	mfv	$t0, S720
	mfv	$t1, S721
	mfv	$t2, S722
	sw	$t0, 16($a0)	# carry out
	sw	$t1, 20($a0)	# carry out
	sw	$t2, 24($a0)	# carry out
#if UVC_DEBUG
	sw	$s0, 28($a0)
	sw	$s1, 32($a0)
	sw	$s2, 36($a0)
#endif
	lw	$s0, 0($sp)
	lw	$s1, 4($sp)
	lw	$s2, 8($sp)
	lw	$s3, 12($sp)
	lw	$s4, 16($sp)
	jr	$ra
	addiu	$sp, $sp, 32	# delay slot
	.end	uvc_swap5551_vfpu
	.size	uvc_swap5551_vfpu, .-uvc_swap5551_vfpu

/*
 * unsigned int uvc_wb_flush(void)
 * Waits until the VFPU write buffer has delivered everything to the bus (vflush stalls the pipeline until it is
 * empty), then sync. Call it before a request whose data came out of sv.q,wb is handed to the USB bus driver, and
 * after any plain uncached CPU stores that belong to the same request. Returns the COP0 Count ticks it took
 * (debug build), 0 otherwise. No lv follows the vflush (errata 2.4 would need a vsync2 there).
 */
	.align	4
	.globl	uvc_wb_flush
	.type	uvc_wb_flush, @function
	.ent	uvc_wb_flush
uvc_wb_flush:
#if UVC_DEBUG
	mfc0	$t8, $9
#endif
	vflush
	vnop
	sync
#if UVC_DEBUG
	mfc0	$t9, $9
	jr	$ra
	subu	$v0, $t9, $t8		# delay slot
#else
	jr	$ra
	addu	$v0, $zero, $zero	# delay slot
#endif
	.end	uvc_wb_flush
	.size	uvc_wb_flush, .-uvc_wb_flush
