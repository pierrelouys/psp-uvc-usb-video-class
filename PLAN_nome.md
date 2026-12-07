# uvc_nome: plan
Cause of slowness (old CPU path): 1 USB request in flight, 17 separate payloads, wait+thread wake per 15 KB chunk,
idle endpoint between chunks (same ~4 MB/s the VME log showed before its deep queue).
Fix (done): UVC_NOME=1 target, no ME code. Two whole-frame slot sets, single payload/frame, deep queue (8 requests),
frame N+1 converts while frame N's tail is on the wire. Reuses the VME path's vq_* queue and layout.
Not done (next, if still short of 30fps): faster converter (packed LUT / VFPU), measured by csc_us in uvc_nome_debug log.
Converter (done): src/format_conversion.c, UVC_NOME only. hi/lo byte split tables (Y|U|V packed per entry), SWAR pair average for chroma:
6 table loads per pixel pair (was 18), 1 word store per pair, no per-component arithmetic.
Converter v2 (done, replaces the split-table one): VFPU, 8 px/iteration, lv.q -> vus2i.s into matrix rows -> field peel on 4-wide vectors
-> Y0,U,Y1,V as matrix columns -> rows are the output words -> vi2uc.q x4 -> usv.q. Main thread gets PSP_THREAD_ATTR_VFPU.
Unverified assumption: vus2i shifts the 16-bit value left by 15 (VUS2I_SHIFT in format_conversion.c). 8888 still scalar.
8888 VFPU converter added (the game in uvc_debug.log runs pixel format 3 = 8888; earlier VFPU only covered 16-bit). nome debug log: 'avg CSC' = pure conversion, 'avg USB send' = time blocked on USB.
RGB32 (done): the NOME build now sends uncompressed RGB32 (MEDIASUBTYPE_RGB32 GUID, 32 bpp, default 30 fps) instead of YUY2. No colour-space maths: 8888 is a wsbw+rotr channel swap with alpha forced to 0xFF; 565/5551/4444 are expanded to BGRX. Chunks are 8 rows so a request stays 15360 bytes. UNVERIFIED on hardware: host RGB32 support, vertical orientation, USB throughput at 15.7 MB/s (30 fps).

In-place path (done, UNTESTED, UVC_NOME_INPLACE=1 default; =0 restores the old path): 8888 frames in VRAM only. DMACPlus Sc2Sc (0xBC8001C0) copies the rows (flipped) straight into the USB slot at byte 16, the CPU swaps red/blue in place one 64-byte line at a time (W[i-1]=swap(W[i])), writing each line back with cache 0x1B. No staging buffer, no destination read-miss, the DMA of chunk c+1 overlaps the swap of chunk c. Expected CPU cost: ~150 cycles per 64-byte line = ~5.5 ms at 222 MHz with nothing else on the bus (the log showed 21 ms with the old 3-transfer loop, so contention matters). RAM framebuffers and 16-bit formats use the old path. Why not the GE: it can only draw into VRAM, which the game owns.

Direct path v3 (UNTESTED): the 20261207_011145 build dropped a frame whenever the display address changed during the read. At video priority 0x1D the game preempts the ~9 ms read, so it spans a vblank and almost every frame of a game that flips each vblank was dropped (video only visible now and then). Now the display address is checked after every source row (before the row's request can be queued); on a flip the new front buffer is used: before the first request is queued the frame restarts from it (max 2 times), afterwards the row is re-read from it (a seam between two frames, never a half-redrawn buffer). A frame is only abandoned if the flip also changed mode/stride. The stats line shows 'flips followed', 'restarted' and 'dropped (mode change)'. Priority stays 0x1D. Audio delay in OBS and the unclean HOME exit of 011145 are NOT addressed: no log was available for them.
