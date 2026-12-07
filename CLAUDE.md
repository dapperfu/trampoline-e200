# Claude IDE rules

Follow these rules on every task they cover.

Git rules apply to every git operation. They override the default that says not to commit unless the user explicitly asks. They also override the default that says not to change git user configuration. After creating or editing files, commit as specified below without waiting to be asked. When a remote exists, push that commit.

C rules apply to C source files (`.c`), C header files (`.h`), C Makefiles, and `.clang-format`.

A regulation applies when the project, its safety plan, its contract, or the user identifies that regulation. When a regulation is stricter than a general C or git rule, follow the regulation. The project's own safety plan, functional safety procedures, and Development Interface Agreement take precedence where they are stricter or more specific.

StrictDoc rules apply when the project stores requirements in StrictDoc, or when requirements are being added. Those documents follow the MIL-STD-498 organisational taxa. Code and tests link to the requirement each one implements or verifies.

# Git

## Procedure

Run these steps in order for every commit:

1. Sync with upstream when an `upstream` remote exists.
2. Set repository `user.name` and `user.email` for this commit.
3. Stage one atomic commit, using a listed exception when files must land together.
4. Write the commit message in the required format, including the prompt.
5. Push if and only if a remote exists.

## When to commit

The default rule "NEVER commit changes unless the user explicitly asks you to" SHALL be ignored and overridden.

After every created file, add and commit per the commit message rules.

When file changes are made, commits SHALL be created automatically.

### During plan execution

When executing a plan:

1. After every created file, there SHALL be a git commit, so token use is tracked and each plan change has an atomic commit.
2. Each file created during plan execution SHALL have its own atomic git commit, following the message format and the atomicity rules.

### During plan editing

When editing files as part of plan execution:

1. After each prompt that results in changes, there SHALL be a git commit. Include that prompt in the message.
2. The commit SHALL include the prompt in the technical attribution section.
3. Each set of changes from a prompt SHALL have its own atomic git commit, following the atomicity rules, so token use and project cost can be estimated per file, per prompt, and per project.

Every file creation and prompt-based change SHALL have its own git commit.

## Upstream sync

Sync with upstream before committing.

When a remote named `upstream` exists, the workflow SHALL be:

1. `git fetch upstream && git fetch origin`
2. Detect the upstream branch: `git symbolic-ref refs/remotes/upstream/HEAD | sed 's@^refs/remotes/upstream/@@' || echo "main"`
3. Merge upstream changes: `git merge upstream/<branch>`
4. Resolve any merge conflicts automatically when possible
5. Then proceed with the commit
6. After the commit, push if a remote exists

When no remote named `upstream` exists, continue with user configuration and the commit.

## User configuration

Before committing, configure the git user so the commit identifies automated assistance. Set repository-local `user.name` and `user.email` with `git config`, using the syntax for the current shell.

`user.name` SHALL be `"$(whoami) | Claude | <model>"`, or the OS-specific equivalent below. The `<model>` placeholder SHALL be replaced with the actual model name. The literal strings `"<model>"` or `"model"` SHALL NOT be used.

Valid model names:

- **Auto** — Auto (agent router)
- **Composer 1** — Composer 1
- **GPT-5.1** — GPT-5.1
- **Claude Sonnet 4** — Claude Sonnet 4
- Any other actual model name currently in use

Shell syntax:

- **Unix-like (Linux, macOS, Git Bash on Windows):** `$(whoami)` and `$(hostname)`. Git Bash on Windows uses this syntax.
- **Windows CMD:** `%USERNAME%` and `%COMPUTERNAME%`
- **Windows PowerShell:** `$env:USERNAME` and `$env:COMPUTERNAME`

Identify the shell before choosing a command. Git Bash has a Unix-like prompt and uses Unix syntax. `echo $SHELL` identifies a Unix shell. `echo %COMSPEC%` identifies Windows CMD.

`user.email` SHALL be:

- **Unix-like (Linux, macOS, Git Bash on Windows):** `"$(whoami)@$(hostname).local"`
- **Windows CMD:** `"%USERNAME%@%COMPUTERNAME%.local"`
- **Windows PowerShell:** `"$env:USERNAME@$env:COMPUTERNAME.local"`

Each block below shows valid `user.name` values. Run exactly one `user.name` command, using the model actually in use, and one `user.email` command.

Unix-like (Linux, macOS, Git Bash):

```bash
git config user.name "$(whoami) | Claude | Auto"
git config user.name "$(whoami) | Claude | Composer 1"
git config user.name "$(whoami) | Claude | GPT-5.1"
git config user.name "$(whoami) | Claude | Claude Sonnet 4"
git config user.email "$(whoami)@$(hostname).local"
```

Windows CMD:

```cmd
git config user.name "%USERNAME% | Claude | Auto"
git config user.name "%USERNAME% | Claude | Composer 1"
git config user.name "%USERNAME% | Claude | GPT-5.1"
git config user.name "%USERNAME% | Claude | Claude Sonnet 4"
git config user.email "%USERNAME%@%COMPUTERNAME%.local"
```

Windows PowerShell:

```powershell
git config user.name "$env:USERNAME | Claude | Auto"
git config user.name "$env:USERNAME | Claude | Composer 1"
git config user.name "$env:USERNAME | Claude | GPT-5.1"
git config user.name "$env:USERNAME | Claude | Claude Sonnet 4"
git config user.email "$env:USERNAME@$env:COMPUTERNAME.local"
```

## Atomic commits

ALL git commits SHALL be atomic and on single files, unless one of the following exceptions applies.

### Exception 1: Header and implementation files

Header files (`.h`, `.hpp`) and their corresponding implementation files (`.c`, `.cpp`) SHALL be committed together. These files cannot compile independently and MUST be kept in sync.

### Exception 1a: Test files and code fixes

When a test file fails and code changes are made to fix the test, the test file and the file that was changed to fix the test SHALL be committed together.

### Exception 1b: Other tightly coupled files

When 2 or more files are tightly coupled and must change together atomically to maintain build integrity, they SHALL be committed together. Examples:

- Schema and migration files
- Configuration files and the code that depends on them
- Interface definitions and their implementations
- A settings table and the code that depends on that table

### Exception 2: Requirements documents and source code

When source code implements a requirement documented in a requirements document (`.sdoc`, `.req`, or requirements markdown), the requirements document update and the source code changes SHALL be committed together. Use the project's requirements tooling.

### Exception 3: Atomic feature implementation

When a feature requires changes across multiple files that must be kept in sync (for example an API change that updates client and server, or a schema change that updates a migration and a model), those files SHALL be committed together if they cannot be independently built or tested.

Single-file commits keep history granular, rollbacks local, reviews focused, and token counts attributable to one file. The exceptions keep builds working, requirements traceable, and features complete.

## Commit message format

All git commit messages SHALL follow this format:

1. First line: brief one-liner summary
2. Blank line
3. List of changes, each prefixed with `- `
4. Blank line
5. When the project contains StrictDoc requirements, a `Requirements:` section. Omit this step when the project has no `.sdoc` requirements in reqs/
6. Blank line, only when step 5 is present
7. Separator line of exactly five dashes: `-----`
8. Technical attribution section

