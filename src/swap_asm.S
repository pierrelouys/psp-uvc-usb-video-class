/*
 * swap_asm.S - the 8888 pixel loop of the direct VRAM path, hand written (not compiled, so the compiler cannot reschedule it).
 *
 *   void uvc_swap_lines(const u32 *src, u32 *line0, unsigned int nlines, unsigned int *cy);
 *
 * For each of nlines 64-byte lines L (src line L = 16 pixels RGBA8888 = 0xAABBGGRR, read from VRAM):
 *   - cache 0x18 (create dirty exclusive) on dst line L + 1: claimed without reading it,
 *   - out word k of the line = 0xFFRRGGBB, stored at byte 12 + 4 k of dst line L (the pixel stream starts
 *     12 bytes into the slot, behind the UVC header, so the last 3 pixels spill into words 0..2 of line L + 1),
 *   - cache 0x1B (hit writeback-invalidate) on dst line L, which is complete by then.
 * src and line0 must be 64-byte aligned. line0 is the slot's dst line, cached address. Same contract as the C loop
 * it replaces (capture_frame in main.c); the caller does the flip check, the USB submits and the header.
 *
 * The swap is two ALU instructions per pixel, not three:
 *     ins   v1, x, 8, 24     v1 = (v1 & 0xFF) | (x << 8)      v1 bits 7..0 are 0xFF and nothing else writes them
 *     wsbw  x, v1            0xBBGGRRFF -> 0xFFRRGGBB
 * x = 0xAABBGGRR gives v1 = 0xBBGGRRFF: red and blue swapped, source alpha dropped, 0xFF alpha from v1's low byte.
 * (The old chain was wsbw, rotr 8, or 0xFF000000. A search over every 2-op form of the Allegrex integer ops found
 * this one; it is bit-identical to the old result for all inputs.)
 *
 * Schedule, per line (hardware notes: cpu/pipeline, cpu/memory):
 *   - the eight loads of a half line go first, back to back. Only the first can miss; the others hit its line.
 *     Every consumer is at least 8 instructions behind its load (load-use latency is 3).
 *   - then ins, wsbw, sw per word: exactly three instructions between stores, which is what a store needs
 *     (back-to-back sw cost ~2.9 cycles each, so the two ALU instructions between them hide it completely).
 *   - a load right after a store waits ~2 cycles; the line counter decrement sits between the two halves.
 *   - 4 instructions per pixel, 64 per line, plus the two cache ops and the loop branch.
 * Registers: a0 src, a1 dst line, a2 lines left, a3 cy (debug), v1 swap work register, t0..t7 data.
 * Debug build (UVC_DEBUG): cy[0] += claim + first half loads, cy[1] += rest of the line, cy[2] += write-back,
 * all in COP0 Count ticks (cy is overwritten, not added to; the caller sums). Uses and saves s0..s4.
 */
	.set	noreorder
	.set	nomacro
	.set	noat

	.text
	.align	6
	.globl	uvc_swap_lines
	.type	uvc_swap_lines, @function
	.ent	uvc_swap_lines
uvc_swap_lines:
#if UVC_DEBUG
	addiu	$sp, $sp, -24
	sw	$s0, 0($sp)
	sw	$s1, 4($sp)
	sw	$s2, 8($sp)
	sw	$s3, 12($sp)
	sw	$s4, 16($sp)
	addu	$s0, $zero, $zero
	addu	$s1, $zero, $zero
	addu	$s2, $zero, $zero
#endif
	beq	$a2, $zero, 9f
	addiu	$v1, $zero, 255		# v1 low byte = 0xFF for the whole call

1:
#if UVC_DEBUG
	mfc0	$t8, $9		# c0
#endif
	cache	0x18, 64($a1)		# claim the next dst line (create dirty exclusive, no read)
	lw	$t0, 0($a0)
	lw	$t1, 4($a0)
	lw	$t2, 8($a0)
	lw	$t3, 12($a0)
	lw	$t4, 16($a0)
	lw	$t5, 20($a0)
	lw	$t6, 24($a0)
	lw	$t7, 28($a0)
