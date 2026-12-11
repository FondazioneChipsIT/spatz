// Copyright 2021 ETH Zurich and University of Bologna.
// Solderpad Hardware License, Version 0.51, see LICENSE for details.
// SPDX-License-Identifier: SHL-0.51
//
// Author: Matheus Cavalcante <matheusd@iis.ee.ethz.ch>
//         Basile Bougenot <bbougenot@student.ethz.ch>

#include "vector_macros.h"

void TEST_CASE1(void) {
  VSET(16, e8, m8);
  VLOAD_8(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v16, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vadd.vv v24, v8, v16");
  VCMP_U8(1, v24, 2, 4, 6, 8, 10, 12, 14, 16, 2, 4, 6, 8, 10, 12, 14, 16);

  VSET(16, e16, m8);
  VLOAD_16(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_16(v16, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vadd.vv v24, v8, v16");
  VCMP_U16(2, v24, 2, 4, 6, 8, 10, 12, 14, 16, 2, 4, 6, 8, 10, 12, 14, 16);

  VSET(16, e32, m8);
  VLOAD_32(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_32(v16, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vadd.vv v24, v8, v16");
  VCMP_U32(3, v24, 2, 4, 6, 8, 10, 12, 14, 16, 2, 4, 6, 8, 10, 12, 14, 16);

#if ELEN == 64
  VSET(16, e64, m8);
  VLOAD_64(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_64(v16, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vadd.vv v24, v8, v16");
  VCMP_U64(4, v24, 2, 4, 6, 8, 10, 12, 14, 16, 2, 4, 6, 8, 10, 12, 14, 16);
#endif
}

void TEST_CASE2(void) {
  VSET(16, e8, m8); // #define VSET(VLEN, VTYPE, LMUL)
  VLOAD_8(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v16, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v24);
  asm volatile("vadd.vv v24, v8, v16, v0.t");
  VCMP_U8(5, v24, 0, 4, 0, 8, 0, 12, 0, 16, 0, 4, 0, 8, 0, 12, 0, 16);

  VSET(16, e16, m8);
  VLOAD_16(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_16(v16, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v24);
  asm volatile("vadd.vv v24, v8, v16, v0.t");
  VCMP_U16(6, v24, 0, 4, 0, 8, 0, 12, 0, 16, 0, 4, 0, 8, 0, 12, 0, 16);

  VSET(16, e32, m8);
  VLOAD_32(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_32(v16, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v24);
  asm volatile("vadd.vv v24, v8, v16, v0.t");
  VCMP_U32(7, v24, 0, 4, 0, 8, 0, 12, 0, 16, 0, 4, 0, 8, 0, 12, 0, 16);

#if ELEN == 64
  VSET(16, e64, m8);
  VLOAD_64(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_64(v16, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v24);
  asm volatile("vadd.vv v24, v8, v16, v0.t");
  VCMP_U64(8, v24, 0, 4, 0, 8, 0, 12, 0, 16, 0, 4, 0, 8, 0, 12, 0, 16);
#endif
}

void TEST_CASE3(void) {
  VSET(16, e8, m8);
  VLOAD_8(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vadd.vi v24, v8, 5");
  VCMP_U8(9, v24, 6, 7, 8, 9, 10, 11, 12, 13, 6, 7, 8, 9, 10, 11, 12, 13);

  VSET(16, e16, m8);
  VLOAD_16(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vadd.vi v24, v8, 5");
  VCMP_U16(10, v24, 6, 7, 8, 9, 10, 11, 12, 13, 6, 7, 8, 9, 10, 11, 12, 13);

  VSET(16, e32, m8);
  VLOAD_32(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vadd.vi v24, v8, 5");
  VCMP_U32(11, v24, 6, 7, 8, 9, 10, 11, 12, 13, 6, 7, 8, 9, 10, 11, 12, 13);

#if ELEN == 64
  VSET(16, e64, m8);
  VLOAD_64(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vadd.vi v24, v8, 5");
  VCMP_U64(12, v24, 6, 7, 8, 9, 10, 11, 12, 13, 6, 7, 8, 9, 10, 11, 12, 13);
#endif
}

void TEST_CASE4(void) {
  VSET(16, e8, m8);
  VLOAD_8(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v24);
  asm volatile("vadd.vi v24, v8, 5, v0.t");
  VCMP_U8(13, v24, 0, 7, 0, 9, 0, 11, 0, 13, 0, 7, 0, 9, 0, 11, 0, 13);

  VSET(16, e16, m8);
  VLOAD_16(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v24);
  asm volatile("vadd.vi v24, v8, 5, v0.t");
  VCMP_U16(14, v24, 0, 7, 0, 9, 0, 11, 0, 13, 0, 7, 0, 9, 0, 11, 0, 13);

  VSET(16, e32, m8);
  VLOAD_32(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v24);
  asm volatile("vadd.vi v24, v8, 5, v0.t");
  VCMP_U32(15, v24, 0, 7, 0, 9, 0, 11, 0, 13, 0, 7, 0, 9, 0, 11, 0, 13);

#if ELEN == 64
  VSET(16, e64, m8);
  VLOAD_64(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v24);
  asm volatile("vadd.vi v24, v8, 5, v0.t");
  VCMP_U64(16, v24, 0, 7, 0, 9, 0, 11, 0, 13, 0, 7, 0, 9, 0, 11, 0, 13);
#endif
}

void TEST_CASE5(void) {
  const uint32_t scalar = 5;

  VSET(16, e8, m8);
  VLOAD_8(v8, 1, -2, 3, -4, 5, -6, 7, -8, 9, -10, 11, -12, 13, -14, 15, -16);
  asm volatile("vadd.vx v24, v8, %[A]" ::[A] "r"(scalar));
  VCMP_U8(17, v24, 6, 3, 8, 1, 10, -1, 12, -3, 14, -5, 16, -7, 18, -9, 20, -11);

  VSET(16, e16, m8);
  VLOAD_16(v8, 1, -2, 3, -4, 5, -6, 7, -8, 9, -10, 11, -12, 13, -14, 15, -16);
  asm volatile("vadd.vx v24, v8, %[A]" ::[A] "r"(scalar));
  VCMP_U16(18, v24, 6, 3, 8, 1, 10, -1, 12, -3, 14, -5, 16, -7, 18, -9, 20, -11);

  VSET(16, e32, m8);
  VLOAD_32(v8, 1, -2, 3, -4, 5, -6, 7, -8, 9, -10, 11, -12, 13, -14, 15, -16);
  asm volatile("vadd.vx v24, v8, %[A]" ::[A] "r"(scalar));
  VCMP_U32(19, v24, 6, 3, 8, 1, 10, -1, 12, -3, 14, -5, 16, -7, 18, -9, 20, -11);

#if ELEN == 64
  VSET(16, e64, m8);
  VLOAD_64(v8, 1, -2, 3, -4, 5, -6, 7, -8, 9, -10, 11, -12, 13, -14, 15, -16);
  asm volatile("vadd.vx v24, v8, %[A]" ::[A] "r"(scalar));
  VCMP_U64(20, v24, 6, 3, 8, 1, 10, -1, 12, -3, 14, -5, 16, -7, 18, -9, 20, -11);
#endif
}

void TEST_CASE6(void) {
  const uint32_t scalar = 5;

  VSET(16, e8, m8);
  VLOAD_8(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v24);
  asm volatile("vadd.vx v24, v8, %[A], v0.t" ::[A] "r"(scalar));
  VCMP_U8(21, v24, 0, 7, 0, 9, 0, 11, 0, 13, 0, 7, 0, 9, 0, 11, 0, 13);

  VSET(16, e16, m8);
  VLOAD_16(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v24);
  asm volatile("vadd.vx v24, v8, %[A], v0.t" ::[A] "r"(scalar));
  VCMP_U16(22, v24, 0, 7, 0, 9, 0, 11, 0, 13, 0, 7, 0, 9, 0, 11, 0, 13);

  VSET(16, e32, m8);
  VLOAD_32(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v24);
  asm volatile("vadd.vx v24, v8, %[A], v0.t" ::[A] "r"(scalar));
  VCMP_U32(23, v24, 0, 7, 0, 9, 0, 11, 0, 13, 0, 7, 0, 9, 0, 11, 0, 13);

#if ELEN == 64
  VSET(16, e64, m8);
  VLOAD_64(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v24);
  asm volatile("vadd.vx v24, v8, %[A], v0.t" ::[A] "r"(scalar));
  VCMP_U64(24, v24, 0, 7, 0, 9, 0, 11, 0, 13, 0, 7, 0, 9, 0, 11, 0, 13);
#endif
}

void TEST_CASE7(void) {
  const uint32_t scalar = 5;

  VSET(16, e8, m8);
  VLOAD_8(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAB);
  VCLEAR(v24);
  asm volatile("vadd.vx v24, v8, %[A], v0.t" ::[A] "r"(scalar));
  VCMP_U8(21, v24, 0, 7, 0, 9, 0, 11, 0, 13, 6, 7, 0, 9, 0, 11, 0, 13);

  VSET(16, e16, m8);
  VLOAD_16(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAB);
  VCLEAR(v24);
  asm volatile("vadd.vx v24, v8, %[A], v0.t" ::[A] "r"(scalar));
  VCMP_U16(22, v24, 0, 7, 0, 9, 0, 11, 0, 13, 6, 7, 0, 9, 0, 11, 0, 13);

  VSET(16, e32, m8);
  VLOAD_32(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAB);
  VCLEAR(v24);
  asm volatile("vadd.vx v24, v8, %[A], v0.t" ::[A] "r"(scalar));
  VCMP_U32(23, v24, 0, 7, 0, 9, 0, 11, 0, 13, 6, 7, 0, 9, 0, 11, 0, 13);

#if ELEN == 64
  VSET(16, e64, m8);
  VLOAD_64(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAB);
  VCLEAR(v24);
  asm volatile("vadd.vx v24, v8, %[A], v0.t" ::[A] "r"(scalar));
  VCMP_U64(24, v24, 0, 7, 0, 9, 0, 11, 0, 13, 6, 7, 0, 9, 0, 11, 0, 13);
#endif
}

// The test to verify the sequential execution of masked instructions with long operands
void TEST_CASE8() {
  VSET(64, e8, m4);
  VLOAD_8(v8,  0,1,2,3,4,5,6,7, 0,1,2,3,4,5,6,7, 0,1,2,3,4,5,6,7, 0,1,2,3,4,5,6,7,
              0,1,2,3,4,5,6,7, 0,1,2,3,4,5,6,7, 0,1,2,3,4,5,6,7, 0,1,2,3,4,5,6,7);
  VLOAD_8(v16, 1,2,3,4,5,6,7,8, 1,2,3,4,5,6,7,8, 1,2,3,4,5,6,7,8, 1,2,3,4,5,6,7,8,
              1,2,3,4,5,6,7,8, 1,2,3,4,5,6,7,8, 1,2,3,4,5,6,7,8, 1,2,3,4,5,6,7,8);
  VLOAD_8(v4,  2,3,4,5,6,7,8,9, 2,3,4,5,6,7,8,9, 2,3,4,5,6,7,8,9, 2,3,4,5,6,7,8,9,
              2,3,4,5,6,7,8,9, 2,3,4,5,6,7,8,9, 2,3,4,5,6,7,8,9, 2,3,4,5,6,7,8,9);
  VLOAD_8(v0, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA);
  VCLEAR(v24);
  VCLEAR(v20);
  asm volatile("vadd.vv v24, v8, v16, v0.t");
  asm volatile("vadd.vv v20, v8, v4,  v0.t");
  VSET(16, e32, m2);
  VCMP_U32(25, v24,
    0x07000300U, 0x0F000B00U, 0x07000300U, 0x0F000B00U,
    0x07000300U, 0x0F000B00U, 0x07000300U, 0x0F000B00U,
    0x07000300U, 0x0F000B00U, 0x07000300U, 0x0F000B00U,
    0x07000300U, 0x0F000B00U, 0x07000300U, 0x0F000B00U);
  VCMP_U32(26, v20,
    0x08000400U, 0x10000C00U, 0x08000400U, 0x10000C00U,
    0x08000400U, 0x10000C00U, 0x08000400U, 0x10000C00U,
    0x08000400U, 0x10000C00U, 0x08000400U, 0x10000C00U,
    0x08000400U, 0x10000C00U, 0x08000400U, 0x10000C00U);
}

void TEST_CASE_MF8() {
#if ELEN == 64
  VSET(4, e8, mf8); // VLMAX = VLEN/64 >= 4 (VLEN >= 256)
#else
  VSET(4, e8, mf4); // ELEN=32: mf8 illegal for e8, mf4 is the smallest legal LMUL
#endif
  VLOAD_8(v1, 1, 2, 3, 4);
  VLOAD_8(v2, 10, 10, 10, 10);
  asm volatile("vadd.vv v3, v1, v2");
  VCMP_U8(27, v3, 11, 12, 13, 14);
}

#define ALT4(a, b) a, b, a, b
#define ALT16(a, b) ALT4(a, b), ALT4(a, b), ALT4(a, b), ALT4(a, b)
// Masked vadd at e8/m8 with vl = VLMAX (= VLEN elements): every v0 bit of the
// full register must come from v0.
// Regression for the READ_V0_t address bug: the VFU read the second v0 word
// from v1 word 0, so on VLEN=512 elements 256..511 were masked with v1's bits.
//
// v0 = 0x55.. (even elements active), v1 = 0xaa.. (odd elements active, the
// opposite pattern), vd pre-filled with 0x77, mask-undisturbed:
//   even element -> 1 + 2 = 3, odd element -> 0x77 (unchanged)
// A buggy DUT gives the swapped pattern from the second v0 word on.
// The VLEN-byte result is dumped to memory and checked in two halves:
// TC 28 = lower half of the elements, TC 29 = upper half.
void TEST_CASE9(void) {
  unsigned int vlenb;
  asm volatile("csrr %0, vlenb" : "=r"(vlenb));
  const unsigned int n = vlenb * 8; // VLMAX at e8/m8
  const unsigned int half = n / 2;
  uint8_t *res = (uint8_t *)snrt_l1alloc(n);
  uint8_t *gold = (uint8_t *)snrt_l1alloc(n);
  for (unsigned int i = 0; i < n; i++)
    gold[i] = (i % 2 == 0) ? 3 : 0x77;

  VSET(vlenb, e8, m1);
  asm volatile("vmv.v.x v0, %0" ::"r"((uint64_t)0x55));
  asm volatile("vmv.v.x v1, %0" ::"r"((uint64_t)0xaa));

  {
    unsigned int vl;
    asm volatile("vsetvli %0, %1, e8, m8, ta, mu"
                 : "=r"(vl)
                 : "r"(n));
  }
  asm volatile("vmv.v.i v8, 1");
  asm volatile("vmv.v.i v16, 2");
  asm volatile("vmv.v.x v24, %0" ::"r"((uint64_t)0x77));
  asm volatile("vadd.vv v24, v8, v16, v0.t");
  asm volatile("vse8.v v24, (%0)" ::"r"(res) : "memory");

  VMCMP(uint8_t, %hhu, 28, res, gold, half);
  VMCMP(uint8_t, %hhu, 29, (res + half), (gold + half), half);
}

// WAR across register groups. vadd.vv at m8 reads v8..v15 and v16..v23 one VRF
// word at a time, so it reaches the last register of each group only at the
// end. A write to that register right behind it must wait for the read, not
// chain from the vadd's first result. vl = VLMAX, so the vadd really reads every
// register of both groups.

// v8 = a, v16 = b (VLMAX elements at e8, m8), plus new data for the
// overwriting load. Returns VLMAX at e8, m8.
static unsigned int war_setup(uint8_t **a, uint8_t **b, uint8_t **nw) {
  unsigned int n;
  asm volatile("vsetvli %0, %1, e8, m8, ta, ma" : "=r"(n) : "r"(-1));
  *a = (uint8_t *)snrt_l1alloc(n);
  *b = (uint8_t *)snrt_l1alloc(n);
  *nw = (uint8_t *)snrt_l1alloc(n);
  for (unsigned int i = 0; i < n; i++) {
    (*a)[i] = (uint8_t)(i * 3 + 1);
    (*b)[i] = (uint8_t)(i * 5 + 2);
    (*nw)[i] = (uint8_t)(0xC0 ^ i);
  }
  asm volatile("vle8.v v8, (%0)" ::"r"(*a) : "memory");
  asm volatile("vle8.v v16, (%0)" ::"r"(*b) : "memory");
  return n;
}

// v24..v31 must hold a + b, computed from the sources before the overwrite
static void war_check_sum(int casenum, unsigned int n, const uint8_t *a,
                          const uint8_t *b) {
  uint8_t *dst = (uint8_t *)snrt_l1alloc(n);
  uint8_t *gold = (uint8_t *)snrt_l1alloc(n);
  for (unsigned int i = 0; i < n; i++) {
    gold[i] = (uint8_t)(a[i] + b[i]);
    dst[i] = 0;
  }
  asm volatile("vsetvli zero, %0, e8, m8, ta, ma" ::"r"(n));
  asm volatile("vse8.v v24, (%0)" ::"r"(dst) : "memory");
  VMCMP(uint8_t, "%hhu", casenum, dst, gold, n);
}

// The load overwrites v15, the last register of vs2 = v8..v15
void TEST_CASE10(void) {
  uint8_t *a, *b, *nw;
  unsigned int n = war_setup(&a, &b, &nw);
  unsigned int vlenb = n / 8;

  asm volatile("vsetvli zero, %0, e8, m8, ta, ma\n"
               "vadd.vv v24, v8, v16\n"
               "vsetvli zero, %1, e8, m1, ta, ma\n"
               "vle8.v  v15, (%2)" ::"r"(n),
               "r"(vlenb), "r"(nw)
               : "memory");
  war_check_sum(30, n, a, b);

  uint8_t *dst = (uint8_t *)snrt_l1alloc(vlenb);
  asm volatile("vsetvli zero, %0, e8, m1, ta, ma" ::"r"(vlenb));
  asm volatile("vse8.v v15, (%0)" ::"r"(dst) : "memory");
  VMCMP(uint8_t, "%hhu", 31, dst, nw, vlenb);
}

// The load overwrites v23, the last register of vs1 = v16..v23
void TEST_CASE11(void) {
  uint8_t *a, *b, *nw;
  unsigned int n = war_setup(&a, &b, &nw);
  unsigned int vlenb = n / 8;

  asm volatile("vsetvli zero, %0, e8, m8, ta, ma\n"
               "vadd.vv v24, v8, v16\n"
               "vsetvli zero, %1, e8, m1, ta, ma\n"
               "vle8.v  v23, (%2)" ::"r"(n),
               "r"(vlenb), "r"(nw)
               : "memory");
  war_check_sum(32, n, a, b);

  uint8_t *dst = (uint8_t *)snrt_l1alloc(vlenb);
  asm volatile("vsetvli zero, %0, e8, m1, ta, ma" ::"r"(vlenb));
  asm volatile("vse8.v v23, (%0)" ::"r"(dst) : "memory");
  VMCMP(uint8_t, "%hhu", 33, dst, nw, vlenb);
}

// Aligned WAR: the load overwrites the whole vs2 group from its base. This case
// may still chain (the load follows the vadd word by word), and must still
// give the right result.
void TEST_CASE12(void) {
  uint8_t *a, *b, *nw;
  unsigned int n = war_setup(&a, &b, &nw);

  asm volatile("vsetvli zero, %0, e8, m8, ta, ma\n"
               "vadd.vv v24, v8, v16\n"
               "vle8.v  v8, (%1)" ::"r"(n),
               "r"(nw)
               : "memory");
  war_check_sum(34, n, a, b);

  uint8_t *dst = (uint8_t *)snrt_l1alloc(n);
  asm volatile("vsetvli zero, %0, e8, m8, ta, ma" ::"r"(n));
  asm volatile("vse8.v v8, (%0)" ::"r"(dst) : "memory");
  VMCMP(uint8_t, "%hhu", 35, dst, nw, n);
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
  TEST_CASE_MF8();
  TEST_CASE9();
  TEST_CASE10();
  TEST_CASE11();
  TEST_CASE12();

  EXIT_CHECK();
}
