# EdgePilot Module 5 — Adaptive Task Scheduler

A standalone C++17 rule-based scheduler. It selects tasks using priority, deadline urgency and waiting-time aging, then chooses FP32 or INT8 based on a supplied resource snapshot.

## Policy
- Higher priority increases the base score.
- Near/past deadlines add urgency.
- Waiting tasks gain an aging bonus to reduce starvation.
- High CPU (>=75%) or RAM (>=80%) selects INT8 for non-accuracy-critical tasks.
- Accuracy-critical tasks remain FP32.

## Build and run
```bash
cmake -S . -B build
cmake --build build -j2
./build/scheduler_demo
./build/scheduler_test
ctest --test-dir build --output-on-failure
```

## Scope
This module does not read `/proc` or execute inference. The caller supplies resource measurements and dispatches the returned task. The FP32/INT8 selection is a scheduling decision only. Thresholds are configurable in `SchedulerConfig`.
