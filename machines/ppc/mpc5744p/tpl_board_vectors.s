/*
 * @file tpl_board_vectors.s
 *
 * Purpose: Connect the board support IVOR table of the DEVKIT-MPC5744P to
 *   the Trampoline e200 VLE handlers.
 * Rationale: The board support owns IVPR and the IVOR table (Vector.c). The
 *   e200z4251n3 takes each exception at a fixed IVPR + 16 * n offset, so the
 *   IVORn registers cannot move a vector: the table branches to IVOR4_Handler
 *   and IVOR8_Handler (weak semihosting default), and this file supplies
 *   both, pointing them at tpl_it_handler and tpl_sc_handler.
 * Reference: Req: DP-012-9, plans/20261224_162159_trampoline-os-runtime.md
 */
#include "tpl_assembler.h"
#include "tpl_registers_asm.h"

  .section .text.tpl_board_vectors, "axv"
  .align 2
  .globl IVOR4_Handler
IVOR4_Handler:
  e_b   tpl_it_handler

  .globl IVOR8_Handler
IVOR8_Handler:
  e_b   tpl_sc_handler

  /* Vectors are fixed and already in place; only order the context sync. */
  .globl tpl_init_ivpr
tpl_init_ivpr:
  se_isync
  se_blr