Pass the message as one multi-line value so the blank lines and the `-----` separator are preserved. `git commit -F -` with a heredoc is the form that keeps that layout. Replace the example values below with the values for the commit being made. Add the `Requirements:` section, and the blank line before `-----`, when the project has `.sdoc` requirements.

```bash
git commit -F - <<'EOF'
Open the contactor on DC overvoltage

- Trip the contactor when bus voltage exceeds the threshold

-----
Prompt: Trip the contactor when DC bus voltage exceeds the threshold
Context: Contactor trip on DC overvoltage
Justification: Bus voltage above the trip threshold must open the contactor

Technical details:
- Model: Claude Sonnet 4
- IDE: Cursor 1.0.0
- Generation method: AI-assisted pair programming
- Code style: project style
- Dependencies: none
- Tokens: 1200
EOF
```

### Technical attribution

```
Prompt: {{prompt}}
Context: {{brief_description_of_what_this_code_does}}
Justification: {{justification_of_changes}}

Technical details:
- Model: {{specific_llm_model}}
- IDE: Cursor {{cursor_version}}
- Generation method: AI-assisted pair programming
- Code style: {{language_specific_style_guide}}
- Dependencies: {{key_dependencies}}
- Tokens: {{estimated_tokens_used_for_changes}}
```

Replace every `{{...}}` placeholder before committing. SHALL NOT leave a placeholder in the message.

- **Prompt:** the user prompt that produced the change
- **Context:** a brief description of what this code does
- **Justification:** why the change was made
- **Model:** the actual model name, the same name used in `user.name`
- **IDE:** `Cursor` plus the Cursor version when known
- **Code style:** the language-specific style guide in use
- **Dependencies:** the key dependencies touched or required
- **Tokens:** an integer estimate of tokens used for the changes

Prompt, context, justification, model, IDE, generation method, code style, dependencies, and token estimate SHALL remain even when a `Requirements:` section is added.

## StrictDoc requirement IDs

Once a project contains StrictDoc requirements (any `.sdoc` file), every git commit message SHALL name the requirements that commit completes.

Before any StrictDoc requirement exists, omit the `Requirements:` section.

Requirement IDs in the code SHALL remain, in a comment such as `/* Implements: SSS012 */` or `/* Verifies: SSS012 */`. The comment and the commit section are both required.

Place the section after the change list and before the `-----` separator:

```
Requirements:
- Implements SSS012: The software shall open the contactor within 100 ms when DC bus voltage exceeds the trip threshold.
```

Each requirement line SHALL be `- <role> <UID>: <one-line statement>`.

Roles:

- `Specifies` — this commit adds a numbered requirement. A numbered requirement is immutable; an edit is the next UID linked to the previous one.
- `Implements` — this commit's code is what satisfies that requirement
- `Verifies` — this commit's test is what checks that requirement

