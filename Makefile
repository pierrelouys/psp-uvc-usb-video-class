# Parallel build using every available core.
MAKEFLAGS += -j$(shell nproc)

# FORCE (below) must not become the default goal; build.mak defines "all".
.DEFAULT_GOAL := all

# Default: UVC_DEBUG=1 builds uvc_debug.prx with the logger, counters and timers.
# make UVC_DEBUG=0 builds uvc.prx with no diagnostics at all. build.sh builds both.
UVC_DEBUG ?= 1
# UVC_NOME=1: separate target for games that use the ME. No ME code is built (UVC_VME is forced to 0),
# the CPU converts into two whole-frame slot sets and sends through the deep queue. Output: uvc_nome*.prx.
UVC_NOME ?= 0
ifeq ($(UVC_NOME),1)
UVC_VME := 0
NOME_SUFFIX = _nome
endif
ifeq ($(UVC_DEBUG),1)
TARGET ?= uvc$(NOME_SUFFIX)_debug
else
TARGET ?= uvc$(NOME_SUFFIX)
endif
OBJS    = src/main.o src/format_conversion.o src/audio.o stubs/sceDmacplus_driver.o stubs/sceDmac.o stubs/scePower_driver.o stubs/LoadCoreForKernel.o
ifeq ($(UVC_DEBUG),1)
OBJS   += src/log.o
endif
# The NOME direct path's swap loop is hand-written assembly (src/swap_asm.S).
ifeq ($(UVC_NOME),1)
OBJS   += src/swap_asm.o
endif

INCDIR   = include

# UVC_VME=1: RGB565 -> YUY2 on the Media Engine's VME (src/vme.vmeg.c, translated by vme2/vmegc.py,
# needs python3 at build time). UVC_VME=0 builds the CPU converter only.
UVC_VME ?= 1
ifeq ($(UVC_VME),1)
OBJS   += src/vme.o vme2/me-core-mapper/me-core-custom.o vme2/me-core-mapper/me-core-mapping.o vme2/me-core-mapper/vme-lib.o vme2/me-core-mapper/context.o
INCDIR += vme2
# vmegc --compat fat leaves out the opcodes that do not work on the PSP-1000 (a + b and a - b are
# "not portable", vmeg docs 1.5/1.6). UVC_VME_COMPAT= (empty) allows every opcode.
UVC_VME_COMPAT ?= fat
src/vme.c: src/vme.vmeg.c vme2/vmegc.py Makefile
	python3 vme2/vmegc.py $(if $(UVC_VME_COMPAT),--compat $(UVC_VME_COMPAT)) $< -o $@
	sed -i -E 's/^([[:space:]]*)(vmeLib(Process|Finish)Async\(\);)[[:space:]]*$$/\1\2 UVC_KT_MARK();/' $@
