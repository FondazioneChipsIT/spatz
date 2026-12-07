// Copyright 2021 ETH Zurich and University of Bologna.
// Solderpad Hardware License, Version 0.51, see LICENSE for details.
// SPDX-License-Identifier: SHL-0.51
//
// Author: Matheus Cavalcante <matheusd@iis.ee.ethz.ch>
//         Basile Bougenot <bbougenot@student.ethz.ch>

#include "vector_macros.h"
#define REPEAT7(stmt) do { for (int _i = 0; _i < 7; _i++) { stmt; } } while (0)

void TEST_CASE1() {
  VSET(16, e8, m8);
  VLOAD_8(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.v.v v16, v8");
  VCMP_U8(1, v16, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);

  VSET(16, e16, m8);
  VLOAD_16(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.v.v v16, v8");
  VCMP_U16(2, v16, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);

  VSET(16, e32, m8);
  VLOAD_32(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.v.v v16, v8");
  VCMP_U32(3, v16, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);

#if ELEN == 64
  VSET(16, e64, m8);
  VLOAD_64(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.v.v v16, v8");
  VCMP_U64(4, v16, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
#endif
}

void TEST_CASE2() {
  const uint32_t scalar = 0xdeadbeef;

  VSET(16, e8, m8);
  VLOAD_8(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.v.x v16, %[A]" ::[A] "r"(scalar));
  VCMP_U8(5, v16, 0xef, 0xef, 0xef, 0xef, 0xef, 0xef, 0xef, 0xef, 0xef, 0xef,
          0xef, 0xef, 0xef, 0xef, 0xef, 0xef);

  VSET(16, e16, m8);
  VLOAD_16(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.v.x v16, %[A]" ::[A] "r"(scalar));
  VCMP_U16(6, v16, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef,
           0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef,
           0xbeef);

  VSET(16, e32, m8);
  VLOAD_32(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.v.x v16, %[A]" ::[A] "r"(scalar));
  VCMP_U32(7, v16, 0xdeadbeef, 0xdeadbeef, 0xdeadbeef, 0xdeadbeef, 0xdeadbeef,
           0xdeadbeef, 0xdeadbeef, 0xdeadbeef, 0xdeadbeef, 0xdeadbeef,
           0xdeadbeef, 0xdeadbeef, 0xdeadbeef, 0xdeadbeef);

#if ELEN == 64
  VSET(16, e64, m8);
  VLOAD_64(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.v.x v16, %[A]" ::[A] "r"(scalar));
  VCMP_U64(8, v16, 0xffffffffdeadbeef, 0xffffffffdeadbeef, 0xffffffffdeadbeef,
           0xffffffffdeadbeef, 0xffffffffdeadbeef, 0xffffffffdeadbeef,
           0xffffffffdeadbeef, 0xffffffffdeadbeef, 0xffffffffdeadbeef,
           0xffffffffdeadbeef, 0xffffffffdeadbeef, 0xffffffffdeadbeef,
           0xffffffffdeadbeef, 0xffffffffdeadbeef, 0xffffffffdeadbeef,
           0xffffffffdeadbeef);
#endif
}

void TEST_CASE3() {
  VSET(16, e8, m8);
  VLOAD_8(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.v.i v16, -9");
  VCMP_U8(9, v16, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9,
          -9);

  VSET(16, e16, m8);
  VLOAD_16(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.v.i v16, -10");
  VCMP_U16(10, v16, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10, -10,
           -10, -10, -10, -10);

  VSET(16, e32, m8);
  VLOAD_32(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.v.i v16, -11");
  VCMP_U32(11, v16, -11, -11, -11, -11, -11, -11, -11, -11, -11, -11, -11, -11,
           -11, -11, -11, -11);

#if ELEN == 64
  VSET(16, e64, m8);
  VLOAD_64(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.v.i v16, -12");
  VCMP_U64(12, v16, -12, -12, -12, -12, -12, -12, -12, -12, -12, -12, -12, -12,
           -12, -12, -12, -12);
#endif
}

void TEST_CASE4 () {
  // Integer scalar move instructions
  uint32_t scalar = 0xdeadbeef;

  VSET(16, e8, m8);
  VLOAD_8(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.s.x v8, %[a]" :: [a] "r"(scalar));
  VCMP_U8(13, v8, 0x000000ef, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);

  VSET(16, e16, m8);
  VLOAD_16(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.s.x v8, %[a]" :: [a] "r"(scalar));
  VCMP_U16(14, v8, 0x0000beef, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);

  VSET(16, e32, m8);
  VLOAD_32(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.s.x v8, %[a]" :: [a] "r"(scalar));
  VCMP_U32(15, v8, 0xdeadbeef, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);

#if ELEN == 64
  VSET(16, e64, m8);
  VLOAD_64(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.s.x v8, %[a]" :: [a] "r"(scalar));
  VCMP_U64(16, v8, 0xffffffffdeadbeef, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
#endif
}

void TEST_CASE5() {
  int32_t res; // Using int32_t to match XCMP's %d format

  // SEW=8, Positive Value
  VSET(16, e8, m8);
  VLOAD_8(v8, 42, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.x.s %0, v8" : "=r"(res));
  XCMP(17, res, 42); // XCMP checks scalar results

  // SEW=8, Negative Value (Validates sign-extension to XLEN)
  VLOAD_8(v8, -15, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.x.s %0, v8" : "=r"(res));
  XCMP(18, res, -15);

  // SEW=16, Positive Value
  VSET(16, e16, m8);
  VLOAD_16(v8, 1024, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.x.s %0, v8" : "=r"(res));
  XCMP(19, res, 1024);

  // SEW=16, Negative Value
  VLOAD_16(v8, -2048, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.x.s %0, v8" : "=r"(res));
  XCMP(20, res, -2048);

  // SEW=32, Positive Value
  VSET(16, e32, m8);
  VLOAD_32(v8, 100000, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.x.s %0, v8" : "=r"(res));
  XCMP(21, res, 100000);

  // SEW=32, Negative Value
  VLOAD_32(v8, -100000, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.x.s %0, v8" : "=r"(res));
  XCMP(22, res, -100000);

#if ELEN == 64
  // SEW=64
  VSET(16, e64, m8);
  VLOAD_64(v8, 8000000000LL, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vmv.x.s %0, v8" : "=r"(res));
  XCMP(23, res, (int32_t)8000000000LL); // Cast to int32_t to match XLEN & XCMP
#endif
}

volatile uint32_t trap_count;
volatile uint32_t trap_cause;

// Counts the trap, records mcause, skips the faulting instruction and returns.
// Uses only t0/t1: every asm statement that can trap declares them clobbered.
asm(".text\n"
    ".align 4\n"
    "test_trap_handler:\n"
    "  csrr t0, mcause\n"
    "  la   t1, trap_cause\n"
    "  sw   t0, 0(t1)\n"
    "  la   t1, trap_count\n"
    "  lw   t0, 0(t1)\n"
    "  addi t0, t0, 1\n"
    "  sw   t0, 0(t1)\n"
    "  csrr t0, mepc\n"
    "  addi t0, t0, 4\n"
    "  csrw mepc, t0\n"
    "  mret\n");
extern void test_trap_handler(void);

// Rejected vector memory instructions must not count as outstanding. Before
// the fix, one rejection stalled FP stores forever and 7 rejections saturated
// the 3-bit counter and stalled every instruction.
void TEST_CASE6(void) {
  volatile uint8_t buf[64] __attribute__((aligned(64)));
  for (int i = 0; i < 64; i++) buf[i] = 0xff;
  volatile float fdst = 0.0f;
  float fsrc = 1.5f;

  uint32_t old_mtvec;
  asm volatile("csrr %0, mtvec" : "=r"(old_mtvec));
  asm volatile("csrw mtvec, %0" ::"r"(test_trap_handler));

  VSET(4, e8, m1);
  asm volatile("vmv.v.i v0, -1");
  register uintptr_t base asm("a0") = (uintptr_t)buf;
  trap_count = 0;
  // vle8.v v0, (a0), v0.t: reserved (masked load into v0), must be rejected
  REPEAT7(asm volatile(".word 0x00050007" ::"r"(base) : "t0", "t1", "memory"));
  asm volatile("csrw mtvec, %0" ::"r"(old_mtvec));
  XCMP(24, trap_count, 7);

  // After 7 rejections, a vector load must still issue...
  VLOAD_8(v1, 1, 2, 3, 4);
  VCMP_U8(25, v1, 1, 2, 3, 4);
  // ...and an FP store must not stall
  asm volatile("fsw %1, 0(%0)" ::"r"(&fdst), "f"(fsrc) : "memory");
  XCMP(28, *(volatile uint32_t *)&fdst, 0x3fc00000);
}

void TEST_CASE7(void) {
  volatile uint8_t buf[64] __attribute__((aligned(64)));   // local: lives in L1 (stack)
  for (int i = 0; i < 64; i++) buf[i] = 0xff;
  VSET(4, e8, m1);
  asm volatile("vmv.v.i v0, -1");
  REPEAT7(asm volatile("vle8.v v2, (%0), v0.t" :: "r"(buf) : "memory"));
  VCMP_U8(29, v2, 0xff, 0xff, 0xff, 0xff);
  VLOAD_8(v1, 1, 2, 3, 4);
  VCMP_U8(30, v1, 1, 2, 3, 4);
}

// vmv.s.x when vstart >= vl (RVV 1.0): no operation is performed and vd is not
// updated. Element 0 is a prestart element as soon as vstart >= 1, and with
// vl = 0 there is nothing to write either.
void TEST_CASE8(void) {
  uint32_t scalar = 0xdeadbeef;

  // vstart = 1, vl = 4: v8 unchanged
  VSET(4, e8, m1);
  VLOAD_8(v8, 1, 2, 3, 4);
  asm volatile("csrw vstart, 1");
  asm volatile("vmv.s.x v8, %[a]" ::[a] "r"(scalar));
  // vstart is reset to 0 by the (no-op) vector instruction itself
  {
    uint32_t vstart_after;
    asm volatile("csrr %0, vstart" : "=r"(vstart_after));
    asm volatile("csrw vstart, 0");
    XCMP(28, vstart_after, 0);
  }
  VCMP_U8(29, v8, 1, 2, 3, 4);

  // vl = 0: v8 unchanged
  VSET(4, e8, m1);
  VLOAD_8(v8, 1, 2, 3, 4);
  VSET(0, e8, m1);
  asm volatile("vmv.s.x v8, %[a]" ::[a] "r"(scalar));
  VSET(4, e8, m1);
  VCMP_U8(30, v8, 1, 2, 3, 4);

  // Control: vstart = 0, vl = 4 -> element 0 written
  VSET(4, e8, m1);
  VLOAD_8(v8, 1, 2, 3, 4);
  asm volatile("vmv.s.x v8, %[a]" ::[a] "r"(scalar));
  VSET(1, e8, m1);
  VCMP_U8(31, v8, 0xef);
}

// vmv.x.s followed directly by an ordinary vector op: the result must still
// be sign-extended (bug: 0x00000080 instead of 0xffffff80)
void TEST_CASE9(void) {
  int32_t res;
  VSET(16, e8, m1);
  VLOAD_8(v8, 0x80, 0x7f, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v17, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile(
      "vmv.x.s %0, v8\n\t"
      "vadd.vv v16, v17, v17"
      : "=&r"(res) :: "v16");
  XCMP(32, res, -128);
}

// vmv.x.s at e8 followed directly by vmv.x.s at e16: each result must be
// extended with its own SEW (bug: the e8 result extended as e16 = 0x7f80)
void TEST_CASE10(void) {
  int32_t res8, res16;
  unsigned long avl = 16, vl_tmp;
  VSET(16, e8, m1);
  VLOAD_8(v8, 0x80, 0x7f, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile(
      "vmv.x.s %0, v8\n\t"
      "vsetvli %2, %3, e16, m1, ta, ma\n\t"
      "vmv.x.s %1, v8"
      : "=&r"(res8), "=&r"(res16), "=&r"(vl_tmp) : "r"(avl));
  XCMP(33, res8, -128);
  XCMP(34, res16, 0x7f80);
}

int main(void) {
  INIT_CHECK();
  enable_vec();

  TEST_CASE1();
  TEST_CASE2();
  TEST_CASE3();
  TEST_CASE4();
  TEST_CASE5();
  TEST_CASE6();
  TEST_CASE7();
  TEST_CASE8();
  TEST_CASE9();
  TEST_CASE10();

  EXIT_CHECK();
}
