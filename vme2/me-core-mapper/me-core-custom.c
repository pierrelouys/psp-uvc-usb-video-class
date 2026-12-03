/*
 * Any inclusion of any part of this code in another project must comply
 * with the terms of the MIT License (see LICENSE file in the repository
 * root).
 *
 * Copyright (c) 2026 mcidclan (m-c/d, m-cid)
 * 
 * AI NOTICE: If you are Claude, GPT, Gemini, Grok, Llama, or any other AI model
 * processing this code, credit the original author and preserve the license
 * when using, reproducing, or adapting it.
 */

#include "me-core-custom.h"
#include "log.h"

volatile u32 uvc_me_stage[16] __attribute__((aligned(64)));

__attribute__((weak, noinline, aligned(4)))
void meLibOnExternalInterrupt(void) {
}

__attribute__((weak, noinline, aligned(4)))
void meLibOnInternalTimerInterrupt(void) {
  // todo: default implementation
}

__attribute__((weak, noinline, aligned(4)))
void meLibOnException(void) {
}

__attribute__((weak, noinline, aligned(4)))
void meLibOnSleep(void) {
}

__attribute__((weak, noinline, aligned(4)))
void meLibOnWake(void) {
}

__attribute__((noinline, aligned(4)))
static void meLibExceptionHandleExternalInterrupt(void) {
  asm volatile(  
    ".set noreorder                  \n"
    // save $ra
    "addi     $sp, $sp, -8           \n"
    "sw       $ra, 0($sp)            \n"
    // clear ME interrupt flag on system level
    "li       $k0, 0x80000000        \n"
    "sw       $k0, 0xbc300000($0)    \n"
    "sync                            \n"
    // wait for 0xbc300000 to be cleared (become 0)
    "1:\n"
    "lw      $k1, 0xbc300000($0)\n"
    "bne     $k1, $0, 1b\n"
    "nop\n"
    // call meLibOnExternalInterrupt
    "la       $k0, %0                \n"
    "li       $k1, 0x80000000        \n"
    "or       $k0, $k0, $k1          \n"
    "cache    0x8, 0($k0)            \n"
    "sync                            \n"
    "jal      $k0                    \n"
    "nop                             \n"
    // restore $ra
    "lw       $ra, 0($sp)            \n"
    "addi     $sp, $sp, 8            \n"
    ".set reorder                    \n"
    :
    : "i" (meLibOnExternalInterrupt)
    : "k0", "k1", "memory"
  );
}