.PRECIOUS: src/vme.c
endif
# UVC_AUDIO=0 builds a video-only device (no audio interface, no hooks).
# UVC_AUDIO_HOOKS=0 keeps the audio device but skips the sceAudio hooks (silent).
UVC_AUDIO ?= 1
UVC_AUDIO_HOOKS ?= 1
# A 0.5 s beep at the start of each audio stream, to prove the host receives samples
# (debug build only by default).
UVC_AUDIO_BEEP ?= $(UVC_DEBUG)
# USB endpoint number of the audio IN endpoint. 2 completes requests; 3 never did.
UVC_AUDIO_EP ?= 2
# Timing experiment: fixed test packets sent after a sweeping delay (see src/main.c).
UVC_AUDIO_SWEEP ?= 0
# Experiment: cycle the USB bus driver's frame targeting once a second, with tagged test packets.
UVC_AUDIO_FRAMESWEEP ?= 0
# First way of feeding the isochronous endpoint (index into audio_strategies[] in src/main.c).
UVC_AUDIO_STRATEGY ?= 0
# High-speed bInterval of the audio endpoint. The PSP bus driver arms isochronous
# packets for frame (FN+1)|((1<<(bInterval-1))-1), so this decides when it sends.
UVC_AUDIO_HS_INTERVAL ?= 4
# bInterval the bus driver is given once the host has read the descriptors (0 = leave alone).
UVC_AUDIO_RT_INTERVAL ?= 0
# Patch the USB bus driver's isochronous frame targeting (see src/main.c).
# Resend each millisecond of audio every microframe until the next is due.
UVC_AUDIO_REPEAT ?= 1
# Re-queue the isochronous request from its completion callback (no thread wakeup per
# microframe). 0 = the older thread-driven loop.
UVC_AUDIO_CB ?= 1
UVC_USBBUS_PATCH ?= 1
# Aim every isochronous packet at the microframe in which the host polls (measured from the
# controller at the start of each stream), one request per millisecond. 0 = the older
# per-microframe scheme. Needs UVC_AUDIO_CB=1.
# Arm one request per millisecond from a timer, in the microframe the host polls (see src/main.c).
UVC_AUDIO_TIMED ?= 1
# 1: SOF-interrupt gate in the bus driver + completion-anchored sending (no free-running timer, no spin).
UVC_AUDIO_GATE ?= 1
# Frame-counter microframe (0..7) in which arming a request meets the host's poll, and how
# many microseconds before that window the timer fires.
UVC_AUDIO_ARM_PHASE ?= 0
UVC_AUDIO_ARM_AUTO ?= 1
UVC_AUDIO_ARMSWEEP ?= 0
UVC_AUDIO_ARM_OFFSET ?= 2
UVC_AUDIO_EARLY_US ?= 60
UVC_AUDIO_EARLY_RELOCK_US ?= 100
UVC_AUDIO_RELOCK ?= 1
UVC_AUDIO_LOCK ?= 0
# Host poll microframe 0..7 to use instead of measuring it (-1 = measure).
UVC_AUDIO_PHI ?= 2
# Experiment: step the locked microframe through 0..7, 100 ms each, with tagged test packets.
UVC_AUDIO_PHASESWEEP ?= 0
# Frame rate cap, and the priorities of the video and audio threads (bigger = lower).
UVC_MAX_FPS ?= 60
UVC_VIDEO_PRIORITY ?= 0x1D
# Hold video USB submits back while the audio arming instant is close (see src/main.c).
UVC_VIDEO_GUARD ?= 1
UVC_AUDIO_PRIORITY ?= 0x1C
UVC_USBBUS_ADD ?= 1
UVC_USBBUS_MASK ?= 0
CFLAGS   = -G0 -Wall -O2 -MMD -MP -DUVC_DEBUG=$(UVC_DEBUG) -DUVC_AUDIO=$(UVC_AUDIO) -DUVC_AUDIO_HOOKS=$(UVC_AUDIO_HOOKS) -DUVC_AUDIO_BEEP=$(UVC_AUDIO_BEEP) -DUVC_AUDIO_EP=$(UVC_AUDIO_EP) -DUVC_AUDIO_SWEEP=$(UVC_AUDIO_SWEEP) -DUVC_AUDIO_FRAMESWEEP=$(UVC_AUDIO_FRAMESWEEP) -DUVC_AUDIO_STRATEGY=$(UVC_AUDIO_STRATEGY) -DUVC_AUDIO_HS_INTERVAL=$(UVC_AUDIO_HS_INTERVAL) -DUVC_AUDIO_RT_INTERVAL=$(UVC_AUDIO_RT_INTERVAL) -DUVC_AUDIO_REPEAT=$(UVC_AUDIO_REPEAT) -DUVC_AUDIO_CB=$(UVC_AUDIO_CB) -DUVC_MAX_FPS=$(UVC_MAX_FPS) -DUVC_VIDEO_PRIORITY=$(UVC_VIDEO_PRIORITY) -DUVC_VIDEO_GUARD=$(UVC_VIDEO_GUARD) -DUVC_AUDIO_PRIORITY=$(UVC_AUDIO_PRIORITY) -DUVC_USBBUS_PATCH=$(UVC_USBBUS_PATCH) -DUVC_USBBUS_ADD=$(UVC_USBBUS_ADD) -DUVC_USBBUS_MASK=$(UVC_USBBUS_MASK) -DUVC_AUDIO_LOCK=$(UVC_AUDIO_LOCK) -DUVC_AUDIO_PHI=$(UVC_AUDIO_PHI) -DUVC_AUDIO_PHASESWEEP=$(UVC_AUDIO_PHASESWEEP) -DUVC_AUDIO_TIMED=$(UVC_AUDIO_TIMED) -DUVC_AUDIO_ARM_PHASE=$(UVC_AUDIO_ARM_PHASE) -DUVC_AUDIO_EARLY_US=$(UVC_AUDIO_EARLY_US) -DUVC_AUDIO_ARM_AUTO=$(UVC_AUDIO_ARM_AUTO) -DUVC_AUDIO_ARMSWEEP=$(UVC_AUDIO_ARMSWEEP) -DUVC_AUDIO_ARM_OFFSET=$(UVC_AUDIO_ARM_OFFSET) -DUVC_AUDIO_EARLY_RELOCK_US=$(UVC_AUDIO_EARLY_RELOCK_US) -DUVC_AUDIO_RELOCK=$(UVC_AUDIO_RELOCK)
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
# NOME: DMACPlus copies VRAM rows into the USB slot, the CPU swaps red/blue in place (see src/main.c). 0 = old path.
UVC_NOME_INPLACE ?= 1
# NOME direct path for 8888 frames in VRAM: CPU reads VRAM, writes the slot (no DMA). 0 = DMA + in-place path.
UVC_NOME_DIRECT ?= 1
CFLAGS  += -DUVC_AUDIO_GATE=$(UVC_AUDIO_GATE)
CFLAGS  += -DUVC_NOME_DIRECT=$(UVC_NOME_DIRECT)
# CPU/bus clock the NOME build forces (MHz); the PLL is set to the CPU clock.
UVC_CPU_MHZ ?= 333
UVC_BUS_MHZ ?= 166
CFLAGS  += -DUVC_CPU_MHZ=$(UVC_CPU_MHZ) -DUVC_BUS_MHZ=$(UVC_BUS_MHZ)
CFLAGS  += -DUVC_VME=$(UVC_VME) -DUVC_NOME=$(UVC_NOME) -DUVC_NOME_INPLACE=$(UVC_NOME_INPLACE)
# Bisect switch: make UVC_VME_SKIP_RESET=1 skips the ME reset (CPU converter is used instead).
UVC_VME_SKIP_RESET ?= 0
CFLAGS  += -DUVC_VME_SKIP_RESET=$(UVC_VME_SKIP_RESET)
# Bisect switch: make UVC_VME_RESET_HALT=1 resets the ME but makes it halt at once (no handler runs); CPU converter is used.
UVC_VME_RESET_HALT ?= 0
CFLAGS  += -DUVC_VME_RESET_HALT=$(UVC_VME_RESET_HALT)
# Start the ME on the next frame as soon as it finishes the current one
UVC_PIPELINE ?= 1
CFLAGS  += -DUVC_PIPELINE=$(UVC_PIPELINE)
ASFLAGS  = $(CFLAGS)
LIBDIR   =
LDFLAGS  =
LIBS     = -lpspusb_driver -lpspusbbus_driver
DEPS     = $(OBJS:.o=.d)

PSP_FW_VERSION = 660
BUILD_PRX = 1
PRX_EXPORTS = exports.exp
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = UVC - USB Video Class

EXTRA_CLEAN=$(DEPS) src/vme.c

# Build date/time with timezone, written as the first line of every log session.
# log.o is always rebuilt so the stamp matches the PRX that is actually produced.
BUILD_TIMESTAMP := $(shell date '+%Y-%m-%d %H:%M:%S %Z %z')
src/log.o: CFLAGS += -DBUILD_TIMESTAMP='"$(BUILD_TIMESTAMP)"'
# Every object is rebuilt on every make. File times inside a zip carry no
# timezone, so an extracted source file can look older than a stale object and
# make would silently link old code against new code.
$(OBJS): FORCE
.PHONY: FORCE
FORCE:

PSPSDK=$(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak

copy: EBOOT.PBP
	@mkdir -p $(PSP_MS)/PSP/GAME/$(TARGET)
	@cp EBOOT.PBP $(PSP_MS)/PSP/GAME/$(TARGET)
	@sync
	@echo "Copied!"

copyprx: $(TARGET).prx
	@cp $^ $(PSP_MS)/seplugins/
	@sync
	@echo "Copied!"

-include $(DEPS)