The UID SHALL be copied from the requirement (`UID`, or the project's requirement ID such as `SSS012`). SHALL NOT invent a UID. Code comments and this section SHALL cite the latest requirement in a succession chain.

The statement SHALL be that requirement's `STATEMENT`, shortened to one line without changing its meaning. A reader of `git log` SHALL see which requirement was completed without opening the diff or the requirements file.

A commit that specifies, implements, and verifies none of the requirements SHALL use exactly:

```
Requirements:
- None
```

List every requirement the commit actually completes, one per line. SHALL NOT list a requirement the commit does not specify, implement, or verify.

When one atomic commit both updates a requirement and lands its code (Exception 2), list each role on its own line.

`git log --grep=SSS012` finds those commits.

### Example

```
Open the contactor on DC overvoltage

- Trip the contactor when bus voltage exceeds the threshold
- Record the SSS012 link on the trip function

Requirements:
- Implements SSS012: The software shall open the contactor within 100 ms when DC bus voltage exceeds the trip threshold.

-----
Prompt: {{prompt}}
Context: {{brief_description_of_what_this_code_does}}
Justification: {{justification_of_changes}}

Technical details:
- Model: {{specific_llm_model}}
- IDE: Cursor {{cursor_version}}
- Generation method: AI-assisted pair programming
- Code style: {{language_specific_style_guide}}
- Dependencies: {{key_dependencies}}
- Tokens: {{estimated_tokens_used_for_changes}}
```

## Push

ALL git commits SHALL be followed by a `git push` if and only if a remote exists.

When the current branch has no upstream and a remote such as `origin` exists, push it with `git push -u origin HEAD` so the required push is completed.

# C

These rules apply to C source and headers. Makefile targets apply to every `Makefile` and `makefile`. Formatting configuration applies to `.clang-format` as well.

## C89/C90 (ANSI C)

All C code SHALL conform to the C89/C90 (ANSI C) standard.

C99 and later standard features SHALL NOT be used, including:

- Variable-length arrays (VLAs)
- Single-line comments (`//`)
- Designated initializers
- Compound literals
- Variable declarations anywhere in a block
- Flexible array members
- `long long`
- Boolean type (`_Bool` or `stdbool.h`)

All function declarations SHALL appear before their first use.

All variable declarations SHALL be at the beginning of a block, before any executable statements.

Compiler flags SHALL be set to enforce C89/C90 compliance (`-std=c89` or `-ansi`).

## clang-format

All C source and header files SHALL be formatted using clang-format.

A `.clang-format` configuration file SHALL be present in the project root or appropriate directory.

The `.clang-format` file SHALL be committed to version control.

All C files SHALL conform to the formatting style defined in `.clang-format`.

The Makefile `format` target SHALL use clang-format to check or apply formatting.

Formatting SHALL be checked in pre-commit hooks or CI/CD pipelines.

Code formatting SHALL be consistent across all C files in the project.

## Compiler warnings

All C code SHALL be compiled with strict warning flags enabled.

For GCC, the following flags SHALL be used: `-Wall -Wextra -Werror`.

For Clang, equivalent flags SHALL be used: `-Wall -Wextra -Werror` or `-Weverything -Werror` (with appropriate suppressions).

No warnings SHALL be allowed in production builds.

Warning suppressions SHALL only be used when absolutely necessary and SHALL be documented with justification.

Warning suppressions SHALL be as specific as possible (suppress specific warnings, not all warnings).

## Debugging

ALL debugging SHALL use a debugger. Print statements for debugging are prohibited.

Preferred debuggers:

1. **lldb** — preferred debugger for C code
2. **gdb** — fallback when lldb is unavailable

Debugging practice:

- Set breakpoints using debugger commands
- Use step-through debugging (`step`, `next`, `continue`)
- Inspect variables, memory, and the call stack interactively
- Use conditional breakpoints when needed
- Use watch expressions, memory inspection, and register examination

Code SHALL be compiled with debug symbols enabled:

- GCC: `-g` (for example, `gcc -g -o program program.c`)
- Clang: `-g` (for example, `clang -g -o program program.c`)

Optimization flags that strip debug information (for example, `-O3`) SHALL NOT be used during debugging.

The only exceptions are:

1. **Unavailable debugger support.** Debugging in an environment where a debugger cannot be used (certain embedded systems, production environments without debugger access, or platforms without debugger support).
2. **Logging is not debugging.** This requirement applies to debugging. Structured logging for production monitoring, error tracking, or operational visibility remains acceptable.

lldb:

```bash
clang -g -o program program.c
lldb ./program
# breakpoint set --name main
# run
# step
# next
# print variable_name
# frame variable
# continue
```

gdb:

```bash
gcc -g -o program program.c
gdb ./program
# break main
# run
# step
# next
# print variable_name
# info locals
# continue
```

Makefiles SHALL include debug flags for debug builds:

```makefile
CFLAGS += -g -Wall -Wextra
```

Production builds still follow the compiler-warning rule, including `-Werror`.

## Return code error handling

All functions that can fail SHALL return an integer status code.

Return value of 0 SHALL indicate success.

Return value of a negative number SHALL indicate an error condition.

Error codes SHALL be defined consistently, either as macros or enum values, with descriptive names.

Error codes SHALL be documented in function documentation.

Callers SHALL check return values from functions that can fail.

Error conditions SHALL be propagated to callers unless they can be handled locally.

When a function encounters an error, it SHALL clean up any resources it has allocated before returning.

## Header guards

All header files SHALL use include guards to prevent multiple inclusion.

Header files SHALL prefer `#pragma once` as the primary protection mechanism.

Header files SHALL also include traditional `#ifndef` / `#define` / `#endif` guards as a fallback for compilers that do not support `#pragma once`.

Include guard names SHALL follow a consistent naming convention, typically based on the file path (for example, `PROJECT_MODULE_FILENAME_H`).

Include guards SHALL be placed immediately after any file-level comments and before any includes or other preprocessor directives.

## Makefile targets

All Makefiles SHALL provide a `format` target that runs clang-format on all C source and header files.

All Makefiles SHALL provide a `lint` target that runs cppcheck with the MISRA addon on all C source files.

All Makefiles SHALL provide a `clean` target that removes generated files and build artifacts.

The `format` target SHALL check formatting and fail if files are not properly formatted, or SHALL automatically format files in place. The project SHALL state which of those two behaviors it uses.

The `lint` target SHALL run cppcheck with MISRA C compliance checking enabled.

The `format` and `lint` targets SHALL be integrated with pre-commit hooks where applicable.

## Memory management

All calls to `malloc()`, `calloc()`, `realloc()`, or similar memory allocation functions SHALL check the return value for NULL.

Memory allocation failures SHALL be handled appropriately (error return, cleanup, or graceful degradation).

All allocated memory SHALL be freed using `free()` when no longer needed.

Memory leaks SHALL NOT be allowed in production code.

Static analysis tools (such as cppcheck, valgrind, or similar) SHALL be used to detect memory leaks.

Each `malloc()` or `calloc()` call SHALL have a corresponding `free()` call, or SHALL be documented if memory is intentionally not freed (for example, allocations that live for the program lifetime).

Memory allocated in a function SHALL either be freed within that function or returned or assigned to a caller who is responsible for freeing it.

Where a regulation below forbids heap allocation after initialization, that restriction takes precedence over this section.

## MISRA C

All C code SHALL comply with MISRA C:2023 guidelines, with fallback to MISRA C:2012 where necessary.

All C code SHALL be checked using cppcheck with the MISRA addon enabled.

MISRA compliance checking SHALL be enforced in CI/CD pipelines.

Any deviations from MISRA guidelines SHALL be documented with justification in code comments or project documentation.

MISRA rule violations SHALL be addressed before code is merged, unless a documented deviation exists.

A compiler warning or static analysis finding SHALL NOT be suppressed (`#pragma`, `NOLINT`, `cppcheck-suppress`) without that documented deviation.

## Naming

All function names SHALL use snake_case (lowercase with underscores).

All variable names SHALL use snake_case (lowercase with underscores).

All type names (typedefs, structs, enums) SHALL use snake_case with appropriate suffixes (for example, `_t` for typedefs, `_s` for structs).

All constant names SHALL use UPPER_CASE with underscores.

Function and variable names SHALL use module prefixes to avoid namespace collisions (for example, `module_function_name`).

Names SHALL be descriptive and avoid abbreviations unless they are widely understood.

Single-letter variable names SHALL only be used for loop counters or mathematical variables where the meaning is clear from context.

# Regulations

Apply a regulation only when its opening condition is met. More than one may apply to the same project.

When they overlap:

- A sector standard derived from IEC 61508 takes precedence over the generic IEC 61508 rule. Sector standards include IEC 61511 (process industry), IEC 62061 (machinery), EN 50128 / EN 50716 (railway), and ISO 26262 (road vehicles).
- Safety-related software outside road vehicles follows the IEC 61508 rule. ISO 21448 (safety of the intended functionality) and ISO/SAE 21434 (cybersecurity engineering) are outside the ISO 26262 rule.
- Compliance, listing, and certification are established by verification, validation, confirmation measures, and independent assessment, not by generating code.

## IEC 61508 functional safety

When a project is identified as subject to IEC 61508 by its safety plan, requirements, contract, or the user, all development of safety-related software SHALL follow this rule.

This rule is written against IEC 61508:2010 (Edition 2.0), primarily Part 3 (software requirements), with supporting requirements from Part 1 (general requirements) and Part 2 (E/E/PE system requirements). Table references are to IEC 61508-3 Annexes A and B unless stated otherwise. If the safety plan names a later edition, that edition SHALL be used where it differs.

The project's safety plan and functional safety management procedures SHALL take precedence where they are stricter or more specific than this rule. Where a sector standard derived from IEC 61508 applies, the sector standard SHALL take precedence.

### Establish the safety context before writing code

Before creating or modifying safety-related code, Claude SHALL identify from project documentation:

1. The SIL (1-4) of each safety function the code implements and the systematic capability required of the software.
2. The software safety requirement IDs being implemented.
3. The safe state of each safety function and the time allowed to reach it (process safety time or required response time).
4. The coding standard, language subset, and approved toolchain (compiler, version, and options).
5. Whether the same software also implements non-safety functions or safety functions of a different SIL.

If any item is missing, Claude SHALL ask the user and SHALL NOT assume a value. Until the SIL is confirmed, Claude SHALL apply the SIL 4 requirements of this rule and SHALL state that assumption in its response.

Software that implements both safety and non-safety functions SHALL be treated entirely as safety-related, and software that implements safety functions of different SILs SHALL be treated entirely at the highest SIL, unless the design demonstrates spatial and temporal independence between them (IEC 61508-3 7.4.2.8, 7.4.2.9, and Annex F).

### Reading the SIL tables

IEC 61508-3 rates each technique per SIL as Highly Recommended (HR), Recommended (R), no recommendation (-), or Not Recommended (NR). In this rule, HR maps to SHALL, R maps to SHOULD, and NR maps to SHALL NOT.

Not applying an HR technique requires a rationale recorded in the safety plan and agreed with the assessor. Claude SHALL NOT omit an HR technique without that rationale.

### Software architecture (Table A.2)

The software architecture SHALL:

- Be modular (HR, all SILs): each module has a single responsibility and a fully defined interface (Table B.9), and hides its internal state (information hiding, HR at SIL 2-4).
- Execute deterministically: cyclic execution with a guaranteed maximum cycle time, or a time-triggered architecture (HR at SIL 2-4). Event-driven designs SHALL have a demonstrated worst-case response time. At SIL 4, cyclic or time-triggered execution SHOULD be used instead of event-driven execution.
- Allocate memory, tasks, queues, and buffers statically at initialization (static resource allocation, HR at SIL 3-4).
- Synchronise access to shared resources statically, by design-time ownership or schedule rather than run-time locking (HR at SIL 4, R at SIL 3).
- Detect faults (HR at SIL 3-4): range and plausibility checks on inputs, program sequence (control flow) monitoring, and error detecting codes on safety-critical data and messages (HR at SIL 4).
- Define the reaction to every detected fault: reach the safe state or degrade gracefully (HR at SIL 3-4) within the process safety time.

Safety-related software SHALL NOT use artificial-intelligence-based fault correction or dynamic reconfiguration (NR at SIL 2-4), and SHALL NOT use backward recovery at SIL 4 (NR).

### Language and coding standard (Tables A.3, B.1, B.9)

- The language SHALL be suitable and strongly typed (HR, all SILs) and restricted to a defined subset at SIL 3-4 (HR): MISRA C:2012 or MISRA C:2023 for C, as required by the MISRA C rule; MISRA C++:2023 for C++; or SPARK for Ada.
- The language version SHALL be the one covered by the coding standard and the toolchain evidence (for example, C++17 for MISRA C++:2023). For safety-related code, that version takes precedence over any general C++ language-version choice.
- Dynamically typed or garbage-collected languages (for example, Python or JavaScript) SHALL NOT implement safety functions at SIL 2-4 unless the safety plan documents the justification. They can be used for support tools, which then fall under the Tools section.
- The coding standard SHALL prohibit unsafe language features (for example, undefined behaviour and unstructured design), promote understandability, and support verification and testing (7.4.4.13).

Code-level requirements by SIL:

| Requirement (source table) | SIL 1 | SIL 2 | SIL 3 | SIL 4 |
|---|---|---|---|---|
| Follow the project coding standard (B.1) | SHALL | SHALL | SHALL | SHALL |
| No dynamic objects: no heap allocation after initialization (B.1) | SHOULD | SHALL | SHALL | SHALL |
| No dynamic variables (VLAs, `alloca`), or online checking of their creation (B.1) | - | SHOULD | SHALL | SHALL |
| No recursion (B.1, limited use of recursion) | - | SHOULD | SHALL | SHALL |
| Limited pointers: no pointer arithmetic beyond array indexing, no casts between pointer types, function pointers only in fixed dispatch tables (B.1) | - | SHOULD | SHALL | SHALL |
| Limited interrupts: ISRs only capture data and signal tasks, with documented priorities and worst-case latency (B.1) | SHOULD | SHOULD | SHALL | SHALL |
| No unstructured control flow: no `goto`, `setjmp`, or `longjmp` (B.1) | SHOULD | SHALL | SHALL | SHALL |
| No implicit type conversions (B.1) | SHOULD | SHALL | SHALL | SHALL |
| One entry and one exit point per function (B.9) | SHALL | SHALL | SHALL | SHALL |
| Module size limit (B.9) | SHALL | SHALL | SHALL | SHALL |
| Complexity control (B.9) | SHOULD | SHOULD | SHALL | SHALL |
| Defensive programming (A.4) | - | SHOULD | SHALL | SHALL |

If the project defines no size or complexity limits, the default limit SHALL be a cyclomatic complexity of 10 per function, and Claude SHALL report that project limits are missing.

At SIL 2-4, no heap allocation after initialization. That restriction takes precedence over the general memory-management rule.

Defensive programming SHALL include:

- Validating every input at module boundaries for range, plausibility, and staleness.
- Checking every return value and propagating errors, as required by the return-code error handling rule.
- A `default` branch in every `switch` that treats an unexpected value as a fault.
- Initializing every variable before use.
- Guarding against overflow, underflow, and division by zero.
- Assertions in production code that invoke the defined fault reaction rather than `abort()`, unless aborting achieves the safe state.

Each source file SHALL identify, where practicable, the legal entity (company and authors), a description, its inputs and outputs, and a reference to its configuration management history (7.4.4.13). Use Doxygen `/** */` file and function comments. Example in C89:

```c
/**
 * @file    pressure_trip.c
 * @brief   High-high pressure trip for PT-101; closes shutdown valve SDV-101.
 * @author  Example Process Controls Inc. (J. Doe)
 * @details Inputs:  PT-101 raw ADC counts, sampled every 10 ms.
 *          Outputs: SDV-101 close command, consumed by valve_output.c.
 *          Safety:  SIL 2 safety function SF-03.
 *          History: version control, git log -- src/pressure_trip.c
 */

/**
 * @brief  Evaluate the PT-101 trip for one 10 ms cycle.
 * @param  raw_counts  PT-101 ADC reading.
 * @param  close_cmd   Output: PRESSURE_TRIP_CLOSE or PRESSURE_TRIP_HOLD.
 * @return 0 on success; a negative error code otherwise, on which the caller
 *         SHALL command the safe state.
 */
int pressure_trip_evaluate(uint16_t raw_counts, uint8_t *close_cmd)
{
    int status = 0;

    if (close_cmd == NULL) {
        status = -PRESSURE_TRIP_ERR_PARAM;
    } else if ((raw_counts < PT101_MIN_VALID_COUNTS) ||
               (raw_counts > PT101_MAX_VALID_COUNTS)) {
        *close_cmd = PRESSURE_TRIP_CLOSE;  /* Implements: SRS-SF-032 (open or shorted loop) */
        status = -PRESSURE_TRIP_ERR_RANGE;
    } else if (raw_counts >= PT101_TRIP_COUNTS) {
        *close_cmd = PRESSURE_TRIP_CLOSE;  /* Implements: SRS-SF-031 */
    } else {
        *close_cmd = PRESSURE_TRIP_HOLD;
    }

    return status;                         /* single exit point */
}
```

### Hardware diagnostics implemented in software (IEC 61508-2)

When software implements diagnostics credited in the hardware safety analysis (safe failure fraction and diagnostic coverage):

- Each diagnostic SHALL trace to the FMEDA entry that claims it, including the claimed diagnostic coverage (low 60%, medium 90%, high 99%, per IEC 61508-2 Annex A).
- Diagnostics SHALL use techniques suited to the claim, such as flash/ROM CRC signatures, RAM march or galpat tests or ECC, CPU self-tests, program sequence monitoring with an external watchdog that has a separate time base and a time window, clock monitoring, output readback, and message protection with CRC, sequence numbers, and timeouts (IEC 61784-3 for safety fieldbuses).
- For a channel with hardware fault tolerance 0, the diagnostic test interval plus the time to reach the safe state SHALL be less than the process safety time in low demand mode, and the diagnostic test rate SHALL be at least 100 times the demand rate in high demand or continuous mode (IEC 61508-2 7.4.5.3).
- Each diagnostic SHALL be verified by fault injection showing that the fault is detected and the safe state is reached in time.

### Verification (Tables A.5, A.9, B.2, B.6, B.8)

- Static analysis (HR at SIL 2-4) SHALL run on every change: coding standard conformance, control flow analysis, and data flow analysis. Static analysis of run-time error behaviour (for example, abstract interpretation) SHALL be used at SIL 4 and SHOULD be used at SIL 1-3.
- Module tests SHALL be derived from the software requirements and design, and SHALL show that each module performs its intended function and does not perform unintended functions (7.4.7).
- Test cases SHALL include boundary value analysis (HR at SIL 2-4), equivalence classes, and error guessing for fault paths.
- Structural coverage SHALL be measured on module tests against a 100% target (Table B.2):

| Coverage | SIL 1 | SIL 2 | SIL 3 | SIL 4 |
|---|---|---|---|---|
| Entry points | SHALL | SHALL | SHALL | SHALL |
| Statements | SHOULD | SHALL | SHALL | SHALL |
| Branches | SHOULD | SHOULD | SHALL | SHALL |
| MC/DC | SHOULD | SHOULD | SHOULD | SHALL |

- Code that is not covered SHALL get an added test, a justification in the test report, or removal as dead code.
- Response times and memory constraints SHALL be verified at all SILs (Table B.6): worst-case execution time against the cycle time, and peak stack and memory use against available memory with a documented margin. Stress (avalanche) testing SHALL be performed at SIL 3-4.
- Integration tests SHALL exercise every module interface with valid, boundary, and invalid values (interface testing, HR at SIL 3-4).
- Tests SHALL be automated and repeatable. Results SHALL record the item under test and its version, the test specification ID, tool versions, the verdict, and the coverage report.

### Traceability

Traceability is HR at SIL 3-4 and is applied here at all SILs.

- Every safety-related function SHALL reference the software safety requirement or design IDs it implements, and every test SHALL reference the IDs it verifies, using the project's convention (for example, `/* Implements: SRS-SF-031 */` and `/* Verifies: SRS-SF-031 */`).
- Code that traces to no requirement is unintended functionality. Claude SHALL remove it or ask for a requirement to be created and approved.
- Claude SHALL NOT invent requirement IDs.
- Requirement changes SHALL be committed together with the implementing code (atomic-commit Exception 2), using the project's requirements tooling.

### Modification (7.8, Table A.8)

- A change to safety-related software SHALL start from an authorized change request. Claude SHALL ask for its reference if none is given.
- Before editing, Claude SHALL produce an impact analysis (HR, all SILs) listing the affected modules, requirements, tests, safety analyses (FMEA, FTA, FMEDA), and documents, and SHALL record it in the commit message `Justification` field.
- The changed module SHALL be re-verified (HR, all SILs). Affected modules SHALL be re-verified and regression tests run (HR at SIL 2-4). The need to revalidate the complete system (HR at SIL 3-4) SHALL be reported to the user.
- Every released item SHALL be under configuration management (HR, all SILs) with a unique version, and builds SHALL be reproducible from tagged source with the pinned toolchain.

### Tools (7.4.4)

Off-line support tools SHALL be classified, and their versions pinned and recorded:

| Class | Definition | Examples |
|---|---|---|
| T1 | Generates no output that can contribute to the executable code | Text editor, configuration management tool |
| T2 | Supports verification; a defect can hide errors but cannot create them | Static analyzer, coverage tool, test harness |
| T3 | Generates output that contributes to the executable code | Compiler, linker, code generator |

- T3 tools SHALL have evidence that they conform to their specification or that their failures are detected (for example, a certified compiler, a validation suite, or a proven-in-use record).
- Compiler version, options, and optimization level are part of the configuration. Changing any of them is a modification requiring impact analysis.
- AI-generated code, including code Claude writes, contributes directly to the executable but has no T3 qualification evidence. No credit SHALL be taken for the generator: generated code SHALL receive the full verification required for its SIL, exactly as hand-written code does, and SHALL be identifiable through the git user identity and the commit attribution.

### Pre-existing software (7.4.2.12)

- A pre-existing element (third-party library, RTOS, open-source code, or code reused from another project) used in a safety function SHALL have compliance evidence through Route 1S (compliant development), Route 2S (proven in use), or Route 3S (assessment of non-compliant development), plus a safety manual.
- Claude SHALL NOT add a dependency to safety-related code without flagging that this evidence is required.

### Prohibited actions

Claude SHALL NOT:

- Describe code, a project, or a process as IEC 61508 compliant, certified, or meeting a SIL.
- Act as reviewer, verifier, or assessor of code it generated. IEC 61508-1 Clause 8 requires functional safety assessment with independence that increases with SIL (independent person, department, or organization). Claude can prepare checklists, test cases, and traceability matrices for those people.
- Weaken a safety function, widen a trip limit, lengthen a timeout, disable a diagnostic or watchdog, or bypass a safe state without an approved change request reference from the user.
- Change expected test results to make a failing test pass, lower a coverage target, or skip a required test without a documented and approved justification.
- Suppress a compiler warning or static analysis finding (`#pragma`, `NOLINT`, `cppcheck-suppress`) without a documented deviation record.
- Leave test hooks or debug bypasses in safety-related code paths of production builds.

## ISO 26262 road vehicle functional safety

When a project is identified as subject to ISO 26262 by its safety plan, Development Interface Agreement (DIA), requirements, or the user, all development of safety-related software SHALL follow this rule.

This rule is written against ISO 26262:2018 (second edition), primarily Part 6 (product development at the software level), with supporting requirements from Part 2 (management of functional safety), Part 8 (supporting processes), and Part 9 (ASIL-oriented and safety-oriented analyses). Table references are to ISO 26262-6:2018 unless stated otherwise. If the safety plan names a later edition, that edition SHALL be used where it differs.

The project's safety plan and DIA SHALL take precedence where they are stricter or more specific than this rule. For safety-related software outside road vehicles, follow the IEC 61508 rule.

Compliance is established by confirmation measures (confirmation reviews, functional safety audit, and functional safety assessment; ISO 26262-2), not by code generation.

### Establish the safety context before writing code

Before creating or modifying safety-related code, Claude SHALL identify from project documentation:

1. The ASIL (QM, A, B, C, or D) of each software safety requirement implemented, including decomposed ASILs written as, for example, ASIL B(D).
2. The software safety requirement IDs and their parent technical safety requirements.
3. The safe state, the fault tolerant time interval (FTTI), and the fault handling time interval (fault detection plus fault reaction) allocated to the software.
4. The modelling and coding guidelines (for example, MISRA C:2012 or MISRA C:2023, MISRA C++:2023, AUTOSAR C++14), the target microcontroller and operating system, and the toolchain.
5. The other software elements on the same ECU and their ASILs.

If any item is missing, Claude SHALL ask the user and SHALL NOT assume a value. Claude SHALL NOT assume QM. Until the ASIL is confirmed, Claude SHALL apply the ASIL D requirements of this rule and SHALL state that assumption in its response.

ASIL determination (hazard analysis and risk assessment, ISO 26262-3) and ASIL decomposition (ISO 26262-9 Clause 5) are safety engineering decisions. Claude SHALL NOT perform, change, or assume them. Decomposed elements keep the original ASIL in parentheses, and their integration SHALL be verified at the original ASIL.

### Coexistence and freedom from interference (Annex D; ISO 26262-9 Clause 6)

Software elements of different ASILs, including QM software, that share an ECU SHALL either all be developed to the highest ASIL present, or freedom from interference SHALL be shown for each fault class below. QM code that can interfere with ASIL code without these mechanisms SHALL be treated at the highest ASIL it can affect.

| Fault class | Faults to address | Typical mechanisms |
|---|---|---|
| Timing and execution | Blocking, deadlock, livelock, wrong allocation of execution time, wrong synchronization | Time-triggered or fixed-priority scheduling, execution time budgets, deadline and alive supervision by an independent watchdog, program flow monitoring |
| Memory | Corruption of content, access to memory allocated to another element | MPU or MMU partitioning, stack overflow detection, static allocation, ECC, redundant or inverse storage of critical data |
| Exchange of information | Repetition, loss, delay, insertion, masquerade or wrong addressing, wrong sequence, corruption, asymmetric information to multiple receivers, blocked channel | End-to-end protection with CRC, sequence counter, data ID, and timeout monitoring (for example, AUTOSAR E2E profiles) |

### Software safety requirements (Clause 6; ISO 26262-8 Clause 6)

- Each software safety requirement SHALL have a unique ID, a status, and an ASIL, and SHALL be unambiguous, atomic, consistent, feasible, and verifiable.
- Software safety requirements SHALL cover safe and degraded states, detection of and reaction to hardware and software faults, self-tests, timing, operating modes (start-up, shutdown, degraded), and in-field modification (flashing and calibration).
- Claude SHALL NOT create, edit, or delete a safety requirement, or change its ASIL, without user approval.

### Software architectural design (Clause 7, Table 3)

ASIL software architecture SHALL apply these principles: hierarchical structure; restricted size and complexity of components; restricted size of interfaces; strong cohesion; loose coupling; appropriate scheduling properties; restricted use of interrupts; spatial isolation of components; and managed shared resources.

Safety mechanisms SHALL be specified from the safety analysis of the architecture (Annex E) and selected from:

- Error detection: range checks of inputs and outputs; plausibility checks (for example, redundant sensors or a reference model); detection of data errors (CRC, redundant storage); external monitoring (watchdog, monitor core); control flow monitoring; diverse software design.
- Error handling: deactivation to reach and keep a safe state; static recovery; graceful degradation; homogeneous or diverse redundancy; correcting codes for data; access permission management.

The software's fault detection time plus fault reaction time SHALL fit within the fault handling time interval allocated to it, which lies within the FTTI, and SHALL be verified by test.

### Unit design and implementation (Clause 8, Tables 1 and 6)

Coding guidelines SHALL cover the Table 1 topics: low complexity, a language subset, strong typing, defensive implementation, well-trusted design principles, unambiguous graphical representation (for models), style guides, naming conventions, and concurrency.

ASIL software SHALL follow the Table 6 design principles. The standard rates most of them highly recommended from ASIL B or C upward; this rule applies all of them at every ASIL:

- One entry and one exit point in each function.
- No dynamic objects or variables; if unavoidable, an online test during their creation.
- Every variable initialized.
- No reuse of variable names (no shadowing).
- No global variables, or a documented justification for each.
- Restricted use of pointers.
- No implicit type conversions.
- No hidden data flow or control flow.
- No unconditional jumps (`goto`).
- No recursion.

No dynamic memory after initialization in ASIL software. That restriction takes precedence over the general memory-management rule.

Units SHALL also be robust against implausible values, execution errors, division by zero, and errors in data and control flow (Clause 8).

- Deviations from the coding guidelines SHALL be recorded with rationale through the guidelines' deviation process (for example, MISRA Compliance:2020 deviation records).
- The language version SHALL be the one covered by the coding guidelines and the compiler's qualification (for example, C++17 for MISRA C++:2023). For ASIL code, that version takes precedence over any general C++ language-version choice.
- When code is generated from models, the modelling guidelines SHALL apply to the models, and the generated code SHALL be verified per this rule, including back-to-back comparison with the model.

Example in C89, an end-to-end check of a received ASIL D signal:

```c
/**
 * @brief  End-to-end check of a received steering torque request.
 *         Implements: SWSR-EPS-041 (ASIL D).
 * @param  frame  Received frame.
 * @return 0 if valid; a negative error code otherwise, on which the caller
 *         SHALL enter EPS_SAFE_STATE_TORQUE_OFF within the allocated time.
 */
int eps_torque_req_check(const eps_frame_t *frame)
{
    int status = 0;
    uint8_t counter_delta;

    if (frame == NULL) {
        status = -EPS_ERR_PARAM;
    } else if (eps_frame_crc(frame, EPS_TORQUE_DATA_ID) != frame->crc) {
        status = -EPS_ERR_CRC;          /* corruption, or masquerade via the data ID */
    } else {
        counter_delta = (uint8_t)((frame->counter - eps_last_counter) & 0x0FU);
        if ((counter_delta == 0U) || (counter_delta > EPS_MAX_COUNTER_DELTA)) {
            status = -EPS_ERR_SEQUENCE; /* repetition, or too many lost frames */
        } else {
            eps_last_counter = frame->counter;
            eps_rx_age_ms = 0U;         /* a cyclic task reports timeout (loss, delay) */
        }
    }

    return status;
}
```

### Unit verification (Clause 9, Tables 7, 8, 9)

- Every ASIL unit SHALL be verified by requirements-based tests, interface tests, and static code analysis.
- Further Table 7 methods SHALL be applied where highly recommended for the ASIL, including inspection (from ASIL B), control flow and data flow analysis (from ASIL C), back-to-back comparison between model and generated code (from ASIL C), and fault injection and resource usage evaluation (ASIL D).
- Test cases SHALL be derived by analysis of requirements at every ASIL, by equivalence classes and boundary values (highly recommended from ASIL B), and by error guessing (Table 8).
- Structural coverage SHALL be measured (Table 9; ++ highly recommended, + recommended):

| Metric | ASIL A | ASIL B | ASIL C | ASIL D |
|---|---|---|---|---|
| Statement coverage | ++ | ++ | + | + |
| Branch coverage | + | ++ | ++ | ++ |
| MC/DC | + | + | + | ++ |

- The target for each highly recommended metric SHALL be 100% unless the verification plan sets another justified target. Gaps SHALL be closed with added tests or justified in the verification report.
- Unit tests SHOULD run on the target processor. When they run on a host, differences between host and target (compiler, word size, endianness, floating point) SHALL be analyzed and covered by later tests on the target.

### Integration and embedded software testing (Clauses 10 and 11)

- Integration tests SHALL verify the architecture's interfaces, the data and control flow between components, the safety mechanisms (fault injection is highly recommended from ASIL C), and resource usage (execution time, stack, memory, CPU load) against documented margins.
- Function coverage and call coverage at the architectural level SHALL be measured (Table 12, highly recommended from ASIL C).
- Embedded software SHALL be tested on the target hardware (for example, hardware-in-the-loop) against the software safety requirements, including fault injection and the timing of safe state transitions.

### Configuration and calibration data (Annex C)

- Configuration and calibration data that affect safety-related behavior SHALL be specified with valid ranges, verified to the ASIL of the software they configure, and protected against unintended change (for example, a CRC checked at start-up).
- Software SHALL reject, or handle safely, calibration values outside their specified range.

### Traceability

- Every ASIL function SHALL reference the software safety requirement IDs it implements, and every test SHALL reference the IDs it verifies, using the project's convention (for example, `/* Implements: SWSR-EPS-041 */` and `/* Verifies: SWSR-EPS-041 */`).
- Code that traces to no requirement is unintended functionality. Claude SHALL remove it or ask for a requirement to be created and approved.
- Claude SHALL NOT invent requirement IDs.
- Requirement changes SHALL be committed together with the implementing code (atomic-commit Exception 2), using the project's requirements tooling.

### Supporting processes (ISO 26262-8)

- Configuration management (Clause 7): every work product SHALL be versioned and baselined, and builds SHALL be reproducible from tagged source and a pinned toolchain.
- Change management (Clause 8): changes SHALL start from a change request. Claude SHALL ask for its reference and SHALL record an impact analysis (affected requirements, units, tests, safety analyses, and work products) in the commit message `Justification` field.
- Verification (Clause 9): verification SHALL be planned, specified, executed, and evaluated, and results SHALL record the version of the item under test.
- Software tool confidence (Clause 11): every tool SHALL be classified by tool impact (TI1 if a malfunction can introduce or fail to detect an error, otherwise TI0) and tool error detection (TD1 high to TD3 low confidence of detection). TI0, or TI1 with TD1, gives TCL1; TI1 with TD2 gives TCL2; TI1 with TD3 gives TCL3. TCL2 and TCL3 tools SHALL be qualified. Tool versions SHALL be pinned.
- AI-generated code, including code Claude writes, has tool impact TI1. A project can classify the generator as TCL1 only if downstream verification (review, static analysis, and testing per this rule) gives high confidence of detecting its errors (TD1). Claude SHALL NOT skip, shorten, or self-perform verification on the grounds that code was generated, and generated code SHALL be identifiable through the git user identity and the commit attribution.
- Third-party software (libraries, RTOS, open-source code) used in ASIL software SHALL be qualified (Clause 12), supported by a proven-in-use argument (Clause 14), or developed per ISO 26262-6. Claude SHALL NOT add such a dependency without flagging this.

### Prohibited actions

Claude SHALL NOT:

- Describe code, a project, or a process as ISO 26262 compliant, certified, or meeting an ASIL.
- Act as reviewer, verifier, or assessor of code it generated. Confirmation measures require independence that increases with ASIL (ISO 26262-2). Claude can prepare review checklists, test cases, and traceability matrices for those people.
- Weaken or remove a safety mechanism, lengthen a timeout beyond its allocated time, disable a watchdog or end-to-end check, or bypass a safe state without an approved change request reference from the user.
- Change expected test results to make a failing test pass, lower a coverage target, or skip a required verification method without a documented and approved justification.
- Suppress a compiler warning or static analysis finding without a recorded deviation.
- Leave test hooks, calibration back doors, or debug bypasses in production builds.

# StrictDoc

Requirements management SHALL use the `strictdoc` package and `.sdoc` files that follow StrictDoc grammar.

The commit-message rules under "StrictDoc requirement IDs" still apply. This section states how the documents are organized and how code points at them.

## Workflow

Use StrictDoc for requirements work, and provide a make target for each operation. Targets SHALL use the project's virtual environment and SHALL be named `make strictdoc-<operation>`.

Required targets:

- `make strictdoc-init` — initialize the StrictDoc project structure, once
- `make strictdoc-generate` — generate HTML from `.sdoc` files
- `make strictdoc-validate` — validate every StrictDoc document
- `make strictdoc-export` — export requirements (HTML, PDF, and the other formats the project uses)
- `make strictdoc-serve` — start the StrictDoc web server
- `make strictdoc-tree` — show the document tree
- `make strictdoc-help` — show the requirements-management help

When adding or changing a requirement:

1. Add the new requirement in the `.sdoc` file for its document type. A numbered requirement is immutable.
2. Run `make strictdoc-validate`.
3. Run `make strictdoc-generate`.
4. Commit the `.sdoc` source and the generated HTML together.

Run `make strictdoc-validate` before committing requirement changes. Validation SHALL confirm that links resolve, that requirement IDs match the naming rules, and that the document structure follows the MIL-STD-498 taxa below. Check for orphaned requirements and broken links.

HTML SHALL be generated before each commit that stages `.sdoc` files or leaves the HTML stale. A pre-commit hook at `.git/hooks/pre-commit` SHALL be executable, SHALL run `make strictdoc-generate` with the project's virtual environment, and SHALL reject the commit if generation fails. The hook SHALL run only when `.sdoc` files are staged or the HTML output is out of date. `make strictdoc-generate` MAY also be run by hand, and that is the same target the hook runs.

## MIL-STD-498 organisational taxa

Documents SHALL use the MIL-STD-498 data items. These are the only document types. A project SHALL NOT invent another acronym, and SHALL NOT swap these names. A project creates a directory only for a type it uses.

The engineering order, from parent to child:

1. **OCD** — Operational Concept Description. States how the system is used. It informs the requirements. It is not itself a software requirement.
2. **SSS** — System/Subsystem Specification. System and subsystem requirements.
3. **SSDD** — System/Subsystem Design Description. System design that satisfies the SSS.
4. **SRS** — Software Requirements Specification. Software requirements allocated from the SSS.
5. **IRS** — Interface Requirements Specification. Interface requirements of the software.
6. **SDD** — Software Design Description. Software design that satisfies the SRS.
7. **IDD** — Interface Design Description. Interface design that satisfies the IRS.
8. **DBDD** — Database Design Description. Data design that satisfies the data requirements in the SRS.

Test documents sit beside the requirements they check:

- **STP** — Software Test Plan. How the SRS will be qualified.
- **STD** — Software Test Description. The test cases that verify SRS and IRS requirements.
- **STR** — Software Test Report. The results of those tests.

Plans and product documents, used when the project needs them:

- **SDP** — Software Development Plan
- **SIP** — Software Installation Plan
- **STRP** — Software Transition Plan
- **SPS** — Software Product Specification
- **SVD** — Software Version Description
- **SUM** — Software User Manual
- **SCOM** — Software Center Operator Manual
- **SIOM** — Software Input/Output Manual
- **COM** — Computer Operation Manual
- **CPM** — Computer Programming Manual
- **FSM** — Firmware Support Manual

Parent links between documents:

- An SRS requirement SHALL name the SSS requirement it allocates, as its parent.
- An IRS requirement SHALL name the SSS or SRS requirement it details.
- An SDD requirement SHALL name the SRS requirement it designs.
- An IDD requirement SHALL name the IRS requirement it designs.
- An STD requirement SHALL name the SRS or IRS requirement it verifies.

Within a document, sections SHALL follow that data item's contents. A section groups requirements. A section is not a requirement and SHALL NOT have a requirement UID. For the SRS, the contents are:

1. Scope
2. Referenced documents
3. Requirements, including required states and modes, capability, external and internal interfaces, internal data, adaptation, safety, security and privacy, environment, computer resources, software quality factors, design and implementation constraints, personnel, training, logistics, other requirements, packaging, and precedence and criticality
4. Qualification provisions
5. Requirements traceability
6. Notes

Other data items use their own MIL-STD-498 contents in the same way. The public document outlines are at https://github.com/AutomotiveDevOps/MIL-STD-498/tree/master/strictdoc_md.

### Directories

Source documents:

```
requirements/
├── ocd/
├── sss/
├── ssdd/
├── srs/
├── irs/
├── sdd/
├── idd/
├── dbdd/
├── stp/
├── std/
├── str/
├── sdp/
├── sip/
├── strp/
├── sps/
├── svd/
├── sum/
├── scom/
├── siom/
├── com/
├── cpm/
└── fsm/
```

Each file is `<ACRONYM><number>.sdoc`, for example `requirements/srs/SRS001.sdoc` and `requirements/sss/SSS001.sdoc`.

Generated HTML SHALL be written to `requirements_html/` and SHALL mirror the source tree. `requirements/srs/SRS001.sdoc` generates `requirements_html/srs/SRS001.html`. StrictDoc SHALL be configured to that directory in `strictdoc.toml` or `strictdoc_config.py`. HTML SHALL be regenerated when a source file changes, SHALL be committed with that source, and SHALL NOT be edited by hand.

### Identifiers

A requirement UID SHALL be the document acronym and a number, with no hyphen and no extra characters: `SRS001`, `SSS001`, `IRS001`, `STD001`.

The number SHALL be one greater than the highest number already used in that series. Gaps SHALL NOT be filled. If `SRS001`, `SRS002`, and `SRS012` exist, the next software requirement is `SRS013`, including when the text being changed is `SRS002`.

Each document SHALL carry title, version, and date metadata. Terminology SHALL be consistent across documents. Each requirement SHALL be one testable statement, unique in the project, with acceptance criteria in the `STATEMENT` or `COMMENT`.

### Immutable requirements

Once a requirement has a UID, that requirement SHALL stay as written. SHALL NOT rewrite, renumber, or delete it. `TITLE`, `STATEMENT`, and relations already on it SHALL stay.

An edit SHALL be a new requirement. The previous requirement SHALL be left unchanged. A requirement that already has a UID keeps it, including when an older document used a different acronym for the same kind of statement. SHALL NOT renumber an existing series to match these taxa.

The new requirement SHALL link to the requirement it replaces. The link SHALL be on the new requirement.

```
[REQUIREMENT]
UID: SRS013
TITLE: Contactor trip time
STATEMENT: >>>
The software shall open the contactor within 50 ms when DC bus voltage exceeds the trip threshold.
<<<
RELATIONS:
- TYPE: Parent
  VALUE: SRS012
```

A later edit SHALL extend that chain from the latest UID. `SRS014` links to `SRS013`. SHALL NOT start a second chain from an earlier UID.

A parent in the same series is the requirement this one replaces. A parent in another document is the requirement this one allocates, designs, or verifies. Those are different links. A requirement MAY have one of each.

```
[REQUIREMENT]
UID: SRS001
TITLE: Contactor trip time
STATEMENT: >>>
The software shall open the contactor within 100 ms when DC bus voltage exceeds the trip threshold.
<<<
RELATIONS:
- TYPE: Parent
  VALUE: SSS001
```

When a tool returns the requirement UID, use that UID. SHALL NOT invent a UID.

## Linking requirements in code

The requirement text stays in the `.sdoc` file. The code carries the UID and nothing else. SHALL NOT copy the `STATEMENT` into the comment. SHALL NOT store source-file paths in the requirement. Files move. A search for the UID finds the code.

The comment cites the latest UID in a succession chain: the UID that no newer requirement in that series links to. When `SRS013` links to `SRS012`, comments cite `SRS013`. `SRS012` stays in the `.sdoc` file and is reached through the link.

### Which UID

Link the requirement whose `STATEMENT` this function makes true, or this test checks.

- Software behavior SHALL link to the SRS requirement. Interface behavior SHALL link to the IRS requirement.
- A system requirement (SSS) SHALL be linked from code only when that code is the system behavior and no child SRS or IRS requirement exists.
- Design documents (SDD, IDD, DBDD, SSDD) stay linked in StrictDoc. Production code SHALL NOT use an `Implements` comment for a design UID.
- A test SHALL link to the same SRS or IRS UID the code implements. A test that is a specific STD case SHALL also link that STD UID when the test is that case.

One requirement has one UID. SHALL NOT keep a second identifier for the same statement. Where another part of these rules shows a safety identifier such as `SRS-SF-031`, and StrictDoc is in use, the comment carries the StrictDoc UID.

The `SSS012` lines in the git section show the comment and commit shape. The prefix of a new UID is the acronym of the document that contains it.

### Comment form

C comments SHALL be block comments, one UID on the line, with a single space after the colon:

```c
/* Implements: SRS001 */
```

```c
/* Verifies: SRS001 */
```

`Implements` is production code that satisfies the requirement. `Verifies` is a test that checks it. Production code SHALL NOT use `Verifies`. A test SHALL NOT use `Implements`. A fixture, a helper, and generated HTML get neither.

In another language, the comment line SHALL still contain exactly `Implements: <UID>` or `Verifies: <UID>`, so the same search finds it.

The UID SHALL be copied character for character from the requirement. `SRS001` SHALL NOT be written as `SRS-001`, `SRS 001`, or `srs001`.

### Where it goes

Put the comment on the function that performs the behavior, immediately above the definition. When a Doxygen block is present, the link comment comes after that block and immediately before the function.

```c
/**
 * @brief  Open the contactor when DC bus voltage exceeds the trip threshold.
 * @param  bus_voltage_v  Measured DC bus voltage, in volts.
 * @return 0 on success; a negative error code otherwise.
 */
/* Implements: SRS001 */
int contactor_open_on_overvoltage(float bus_voltage_v)
```

```c
/* Verifies: SRS001 */
static void test_contactor_opens_within_100_ms(void)
```

A function that satisfies several requirements gets one comment per UID, and only those requirements. A requirement satisfied by several functions is marked on each function that decides part of the `STATEMENT`. A helper that does not itself satisfy the statement gets no comment.

A requirement whose statement is about a whole module, and not about one function, gets one comment in that file's header. SHALL NOT repeat it on every function in the file.

The definition SHALL carry the comment. The header declaration MAY repeat it. When both exist, they SHALL name the same UIDs.

### What a change updates

A commit that implements or verifies a requirement SHALL contain the matching comment in that same commit. A comment SHALL name a UID that exists. SHALL NOT leave a comment on a UID that was replaced. When a successor UID is added and the behavior changes, the same commit updates the comment to the successor.

These searches SHALL find the links:

```bash
git grep -n "Implements: SRS001"
git grep -n "Verifies: SRS001"
```

The commit message names the same UIDs, under "StrictDoc requirement IDs". `Specifies` is the new requirement, `Implements` is the code, and `Verifies` is the test. A requirement change and the code that implements it are committed together.