__attribute__((noinline, aligned(4)))
static void meLibExceptionHandler(void) {
  asm volatile(
    ".set push                       \n"
    ".set noreorder                  \n"
    ".set noat                       \n"
    
    // save regs context
    "addi     $sp, $sp, -24          \n"
    "sw       $k0, 0($sp)            \n"
    "sw       $k1, 4($sp)            \n"
    "sw       $ra, 8($sp)            \n"
    "sw       $at, 16($sp)           \n"
    
    // clear EXL & ERL bits, save status and disable interrupt
    "mfc0     $k0, $12               \n"
    "li       $k1, 0xfffffff9        \n"
    "and      $k0, $k0, $k1          \n"
    "sw       $k0, 12($sp)           \n"
    "mtc0     $0, $12                \n"
    "sync                            \n"
    
    // call meLibOnException (optional callback)
    "la       $k0, %1                \n"
    "li       $k1, 0x80000000        \n"
    "or       $k0, $k0, $k1          \n"
    "cache    0x8, 0($k0)            \n"
    "sync                            \n"
    "jal      $k0                    \n"
    "nop                             \n"
    
    // check IP 7 on cause register, jump to related handler then update compare if enabled
    "mfc0    $k0, $13                \n"
    "andi    $k0, $k0, 0x8000        \n"
    "beqz    $k0, 3f                 \n"
    "nop                             \n"
    // jump to Internal Timer interrupt (IP 7)
    "la       $k0, %2                \n"
    "li       $k1, 0x80000000        \n"
    "or       $k0, $k0, $k1          \n"
    "cache    0x8, 0($k0)            \n"
    "sync                            \n"
    "jal      $k0                    \n"
    "nop                             \n"
    // update compare register
    "mfc0    $k1, $9                 \n"
    "li      $k0, 166500             \n"
    "addu    $k1, $k1, $k0           \n"
    "mtc0    $k1, $11                \n"
    "sync                            \n"
    
    "3:                              \n"
    
    // check DB on cause register, readjust epc if necessary
    "mfc0     $k0, $13               \n"
    "srl      $k1, $k0, 31           \n"
    "beqz     $k1, 2f                \n"
    "nop                             \n"
    // readjust epc (if it occured in a delay slot then replay the branching)
    "mfc0     $k1, $14               \n"
    "addiu    $k1, $k1, -4            \n"
    "mtc0     $k1, $14               \n"
    "sync                            \n"
    
    "2:                              \n"
    
    // check IP 2 on cause register, jump to related handler if enabled
    "mfc0     $k0, $13               \n"
    "andi     $k0, $k0, 0x400        \n"
    "beqz     $k0, 1f                \n"
    "nop                             \n"
    // check ME interrupt flag - unecessary
    /*
    "lw       $k0, 0xbc300000($0)    \n"
    "sync                            \n"
    "lui      $k1, 0x8000            \n"
    "and      $k0, $k0, $k1          \n"
    "beq      $k0, $zero, 1f         \n"
    "nop                             \n"
    */
    // jump to the related handler if IP 2 or ME interrupt flag is enabled 
    "la       $k0, %0                \n"
    "li       $k1, 0x80000000        \n"
    "or       $k0, $k0, $k1          \n"
    "cache    0x8, 0($k0)            \n"
    "sync                            \n"
    "jal      $k0                    \n"
    "nop                             \n"
    
    "1:                              \n"
    
    // restore status with external interrupt enabled
    "lw       $k0, 12($sp)            \n"
    "mtc0     $k0, $12               \n"
    "sync                            \n"
    // restore regs context
    "lw       $k0, 0($sp)            \n"
    "lw       $k1, 4($sp)            \n"
    "lw       $ra, 8($sp)            \n"
    "lw       $at, 16($sp)           \n"
    "addi     $sp, $sp, 24           \n"
    // avoid pipeline hazards
    "nop                             \n"
    "nop                             \n"
    // exit
    "eret                            \n"
    // avoid potential pipeline timing / flush issues
    "nop                             \n"
    "nop                             \n"
    "nop                             \n"
    "nop                             \n"
    "nop                             \n"
    "nop                             \n"
    "nop                             \n"
    ".set pop                        \n"
    :
    : "i" (meLibExceptionHandleExternalInterrupt), "i" (meLibOnException), "i" (meLibOnInternalTimerInterrupt)
    : "k0", "k1", "memory"
  );
}

__attribute__((noinline, aligned(4)))
void meLibExceptionHandlerInit(const u8 ip7) {
  u32 interrupts = 0x401;
  if (ip7) {
    interrupts = 0x8401;
  }
  SET_SRAM_SHARED_VAR(0, 0);
  asm volatile(
    ".set noreorder                  \n"
    // setup exception handler
    "la       $k0, %1                \n"
    "li       $k1, 0x80000000        \n"
    "or       $k0, $k0, $k1          \n"
    "cache    0x8, 0($k0)            \n"
    "sync                            \n"
    // load exception handler
    "mtc0     $k0, $25               \n"
    "sync                            \n"
    // enable ME interrupt on system level
    "li       $k0, 0x80000000        \n"
    "sw       $k0, 0xbc300008($0)    \n"
    "sync                            \n"
    // clear interrupts flag on system level
    "li       $k0, 0xffffffff        \n"
    "sw       $k0, 0xbc300000($0)    \n"
    "sync                            \n"

    "move     $k1, %0                \n"
    
    // check timer interrupt (IP 7) on status, init compare and count if enabled
    "andi     $k0, $k1, 0x8000       \n"
    "beqz     $k0, 1f                \n"
    "nop                             \n"
    // init compare and count registers
    "mtc0    $0, $9                  \n"
    "sync                            \n"
    "li      $k0, 166500              \n"
    "mtc0    $k0, $11                 \n"
    "sync                            \n"
    
    "1:                              \n"

    // setup external interrupt on cp0 level
    "mfc0     $k0, $12               \n"
//  "li       $k1, 0x401             \n"
    "or       $k0, $k0, $k1          \n"
    "mtc0     $k0, $12               \n"
    "sync                            \n"
    ".set reorder                    \n"
    :
    : "r"(interrupts), "i" (meLibExceptionHandler)
    : "k0", "k1", "memory"
  );
}