#if UVC_DEBUG
	mfc0	$t9, $9		# c1
#endif
	ins	$v1, $t0, 8, 24
	wsbw	$t0, $v1
	sw	$t0, 12($a1)		# word 0
	ins	$v1, $t1, 8, 24
	wsbw	$t1, $v1
	sw	$t1, 16($a1)		# word 1
	ins	$v1, $t2, 8, 24
	wsbw	$t2, $v1
	sw	$t2, 20($a1)		# word 2
	ins	$v1, $t3, 8, 24
	wsbw	$t3, $v1
	sw	$t3, 24($a1)		# word 3
	ins	$v1, $t4, 8, 24
	wsbw	$t4, $v1
	sw	$t4, 28($a1)		# word 4
	ins	$v1, $t5, 8, 24
	wsbw	$t5, $v1
	sw	$t5, 32($a1)		# word 5
	ins	$v1, $t6, 8, 24
	wsbw	$t6, $v1
	sw	$t6, 36($a1)		# word 6
	ins	$v1, $t7, 8, 24
	wsbw	$t7, $v1
	sw	$t7, 40($a1)		# word 7
	addiu	$a2, $a2, -1		# between the last store and the next loads
	lw	$t0, 32($a0)
	lw	$t1, 36($a0)
	lw	$t2, 40($a0)
	lw	$t3, 44($a0)
	lw	$t4, 48($a0)
	lw	$t5, 52($a0)
	lw	$t6, 56($a0)
	lw	$t7, 60($a0)
	ins	$v1, $t0, 8, 24
	wsbw	$t0, $v1
	sw	$t0, 44($a1)		# word 8
	ins	$v1, $t1, 8, 24
	wsbw	$t1, $v1
	sw	$t1, 48($a1)		# word 9
	ins	$v1, $t2, 8, 24
	wsbw	$t2, $v1
	sw	$t2, 52($a1)		# word 10
	ins	$v1, $t3, 8, 24
	wsbw	$t3, $v1
	sw	$t3, 56($a1)		# word 11
	ins	$v1, $t4, 8, 24
	wsbw	$t4, $v1
	sw	$t4, 60($a1)		# word 12
	ins	$v1, $t5, 8, 24
	wsbw	$t5, $v1
	sw	$t5, 64($a1)		# word 13
	ins	$v1, $t6, 8, 24
	wsbw	$t6, $v1
	sw	$t6, 68($a1)		# word 14
	ins	$v1, $t7, 8, 24
	wsbw	$t7, $v1
	sw	$t7, 72($a1)		# word 15
#if UVC_DEBUG
	mfc0	$v0, $9		# c2
#endif
	cache	0x1B, 0($a1)		# write back + invalidate this line
#if UVC_DEBUG
	mfc0	$s3, $9		# c3
	subu	$s4, $t9, $t8
	subu	$t9, $v0, $t9
	subu	$v0, $s3, $v0
	addu	$s0, $s0, $s4
	addu	$s1, $s1, $t9
	addu	$s2, $s2, $v0
#endif
	addiu	$a0, $a0, 64
	bne	$a2, $zero, 1b
	addiu	$a1, $a1, 64		# delay slot
9:
#if UVC_DEBUG
	sw	$s0, 0($a3)
	sw	$s1, 4($a3)
	sw	$s2, 8($a3)
	lw	$s0, 0($sp)
	lw	$s1, 4($sp)
	lw	$s2, 8($sp)
	lw	$s3, 12($sp)
	lw	$s4, 16($sp)
	jr	$ra
	addiu	$sp, $sp, 24		# delay slot
#else
	jr	$ra
	nop
#endif
	.end	uvc_swap_lines
	.size	uvc_swap_lines, .-uvc_swap_lines
