/**
 * @file tpl_isr2_entry.c
 *
 * Purpose: Entry of category 2 ISRs from the PowerPC interrupt table.
 * Rationale: goil's ppc interrupt_table template puts
 *   tpl_central_interrupt_handler_2(id) in tpl_it_table for each ISR2, but
 *   the kernel's definition of that function is commented out. The e200
 *   tpl_it_handler calls the table entry with its argument in r3 and does
 *   the context switch itself afterwards, so this forwards the id to the
 *   generic central handler.
 * Reference: Req: DP-012-9, plans/20261224_162159_trampoline-os-runtime.md
 */
#include "tpl_os_interrupt_kernel.h"

#define OS_START_SEC_CODE
#include "tpl_memmap.h"

FUNC(void, OS_CODE) tpl_central_interrupt_handler_2(
  P2CONST(void, OS_APPL_DATA, AUTOMATIC) id)
{
  tpl_central_interrupt_handler((uint16)(uint32)id);
}

#define OS_STOP_SEC_CODE
#include "tpl_memmap.h"
