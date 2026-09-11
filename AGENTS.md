# AGENTS.md

Monash **FIT1008** coursework. One directory per assignment (`P0/`, `P1/`, `P2/`, …), each self-contained. There is no build system, no test framework, no package manager, and no CI — everything is driven by the commands below and by `.vscode/tasks.json`.

## Deliverables per assignment

| File | Role |
| --- | --- |
| `<name>.cpp` | Single standalone C++17 file, compiled on its own (no linking across files) |
| `report.md` | **Source of truth** for the report |
| `report.pdf` | Generated artifact — regenerate, never hand-edit |
| `screenshots/` | Used by `P1`, `P3`, `P4`, `C2`, `D2` and `HD1` (compile/run evidence embedded in the report) |

## Code: write at student level

This is an intro unit. Marking expects code a first-semester student could have written, so **do not "improve" it into idiomatic modern C++**:

- Plain `for`/`while` loops, C-style arrays, hand-rolled comparisons. **No `<algorithm>`, no `std::vector`, no templates, no lambdas, no `auto`** unless an assignment brief asks for them.
- Use explicit `std::` prefixes by default. `P1/code.cpp` uses `using namespace std;` and is **legacy — do not copy it** for other assignments.
- **P2, P3 and P4 exception:** these assignments may include only `<iostream>` and `<string>`, and must use `using namespace std;` instead of explicit `std::` prefixes. This exception applies only to P2, P3 and P4.
- **P8 exception:** the supplied scaffold declares `using namespace std;` in both `structures.h` and `main.cpp`, and `structures.h` must not be modified, so `P8` follows the scaffold and uses unqualified `cout` / `string`.
- **D2 exception:** the brief requires the submission to be based on its scaffold, and that scaffold declares `using namespace std;` and includes `<vector>`. So `D2` uses unqualified `cout` / `string`, and keeps the scaffold's `vector<User *>` in `main()`. The `main()` menu is the TA's test harness and must keep working — restructuring it (for example into a `switch`) is fine, dropping a command is not.
- **HD1 exception:** the brief requires the submission to be based on its scaffold, and that scaffold declares `using namespace std;` and includes only `<iostream>`. So `HD1` uses unqualified `cout`. It additionally includes `<stack>` and `<vector>`, and deliberately standardises on them rather than hand-rolling: `P5` already assesses hand-rolling a stack, so what HD1 is marked on is the monotonic pop discipline, not re-implementing containers. The monotonic stack is a `stack<int>` — name the variable something other than `stack`, since under `using namespace std;` that collides with `std::stack`. Input and output data are `vector<int>`, so `solve` takes `const vector<int> &` and returns `vector<int>` instead of the scaffold's `int[]` / `int*`, and there is no `new`/`delete` anywhere. The scaffold's `ontrack_test` body is merged directly into `main()` for submission, so the program reads `n`, the gates and the keycards from stdin with no argument dispatch.
- Assignments impose artificial constraints (e.g. `P2` caps named variables and routes every array access through `read_post`/`write_post` to count operations). Preserve those structures even when they look redundant.

Formatting is enforced by `.clang-format` (LLVM base, 2-space indent, 100 columns) and `.editorconfig`.

## Build and run

Run from **inside the assignment directory**. Tasks pin Apple clang at `/usr/bin/clang++` — not the Homebrew LLVM that `which clang++` resolves to.

```bash
cd P2
mkdir -p bin && /usr/bin/clang++ -std=c++17 -g -O0 -Wall -Wextra sorting_on_hardware.cpp -o bin/sorting_on_hardware && ./bin/sorting_on_hardware
```

Sanitizer build (same layout, `-asan` suffix):

```bash
mkdir -p bin && /usr/bin/clang++ -std=c++17 -g -O1 -Wall -Wextra -fsanitize=address,undefined -fno-omit-frame-pointer sorting_on_hardware.cpp -o bin/sorting_on_hardware-asan && ASAN_OPTIONS=detect_leaks=0 ./bin/sorting_on_hardware-asan
```

Verification = compile clean under `-Wall -Wextra`, then actually run the binary. `P2` embeds its own test harness in `main()`; there is no separate test runner.

`P4` reads one input size from stdin per run and deliberately has **no timer of its own** (`<ctime>` is not allowed). Timings come from the shell, and the report quotes the `total` column verbatim:

```bash
cd P4
for n in 1000 2000 4000 8000 16000; do time ./bin/complex_complexities <<< $n; done
```

Its chart is regenerated from the workspace root with `uv run --with matplotlib python P4/plot_chart.py`, which rewrites `P4/chart.svg` from the measurements hard-coded at the top of that script.

## Reports: Markdown → PDF via pandoc + typst

**Must be run from the workspace root.** `.pandoc/pdf.yaml` sets `include-in-header: .pandoc/style.typ`, which pandoc resolves against the working directory, not against the defaults file.

```bash
pandoc 'P2/report.md' --defaults=.pandoc/pdf.yaml -o 'P2/report.pdf'
```

- Engine is `typst` (not LaTeX). Requires `brew install pandoc typst`.
- Styling lives in `.pandoc/style.typ`. Code blocks are forced `breakable: true` because typst silently **clips** an unbreakable block taller than a page — do not remove that.
- `toc: false` and `columns: 200` in `.pandoc/pdf.yaml` are deliberate (the latter stops pandoc emitting fixed percentage table widths).

## Report content rules

- **Never fabricate or hand-tune program output.** The `## Evidence of Testing` block in `P2/report.md` is verbatim stdout. If the code changes, rebuild, re-run, and paste the real output.
- `P2/report.md` ends with a `## Word Count` line. Recount and update it whenever the prose changes.
- Reports are word-limited; prefer tightening existing prose over adding sections.

## Git

`.gitignore` covers `bin/`, `*.dSYM/`, and `*.pdf`. Build outputs and generated PDFs are **artifacts — do not commit them, and never `git add -f` a PDF or a binary**. `P0/FIT1008 P0.pdf` is the sole tracked PDF (committed before the rule existed); leave it alone.

Commits use conventional commits scoped by assignment, e.g. `feat(P2): implement sorting algorithms with performance analysis`.
