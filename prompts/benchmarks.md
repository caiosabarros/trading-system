# Benchmark one optimization in the trading system

Copy the prompt below and fill in the inputs. Use a fresh branch for each independent experiment.

## Inputs

- Optimization name and slug — <human-readable name>, <lowercase_slug>
- Proposed change — <paste the suggestion from IMPROVEMENTS.md or describe the hypothesis>
- Application path — <components and hot path expected to change>
- Primary metric and success criterion — <metric, unit, direction, acceptable regression or practical threshold>
- Constraints — <correctness, memory budget, compatible API, hardware, time, and workload>
- Baseline — <main by default, or a specific commit>
- Comparison workload — <default scripts/run_local.sh, client 5 RANDOM, plus the relevant microbenchmark>
- Optional existing report — <path and run ID, for historical context only>

## Task

Act as the C++20 performance engineer for this repository. Implement and measure the proposed change end to end. Preserve negative and inconclusive findings. A faster isolated benchmark alone does not establish a faster trading system.

### 1. Protect the starting point

1. Run `git status -sb`, inspect worktrees, and record the branch and full commit ID. Check the intended remote by name and URL, including all push URLs. Verify the baseline against the remote when possible. If offline, identify the exact local snapshot used. Never silently reset, stash, overwrite, or include unrelated edits.
2. Inspect the build, launcher, relevant source, existing benchmarks, notebook settings, and report generator. Trace the actual production call sites. Check whether the proposed optimization is already active, implemented only in a sample, or missing. If active, identify a valid, behaviorally equivalent control. Do not claim an unchanged implementation as a new optimization.
3. Use `<slug>_benchmark` from the agreed baseline, for example `logging_benchmark`. Check for existing work before creating a branch. Keep main unchanged during the experiment. Work in isolated checkouts or separate build directories if needed. Never run two simulators on the same ports at once. Do not publish, merge, or delete branches unless requested.

### 2. Establish a reproducible control

1. Define what the timed region includes and excludes, the expected mechanism, and the countermetric most likely to regress. Decide which measurements and workload to compare before reading results. Record CPU model, physical and logical cores, RAM, OS or WSL, compiler, build type and flags, affinity, client IDs and strategies, random seeds, order counts, queue capacities, instrumentation, and relevant library versions.
2. Configure and build the unmodified control from the repository root. Use the same Release configuration on both sides. Example commands follow.

```bash
cmake -S . -B cmake-build-release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build cmake-build-release -j4
bash scripts/run_local.sh
```

3. Capture the exact run directory printed by the launcher. Record input and output counts, run ID, and shutdown status. Store experiment output separately from existing logs. Give each microbenchmark a fresh working directory, especially if it writes fixed filenames. Never use a stale executable or implicitly select the latest run.
4. Use the same operation sequence in both implementations. Keep input generation and correctness checks outside the timed region unless the hypothesis includes them. Check denominators, queue bounds, ID limits, and whether the consumer drained the data. For asynchronous operations, distinguish producer cost from completion time, throughput, and time waiting for space.
5. Where feasible, warm up both variants and collect at least three paired trials, alternating execution order. Avoid competing builds or workloads. Report the trial order, per-trial values, and spread. If limited to a single application run per side, state that prominently and avoid claims of statistical significance.

### 3. Implement one change and validate behavior

1. Modify the shared application path when applicable. Retain a reproducible baseline for the microbenchmark. Avoid unrelated refactors or tuning changes. Document any unavoidable changes to workload, memory, synchronization, or instrumentation. Rebuild every affected target and verify the binaries being launched.
2. Test boundaries specific to the change. For logging, cover empty values, exact block boundaries, long strings, temporary inputs, escaped percent signs, mixed typed fields, wraparound, and shutdown. For matching, check acknowledgement order, fills, rejects, cancellations, market updates, and final book state. Use assertions or explicit byte comparisons. Verify that no workload was silently dropped or truncated.
3. Repeat the same simulation with the candidate. Check process exit status, expected logs, clean logger shutdown, RDTSC and TTT records, output counts, sequence gaps, errors, and message content. Compare ordered business data independently of timestamps, source line numbers, thread IDs, and scheduling. Investigate mismatches before drawing conclusions.

### 4. Analyze and render the evidence

1. Use raw measurements for the comparison table. Include sample counts, mean or median, P95 and P99 where available, and the percentage change `100 * (candidate - baseline) / baseline`. Label units and direction. Report missing or zero baselines explicitly. Never calculate percentiles from aggregate averages. Distinguish measured memory from estimated capacity using actual element sizes and queue counts.
2. Treat RDTSC deltas as TSC ticks. Verify the notebook's TSC GHz for the test host before converting to nanoseconds. Clearly identify approximate conversions. TTT entries are timestamps. Follow the notebook's hop definitions and explain that adjacent differences without message correlation IDs are estimates. Do not call them exact per-order round trips.
3. Generate the standalone report with the repository's notebook renderer, passing the exact candidate path. For example, set `run_dir` to the directory printed by the launcher and run

```bash
uv run --no-project --with pandas --with plotly python scripts/notebook_report.py "$run_dir" --client 5
```

4. Place the resulting HTML in `reports/` with the slug, run ID and client in the filename. Keep previously committed reports intact. Preserve the function and hop graphs, units, sample counts, percentile filtering, and rolling means. Explain how filtered plots differ from the raw statistics. Check the report offline, confirm the expected traces render, and investigate empty charts or missing tags. Include a direct relative link from the write-up.

### 5. Deliver and clean up

1. Write `benchmark/<slug>.md` with a short conclusion, hypothesis, baseline and candidate identifiers, implementation summary, exact reproduction commands, environment, workload, trial results, raw application comparisons, correctness checks, trade-offs, limitations, and a recommendation tied to the success criterion. Identify what additional test would resolve remaining uncertainty. Use `benchmark/` for write-ups and `benchmarks/` for C++ targets.
2. Include the full implementation patch in the write-up. Capture it after the implementation commit and before adding evidence. Use `git diff --no-color --no-ext-diff --find-renames -U3 <baseline> <implementation> -- <changed paths>` with all changed source, build, configuration, test, and helper files, including new files. Preserve Git file headers, hunk ranges, context, and the leading plus and minus signs verbatim. Put each file in a separate fenced `diff` block with a path heading and a short explanation of its purpose. Use collapsible sections for long patches. Exclude only generated evidence, raw logs, and the write-up itself to avoid recursion. Extract the displayed blocks and compare them byte for byte with the original diff. Include the exact command and commit IDs so another developer can reproduce it.
3. The only new evidence artifacts should be that Markdown file and one self-contained candidate HTML report. Keep necessary source, build and test changes. Remove only temporary logs, generated test artifacts, and environments created for this experiment after recording and verifying results. Preserve unrelated files, existing reports and prior runs. Check `git diff --check`, staged paths, and final status.
4. Commit the implementation and evidence on the experiment branch. Report the branch, commits, artifact paths, key results, validation performed, and any remaining limitations. State exactly what was published. If blocked, identify the failing step and preserve verified work. Never fabricate a successful run or measurements.
