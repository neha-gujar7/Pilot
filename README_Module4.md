# EdgePilot Module 4 — Resource Monitoring

## What this module does
A small C++17 Linux component reads:
- CPU counters from `/proc/stat` and calculates CPU utilization over a sampling interval.
- Total and available RAM from `/proc/meminfo`, then calculates used RAM percentage.

## Build and run
From the EdgePilot project root:

```bash
cmake -S . -B /content/edgepilot-build
cmake --build /content/edgepilot-build --target resource_monitor_demo -j2
/content/edgepilot-build/resource_monitor_demo
```

## Expected output
Exact values vary by machine and time. The output should contain numeric CPU and RAM values followed by:

`Resource monitoring test: PASSED`

## Notes
- Linux only: `/proc` is a Linux interface.
- Colab reports the resources visible to its VM/container, not Qualcomm hardware measurements.
- CPU usage is sampled over 500 ms in the demo. RAM values are a snapshot.
- This module observes resources; it does not yet schedule or control workloads.
