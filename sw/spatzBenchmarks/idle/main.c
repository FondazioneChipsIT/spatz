// Copyright 2026 Fondazione Chips-IT
//
// SPDX-License-Identifier: Apache-2.0

// Idle workload for the power analysis: baseline power of the cluster with the
// clock running and nothing to compute (leakage, clock tree, registers not
// clock gated).
//
// The window marked by start_kernel() / stop_kernel() (cluster_probe_o, used to
// dump the VCD) lasts IDLE_CYCLES cycles. During the window core 0 only reads
// mcycle in a loop, the other cores are stalled in the hardware barrier and
// the vector units and FPUs are not used.

#include <benchmark.h>
#include <snrt.h>
#include <stdio.h>

#ifndef IDLE_CYCLES
#define IDLE_CYCLES 2000
#endif

int main() {
  const unsigned int cid = snrt_cluster_core_idx();
  size_t start = 0, end = 0;

  // Start the window with all the cores past the runtime initialization
  snrt_cluster_hw_barrier();

  if (cid == 0) {
    start_kernel();
    start = benchmark_get_cycle();
    while (benchmark_get_cycle() - start < IDLE_CYCLES)
      ;
    end = benchmark_get_cycle();
    stop_kernel();
  }

  // The other cores wait here for the whole window
  snrt_cluster_hw_barrier();

  if (cid == 0)
    printf("Idle window: %d cycles\n", (int)(end - start));

  return 0;
}