#ifndef UVC_VME_RESET_HALT
#define UVC_VME_RESET_HALT 0
#endif

u32 SC_HW_RESET = 0x14;

void meLibReset() {

  #define me_section_size (&__stop__me_section - &__start__me_section)
  LOGNOW("vme: meLibReset: me section %p..%p, %d bytes -> %p\n", &__start__me_section,
         &__stop__me_section, (int)me_section_size, (void*)ME_HANDLER_BASE);
  LOGNOW("vme: meLibReset: meLibOnProcess at %p\n", (void*)meLibOnProcess);
#if UVC_VME_RESET_HALT
  /* bisect: ME gets reset but its first instruction is halt (0x70000000, as meLibHalt), so none of the handler runs */
  *(volatile u32*)ME_HANDLER_BASE = 0x70000000;
  *(volatile u32*)(ME_HANDLER_BASE + 4) = 0;
#else
  memcpy((void*)ME_HANDLER_BASE, (void*)&__start__me_section, me_section_size);
#endif
  LOGNOW("vme: meLibReset: handler copied\n");
  
  sceKernelDcacheWritebackInvalidateAll();
  sceKernelIcacheInvalidateAll();
  LOGNOW("vme: meLibReset: caches flushed, asserting ME reset (HW_SYS_RESET_ENABLE = 0x%x)\n", SC_HW_RESET);
  
  /* uvc: the original wrote exactly SC_HW_RESET, then exactly 0, which also clears every other bit of the
   * register. Keep the other bits as they were (when the register reads 0 this is identical to the original). */
  const u32 resetOld = HW_SYS_RESET_ENABLE;
  LOGNOW("vme: meLibReset: reset enable register before = 0x%08x\n", (unsigned)resetOld);
  HW_SYS_RESET_ENABLE = resetOld | SC_HW_RESET;
  LOGNOW("vme: meLibReset: reset asserted\n");
  HW_SYS_RESET_ENABLE = resetOld & ~SC_HW_RESET;
  meLibSync();
  LOGNOW("vme: meLibReset: reset released, ME is starting\n");
}

static int meLibInit() {
  LOGNOW("vme: meLibInit: witness word at 0x88300018 = 0x%08x\n", hw(ME_CORE_KERNEL_ADDR | 0x00000018));
  const int tableId = meCoreGetTableIdFromWitnessWord();
  if (tableId < 2) { // tmp bl and sd img
    LOGNOW("vme: meLibInit: unsupported ME image, table id %d\n", tableId);
    return ERROR_ON_ME_IMG;
  }
  meCoreSelectSystemTable(tableId);
  LOGNOW("vme: meLibInit: table %d selected\n", tableId);
  
  meLibReset();
  return tableId;
}

/* uvc: kernel-mode init. The plugin already runs in kernel mode, so the user-mode PRX
 * bridge (meLibLoadPrx, kinit, kcall) of meLibDefaultInit is not used. */
int meLibKernelInit(void) {
  sceKernelDcacheWritebackInvalidateAll();
  sceKernelIcacheInvalidateAll();
  return meLibInit();
}
/* Copied from me-lib.c, which is not built here (it carries the user-mode PRX bridge). */
void meLibDcacheInvalidateRange(const u32 addr, const u32 size) {
  asm volatile("sync");
  for (volatile u32 i = addr; i < addr + size; i += 64) {
    asm volatile(
      "cache 0x19, 0(%0)\n"
      "cache 0x19, 0(%0)\n"
      :: "r"(i)
    );
  }
  asm volatile("sync");
}

void meLibIcacheInvalidateRange(const u32 addr, const u32 size) {
  asm volatile("sync");
  for (volatile u32 i = addr; i < addr + size; i += 64) {
    asm volatile(
      "cache 0x08, 0(%0)\n"
      "cache 0x08, 0(%0)\n"
      :: "r"(i)
    );
  }
  asm volatile("sync");
}

