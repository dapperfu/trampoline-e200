/**
 * @file tpl_stack_check.c
 *
 * Purpose: Stack monitoring (OIL STACKMONITORING = TRUE) for the e200 VLE
 *   port on the MPC5744P.
 * Rationale: The kernel calls tpl_check_stack at each context switch when
 *   WITH_STACK_MONITORING is set, but the PowerPC port had no
 *   implementation. tpl_init_context already writes TPL_FULL_STACK_PATTERN
 *   in the lowest word of each stack; a process overflowed when that word
 *   changed or when its saved stack pointer left its stack zone.
 * Assumptions: Stacks grow down; the saved r1 is in the process context.
 * Reference: Req: DP-012-9, plans/20261224_162159_trampoline-os-runtime.md
 */
#include "tpl_os_internal_types.h"
#include "tpl_os_kernel.h"
#include "tpl_os_definitions.h"
#include "tpl_machine.h"
#include "tpl_os_os_kernel.h"
#if WITH_AUTOSAR == YES
#include "tpl_as_protec_hook.h"
#endif

#if WITH_STACK_MONITORING == YES

#define OS_START_SEC_CODE
#include "tpl_memmap.h"

FUNC(void, OS_CODE) tpl_check_stack(CONST(tpl_proc_id, AUTOMATIC) proc_id)
{
  CONSTP2CONST(tpl_proc_static, AUTOMATIC, OS_APPL_DATA) proc = tpl_stat_proc_table[proc_id];
  CONST(uint32, AUTOMATIC) bottom = (uint32)proc->stack.stack_zone;
  CONST(uint32, AUTOMATIC) top = bottom + proc->stack.stack_size;
  CONST(uint32, AUTOMATIC) sp = proc->context.ic->gpr[1];

  if ((*(proc->stack.stack_zone) != TPL_FULL_STACK_PATTERN) || (sp <= bottom) || (sp > top))
  {
#if (WITH_AUTOSAR == YES) && (WITH_PROTECTION_HOOK == YES)
    tpl_call_protection_hook(E_OS_STACKFAULT);
#else
    tpl_call_shutdown_os(E_OS_STACKFAULT);
#endif
  }
}

#define OS_STOP_SEC_CODE
#include "tpl_memmap.h"

#endif /* WITH_STACK_MONITORING */
