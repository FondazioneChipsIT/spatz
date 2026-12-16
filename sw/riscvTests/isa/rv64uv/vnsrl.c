// Copyright 2021 ETH Zurich and University of Bologna.
// Solderpad Hardware License, Version 0.51, see LICENSE for details.
// SPDX-License-Identifier: SHL-0.51
//
// Author: Matheus Cavalcante <matheusd@iis.ee.ethz.ch>
//         Basile Bougenot <bbougenot@student.ethz.ch>

#include "vector_macros.h"

void TEST_CASE1(void) {
  VSET(16, e8, m2);
  VLOAD_16(v4, 0xFF00, 0xFF00, 0xFF00, 0xFF00, 0xFF00, 0xFF00, 0xFF00, 0xFF00,
           0xFF00, 0xFF00, 0xFF00, 0xFF00, 0xFF00, 0xFF00, 0xFF00, 0xFF00);
  VLOAD_8(v12, 0, 1, 2, 3, 7, 15, 31, 32, 0, 1, 2, 3, 7, 15, 31, 32);
  asm volatile("vnsrl.wv v8, v4, v12");
  VCMP_U8(1, v8, 0x00, 0x80, 0xC0, 0xE0, 0xFE, 0x01, 0x01, 0x00, 0x00, 0x80,
          0xC0, 0xE0, 0xFE, 0x01, 0x01, 0x00);

  VSET(16, e16, m2);
  VLOAD_32(v4, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000,
           0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000,
           0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000,
           0xFFFF0000);
  VLOAD_16(v12, 0, 1, 2, 3, 7, 15, 31, 32, 0, 1, 2, 3, 7, 15, 31, 32);
  asm volatile("vnsrl.wv v8, v4, v12");
  VCMP_U16(2, v8, 0x0000, 0x8000, 0xC000, 0xE000, 0xFE00, 0xFFFE, 0x0001,
           0x0000, 0x0000, 0x8000, 0xC000, 0xE000, 0xFE00, 0xFFFE, 0x0001,
           0x0000);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_64(v4, 0xFFFFFFFF00000000, 0xFFFFFFFF00000000, 0xFFFFFFFF00000000,
           0xFFFFFFFF00000000, 0xFFFFFFFF00000000, 0xFFFFFFFF00000000,
           0xFFFFFFFF00000000, 0xFFFFFFFF00000000, 0xFFFFFFFF00000000,
           0xFFFFFFFF00000000, 0xFFFFFFFF00000000, 0xFFFFFFFF00000000,
           0xFFFFFFFF00000000, 0xFFFFFFFF00000000, 0xFFFFFFFF00000000,
           0xFFFFFFFF00000000);
  VLOAD_32(v12, 0, 1, 2, 3, 7, 15, 31, 32, 0, 1, 2, 3, 7, 15, 31, 32);
  asm volatile("vnsrl.wv v8, v4, v12");
  VCMP_U32(3, v8, 0x00000000, 0x80000000, 0xC0000000, 0xE0000000, 0xFE000000,
           0xFFFE0000, 0xFFFFFFFE, 0xFFFFFFFF, 0x00000000, 0x80000000,
           0xC0000000, 0xE0000000, 0xFE000000, 0xFFFE0000, 0xFFFFFFFE,
           0xFFFFFFFF);
#endif
};

void TEST_CASE2(void) {
  VSET(16, e8, m2);
  VLOAD_16(v4, 0xFF00, 0xFF00, 0xFF00, 0xFF00, 0xFF00, 0xFF00, 0xFF00, 0xFF00,
           0xFF00, 0xFF00, 0xFF00, 0xFF00, 0xFF00, 0xFF00, 0xFF00, 0xFF00);
  VLOAD_8(v12, 0, 1, 2, 3, 7, 15, 31, 32, 0, 1, 2, 3, 7, 15, 31, 32);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v8);
  asm volatile("vnsrl.wv v8, v4, v12, v0.t");
  VCMP_U8(4, v8, 0x00, 0x80, 0x00, 0xE0, 0x00, 0x01, 0x00, 0x00, 0x00, 0x80,
          0x00, 0xE0, 0x00, 0x01, 0x00, 0x00);

  VSET(16, e16, m2);
  VLOAD_32(v4, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000,
           0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000,
           0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000,
           0xFFFF0000);
  VLOAD_16(v12, 0, 1, 2, 3, 7, 15, 31, 32, 0, 1, 2, 3, 7, 15, 31, 32);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v8);
  asm volatile("vnsrl.wv v8, v4, v12, v0.t");
  VCMP_U16(5, v8, 0x0000, 0x8000, 0x0000, 0xE000, 0x0000, 0xFFFE, 0x0000,
           0x0000, 0x0000, 0x8000, 0x0000, 0xE000, 0x0000, 0xFFFE, 0x0000,
           0x0000);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_64(v4, 0xFFFFFFFF00000000, 0xFFFFFFFF00000000, 0xFFFFFFFF00000000,
           0xFFFFFFFF00000000, 0xFFFFFFFF00000000, 0xFFFFFFFF00000000,
           0xFFFFFFFF00000000, 0xFFFFFFFF00000000, 0xFFFFFFFF00000000,
           0xFFFFFFFF00000000, 0xFFFFFFFF00000000, 0xFFFFFFFF00000000,
           0xFFFFFFFF00000000, 0xFFFFFFFF00000000, 0xFFFFFFFF00000000,
           0xFFFFFFFF00000000);
  VLOAD_32(v12, 0, 1, 2, 3, 7, 15, 31, 32, 0, 1, 2, 3, 7, 15, 31, 32);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v8);
  asm volatile("vnsrl.wv v8, v4, v12, v0.t");
  VCMP_U32(6, v8, 0x00000000, 0x80000000, 0x00000000, 0xE0000000, 0x00000000,
           0xFFFE0000, 0x00000000, 0xFFFFFFFF, 0x00000000, 0x80000000,
           0x00000000, 0xE0000000, 0x00000000, 0xFFFE0000, 0x00000000,
           0xFFFFFFFF);
#endif
};

void TEST_CASE3(void) {
  const uint64_t scalar = 2;

  VSET(16, e8, m2);
  VLOAD_16(v4, 0x0004, 0x0008, 0x000C, 0x0010, 0x0014, 0x0018, 0x001C, 0x0020,
           0xFFE0, 0xFFE4, 0xFFE8, 0xFFEC, 0xFFF0, 0xFFF4, 0xFFF8, 0xFFFC);
  asm volatile("vnsrl.wx v8, v4, %[A]" ::[A] "r"(scalar));
  VCMP_U8(7, v8, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0xF8, 0xF9,
          0xFA, 0xFB, 0xFC, 0xFD, 0xFE, 0xFF);

  VSET(16, e16, m2);
  VLOAD_32(v4, 0x00000004, 0x00000008, 0x0000000C, 0x00000010, 0x00000014,
           0x00000018, 0x0000001C, 0x00000020, 0xFFFFFFE0, 0xFFFFFFE4,
           0xFFFFFFE8, 0xFFFFFFEC, 0xFFFFFFF0, 0xFFFFFFF4, 0xFFFFFFF8,
           0xFFFFFFFC);
  asm volatile("vnsrl.wx v8, v4, %[A]" ::[A] "r"(scalar));
  VCMP_U16(8, v8, 0x0001, 0x0002, 0x0003, 0x0004, 0x0005, 0x0006, 0x0007,
           0x0008, 0xFFF8, 0xFFF9, 0xFFFA, 0xFFFB, 0xFFFC, 0xFFFD, 0xFFFE,
           0xFFFF);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_64(v4, 0x0000000000000004, 0x0000000000000008, 0x000000000000000C,
           0x0000000000000010, 0x0000000000000014, 0x0000000000000018,
           0x000000000000001C, 0x0000000000000020, 0xFFFFFFFFFFFFFFE0,
           0xFFFFFFFFFFFFFFE4, 0xFFFFFFFFFFFFFFE8, 0xFFFFFFFFFFFFFFEC,
           0xFFFFFFFFFFFFFFF0, 0xFFFFFFFFFFFFFFF4, 0xFFFFFFFFFFFFFFF8,
           0xFFFFFFFFFFFFFFFC);
  asm volatile("vnsrl.wx v8, v4, %[A]" ::[A] "r"(scalar));
  VCMP_U32(9, v8, 0x00000001, 0x00000002, 0x00000003, 0x00000004, 0x00000005,
           0x00000006, 0x00000007, 0x00000008, 0xFFFFFFF8, 0xFFFFFFF9,
           0xFFFFFFFA, 0xFFFFFFFB, 0xFFFFFFFC, 0xFFFFFFFD, 0xFFFFFFFE,
           0xFFFFFFFF);
#endif
};

void TEST_CASE4(void) {
  const uint64_t scalar = 2;

  VSET(16, e8, m2);
  VLOAD_16(v4, 0x0004, 0x0008, 0x000C, 0x0010, 0x0014, 0x0018, 0x001C, 0x0020,
           0xFFE0, 0xFFE4, 0xFFE8, 0xFFEC, 0xFFF0, 0xFFF4, 0xFFF8, 0xFFFC);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v8);
  asm volatile("vnsrl.wx v8, v4, %[A], v0.t" ::[A] "r"(scalar));
  VCMP_U8(10, v8, 0x00, 0x02, 0x00, 0x04, 0x00, 0x06, 0x00, 0x08, 0x00, 0xF9,
          0x00, 0xFB, 0x00, 0xFD, 0x00, 0xFF);

  VSET(16, e16, m2);
  VLOAD_32(v4, 0x00000004, 0x00000008, 0x0000000C, 0x00000010, 0x00000014,
           0x00000018, 0x0000001C, 0x00000020, 0xFFFFFFE0, 0xFFFFFFE4,
           0xFFFFFFE8, 0xFFFFFFEC, 0xFFFFFFF0, 0xFFFFFFF4, 0xFFFFFFF8,
           0xFFFFFFFC);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v8);
  asm volatile("vnsrl.wx v8, v4, %[A], v0.t" ::[A] "r"(scalar));
  VCMP_U16(11, v8, 0x0000, 0x0002, 0x0000, 0x0004, 0x0000, 0x0006, 0x0000,
           0x0008, 0x0000, 0xFFF9, 0x0000, 0xFFFB, 0x0000, 0xFFFD, 0x0000,
           0xFFFF);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_64(v4, 0x0000000000000004, 0x0000000000000008, 0x000000000000000C,
           0x0000000000000010, 0x0000000000000014, 0x0000000000000018,
           0x000000000000001C, 0x0000000000000020, 0xFFFFFFFFFFFFFFE0,
           0xFFFFFFFFFFFFFFE4, 0xFFFFFFFFFFFFFFE8, 0xFFFFFFFFFFFFFFEC,
           0xFFFFFFFFFFFFFFF0, 0xFFFFFFFFFFFFFFF4, 0xFFFFFFFFFFFFFFF8,
           0xFFFFFFFFFFFFFFFC);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v8);
  asm volatile("vnsrl.wx v8, v4, %[A], v0.t" ::[A] "r"(scalar));
  VCMP_U32(12, v8, 0x00000000, 0x00000002, 0x00000000, 0x00000004, 0x00000000,
           0x00000006, 0x00000000, 0x00000008, 0x00000000, 0xFFFFFFF9,
           0x00000000, 0xFFFFFFFB, 0x00000000, 0xFFFFFFFD, 0x00000000,
           0xFFFFFFFF);
#endif
};

void TEST_CASE5(void) {
  VSET(16, e8, m2);
  VLOAD_16(v4, 0x0004, 0x0008, 0x000C, 0x0010, 0x0014, 0x0018, 0x001C, 0x0020,
           0xFFE0, 0xFFE4, 0xFFE8, 0xFFEC, 0xFFF0, 0xFFF4, 0xFFF8, 0xFFFC);
  asm volatile("vnsrl.wi v8, v4, 2");
  VCMP_U8(13, v8, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0xF8, 0xF9,
          0xFA, 0xFB, 0xFC, 0xFD, 0xFE, 0xFF);

  VSET(16, e16, m2);
  VLOAD_32(v4, 0x00000004, 0x00000008, 0x0000000C, 0x00000010, 0x00000014,
           0x00000018, 0x0000001C, 0x00000020, 0xFFFFFFE0, 0xFFFFFFE4,
           0xFFFFFFE8, 0xFFFFFFEC, 0xFFFFFFF0, 0xFFFFFFF4, 0xFFFFFFF8,
           0xFFFFFFFC);
  asm volatile("vnsrl.wi v8, v4, 2");
  VCMP_U16(14, v8, 0x0001, 0x0002, 0x0003, 0x0004, 0x0005, 0x0006, 0x0007,
           0x0008, 0xFFF8, 0xFFF9, 0xFFFA, 0xFFFB, 0xFFFC, 0xFFFD, 0xFFFE,
           0xFFFF);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_64(v4, 0x0000000000000004, 0x0000000000000008, 0x000000000000000C,
           0x0000000000000010, 0x0000000000000014, 0x0000000000000018,
           0x000000000000001C, 0x0000000000000020, 0xFFFFFFFFFFFFFFE0,
           0xFFFFFFFFFFFFFFE4, 0xFFFFFFFFFFFFFFE8, 0xFFFFFFFFFFFFFFEC,
           0xFFFFFFFFFFFFFFF0, 0xFFFFFFFFFFFFFFF4, 0xFFFFFFFFFFFFFFF8,
           0xFFFFFFFFFFFFFFFC);
  asm volatile("vnsrl.wi v8, v4, 2");
  VCMP_U32(15, v8, 0x00000001, 0x00000002, 0x00000003, 0x00000004, 0x00000005,
           0x00000006, 0x00000007, 0x00000008, 0xFFFFFFF8, 0xFFFFFFF9,
           0xFFFFFFFA, 0xFFFFFFFB, 0xFFFFFFFC, 0xFFFFFFFD, 0xFFFFFFFE,
           0xFFFFFFFF);
#endif
};

void TEST_CASE6(void) {
  VSET(16, e8, m2);
  VLOAD_16(v4, 0x0004, 0x0008, 0x000C, 0x0010, 0x0014, 0x0018, 0x001C, 0x0020,
           0xFFE0, 0xFFE4, 0xFFE8, 0xFFEC, 0xFFF0, 0xFFF4, 0xFFF8, 0xFFFC);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v8);
  asm volatile("vnsrl.wi v8, v4, 2, v0.t");
  VCMP_U8(16, v8, 0x00, 0x02, 0x00, 0x04, 0x00, 0x06, 0x00, 0x08, 0x00, 0xF9,
          0x00, 0xFB, 0x00, 0xFD, 0x00, 0xFF);

  VSET(16, e16, m2);
  VLOAD_32(v4, 0x00000004, 0x00000008, 0x0000000C, 0x00000010, 0x00000014,
           0x00000018, 0x0000001C, 0x00000020, 0xFFFFFFE0, 0xFFFFFFE4,
           0xFFFFFFE8, 0xFFFFFFEC, 0xFFFFFFF0, 0xFFFFFFF4, 0xFFFFFFF8,
           0xFFFFFFFC);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v8);
  asm volatile("vnsrl.wi v8, v4, 2, v0.t");
  VCMP_U16(17, v8, 0x0000, 0x0002, 0x0000, 0x0004, 0x0000, 0x0006, 0x0000,
           0x0008, 0x0000, 0xFFF9, 0x0000, 0xFFFB, 0x0000, 0xFFFD, 0x0000,
           0xFFFF);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_64(v4, 0x0000000000000004, 0x0000000000000008, 0x000000000000000C,
           0x0000000000000010, 0x0000000000000014, 0x0000000000000018,
           0x000000000000001C, 0x0000000000000020, 0xFFFFFFFFFFFFFFE0,
           0xFFFFFFFFFFFFFFE4, 0xFFFFFFFFFFFFFFE8, 0xFFFFFFFFFFFFFFEC,
           0xFFFFFFFFFFFFFFF0, 0xFFFFFFFFFFFFFFF4, 0xFFFFFFFFFFFFFFF8,
           0xFFFFFFFFFFFFFFFC);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v8);
  asm volatile("vnsrl.wi v8, v4, 2, v0.t");
  VCMP_U32(18, v8, 0x00000000, 0x00000002, 0x00000000, 0x00000004, 0x00000000,
           0x00000006, 0x00000000, 0x00000008, 0x00000000, 0xFFFFFFF9,
           0x00000000, 0xFFFFFFFB, 0x00000000, 0xFFFFFFFD, 0x00000000,
           0xFFFFFFFF);
#endif
};

// Shift amounts >= SEW: the shift happens at 2*SEW, so bits from the upper
// half of each wide element must reach the result. Only log2(2*SEW) bits of
// the shift amount are used, so junk above them (scalar 0x...F4 at e8 -> 4)
// must be ignored. The .wi immediate is a zero-extended uimm5: 31 must not
// turn into 63 at a 64-bit source.
void TEST_CASE7(void) {
  uint64_t scalar = 12;

  VSET(16, e8, m2);
  VLOAD_16(v4, 0x1234, 0xABCD, 0x8000, 0x7FFF, 0xFFFF, 0x0001, 0xF0F0, 0x0F0F,
           0x8001, 0x5555, 0xAAAA, 0x00FF, 0xFF00, 0x4321, 0xDCBA, 0x7F80);
  asm volatile("vnsrl.wx v8, v4, %[A]" ::[A] "r"(scalar));
  VCMP_U8(19, v8, 0x01, 0x0A, 0x08, 0x07, 0x0F, 0x00, 0x0F, 0x00, 0x08, 0x05,
          0x0A, 0x00, 0x0F, 0x04, 0x0D, 0x07);

  scalar = 0xFFFFFFFFFFFFFFF4;
  asm volatile("vnsrl.wx v8, v4, %[A]" ::[A] "r"(scalar));
  VCMP_U8(20, v8, 0x23, 0xBC, 0x00, 0xFF, 0xFF, 0x00, 0x0F, 0xF0, 0x00, 0x55,
          0xAA, 0x0F, 0xF0, 0x32, 0xCB, 0xF8);

  VSET(16, e16, m2);
  VLOAD_32(v4, 0x12345678, 0x89ABCDEF, 0x80000000, 0x7FFFFFFF, 0xFFFFFFFF,
           0x00000001, 0xF0F0F0F0, 0x0F0F0F0F, 0x80000001, 0x55555555,
           0xAAAAAAAA, 0x0000FFFF, 0xFFFF0000, 0x87654321, 0xDEADBEEF,
           0x7FFF8000);
  asm volatile("vnsrl.wi v8, v4, 20");
  VCMP_U16(21, v8, 0x0123, 0x089A, 0x0800, 0x07FF, 0x0FFF, 0x0000, 0x0F0F,
           0x00F0, 0x0800, 0x0555, 0x0AAA, 0x0000, 0x0FFF, 0x0876, 0x0DEA,
           0x07FF);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_64(v4, 0x123456789ABCDEF0, 0xFEDCBA9876543210, 0x8000000000000000,
           0x7FFFFFFFFFFFFFFF, 0xFFFFFFFFFFFFFFFF, 0x0000000000000001,
           0xF0F0F0F0F0F0F0F0, 0x0F0F0F0F0F0F0F0F, 0x8000000000000001,
           0x5555555555555555, 0xAAAAAAAAAAAAAAAA, 0x00000000FFFFFFFF,
           0xFFFFFFFF00000000, 0x0123456789ABCDEF, 0xDEADBEEFCAFEBABE,
           0x7FFFFFFF80000000);
  asm volatile("vnsrl.wi v8, v4, 31");
  VCMP_U32(22, v8, 0x2468ACF1, 0xFDB97530, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF,
           0x00000000, 0xE1E1E1E1, 0x1E1E1E1E, 0x00000000, 0xAAAAAAAA,
           0x55555555, 0x00000001, 0xFFFFFFFE, 0x02468ACF, 0xBD5B7DDF,
           0xFFFFFFFF);

  scalar = 40;
  asm volatile("vnsrl.wx v8, v4, %[A]" ::[A] "r"(scalar));
  VCMP_U32(23, v8, 0x00123456, 0x00FEDCBA, 0x00800000, 0x007FFFFF, 0x00FFFFFF,
           0x00000000, 0x00F0F0F0, 0x000F0F0F, 0x00800000, 0x00555555,
           0x00AAAAAA, 0x00000000, 0x00FFFFFF, 0x00012345, 0x00DEADBE,
           0x007FFFFF);
#endif
};

// vl = 40 at e8: the 80-byte source spans three VRF words, so vd gets a
// full word (lower + upper half) and then only the lower half of a second
// word, which is itself partial (8 of 16 bytes). The tail (40..47) must keep
// the sentinel.
void TEST_CASE8(void) {
  VSET(48, e8, m2);
  VLOAD_8(v8, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF,
          0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF,
          0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF,
          0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF,
          0xEF, 0xEF, 0xEF, 0xEF);
  VSET(40, e8, m2);
  VLOAD_16(v4, 0x8100, 0x9429, 0xA752, 0xBA7B, 0xCDA4, 0xE0CD, 0xF3F6, 0x061F,
           0x1948, 0x2C71, 0x3F9A, 0x52C3, 0x65EC, 0x7815, 0x8B3E, 0x9E67,
           0xB190, 0xC4B9, 0xD7E2, 0xEA0B, 0xFD34, 0x105D, 0x2386, 0x36AF,
           0x49D8, 0x5C01, 0x6F2A, 0x8253, 0x957C, 0xA8A5, 0xBBCE, 0xCEF7,
           0xE120, 0xF449, 0x0772, 0x1A9B, 0x2DC4, 0x40ED, 0x5316, 0x663F);
  asm volatile("vnsrl.wi v8, v4, 4");
  VSET(48, e8, m2);
  // VCMP holds at most 32 elements: compare through a local buffer
  uint8_t *res = (uint8_t *)snrt_l1alloc(48);
  asm volatile("vse8.v v8, (%0)" ::"r"(res) : "memory");
  VVCMP_U8(24, res, 0x10, 0x42, 0x75, 0xA7, 0xDA, 0x0C, 0x3F, 0x61, 0x94, 0xC7,
           0xF9, 0x2C, 0x5E, 0x81, 0xB3, 0xE6, 0x19, 0x4B, 0x7E, 0xA0, 0xD3,
           0x05, 0x38, 0x6A, 0x9D, 0xC0, 0xF2, 0x25, 0x57, 0x8A, 0xBC, 0xEF,
           0x12, 0x44, 0x77, 0xA9, 0xDC, 0x0E, 0x31, 0x63, 0xEF, 0xEF, 0xEF,
           0xEF, 0xEF, 0xEF, 0xEF, 0xEF);
};

// Masked e8 narrowing: same layout as TEST_CASE8, but now the e8 write
// enables come from v0 for each half-word. Masked-off and tail elements
// must keep the sentinel.
void TEST_CASE9(void) {
  const uint64_t scalar = 6;

  VSET(48, e8, m2);
  VLOAD_8(v8, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF,
          0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF,
          0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF,
          0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF,
          0xEF, 0xEF, 0xEF, 0xEF);
  VSET(40, e8, m2);
  VLOAD_16(v4, 0x8100, 0x9429, 0xA752, 0xBA7B, 0xCDA4, 0xE0CD, 0xF3F6, 0x061F,
           0x1948, 0x2C71, 0x3F9A, 0x52C3, 0x65EC, 0x7815, 0x8B3E, 0x9E67,
           0xB190, 0xC4B9, 0xD7E2, 0xEA0B, 0xFD34, 0x105D, 0x2386, 0x36AF,
           0x49D8, 0x5C01, 0x6F2A, 0x8253, 0x957C, 0xA8A5, 0xBBCE, 0xCEF7,
           0xE120, 0xF449, 0x0772, 0x1A9B, 0x2DC4, 0x40ED, 0x5316, 0x663F);
  VLOAD_8(v0, 0x0F, 0xAA, 0x55, 0xF0, 0x3C);
  asm volatile("vnsrl.wx v8, v4, %[A], v0.t" ::[A] "r"(scalar));
  VSET(48, e8, m2);
  // VCMP holds at most 32 elements: compare through a local buffer
  uint8_t *res = (uint8_t *)snrt_l1alloc(48);
  asm volatile("vse8.v v8, (%0)" ::"r"(res) : "memory");
  VVCMP_U8(25, res, 0x04, 0x50, 0x9D, 0xE9, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xB1,
           0xEF, 0x4B, 0xEF, 0xE0, 0xEF, 0x79, 0xC6, 0xEF, 0x5F, 0xEF, 0xF4,
           0xEF, 0x8E, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0x55, 0xA2, 0xEF, 0x3B,
           0xEF, 0xEF, 0x1D, 0x6A, 0xB7, 0x03, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF,
           0xEF, 0xEF, 0xEF, 0xEF, 0xEF);
};

// Masked e16/e32 narrowing where vl ends in the lower half of the second
// destination word (e16: 20 = 16 + 4, e32: 10 = 8 + 2).
void TEST_CASE10(void) {
  VSET(24, e16, m2);
  VLOAD_16(v8, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF,
           0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF,
           0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF);
  VSET(20, e16, m2);
  VLOAD_32(v4, 0x009D0000, 0x00CC1357, 0x00FB26AE, 0x012A3A05, 0x01594D5C,
           0x018860B3, 0x01B7740A, 0x01E68761, 0x02159AB8, 0x0244AE0F,
           0x0273C166, 0x02A2D4BD, 0x02D1E814, 0x0300FB6B, 0x032F0EC2,
           0x035E2219, 0x038D3570, 0x03BC48C7, 0x03EB5C1E, 0x041A6F75);
  VLOAD_8(v0, 0x5A, 0xC3, 0x0F);
  asm volatile("vnsrl.wi v8, v4, 20, v0.t");
  VSET(24, e16, m2);
  VCMP_U16(26, v8, 0xBEEF, 0x000C, 0xBEEF, 0x0012, 0x0015, 0xBEEF, 0x001B,
           0xBEEF, 0x0021, 0x0024, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0x0032,
           0x0035, 0x0038, 0x003B, 0x003E, 0x0041, 0xBEEF, 0xBEEF, 0xBEEF,
           0xBEEF);

#if ELEN == 64
  const uint64_t scalar = 36;

  VSET(12, e32, m2);
  VLOAD_32(v8, 0xDEADBEEF, 0xDEADBEEF, 0xDEADBEEF, 0xDEADBEEF, 0xDEADBEEF,
           0xDEADBEEF, 0xDEADBEEF, 0xDEADBEEF, 0xDEADBEEF, 0xDEADBEEF,
           0xDEADBEEF, 0xDEADBEEF);
  VSET(10, e32, m2);
  VLOAD_64(v4, 0x9BDF013500000000, 0xC047AE1613579BDF, 0xE4B05AF726AF37BE,
           0x091907D83A06D39D, 0x2D81B4B94D5E6F7C, 0x51EA619A60B60B5B,
           0x76530E7B740DA73A, 0x9ABBBB5C87654319, 0xBF24683D9ABCDEF8,
           0xE38D151EAE147AD7);
  VLOAD_8(v0, 0xB5, 0x02);
  asm volatile("vnsrl.wx v8, v4, %[A], v0.t" ::[A] "r"(scalar));
  VSET(12, e32, m2);
  VCMP_U32(27, v8, 0x09BDF013, 0xDEADBEEF, 0x0E4B05AF, 0xDEADBEEF, 0x02D81B4B,
           0x051EA619, 0xDEADBEEF, 0x09ABBBB5, 0xDEADBEEF, 0x0E38D151,
           0xDEADBEEF, 0xDEADBEEF);
#endif
};

/////////////////////////////////////////////////////////////////////////////
// .wv edge cases. vs1 holds SEW-wide shift amounts next to the 2*SEW-wide vs2,
// so each vs1 VRF word is used for two passes (lower half, then upper half).
/////////////////////////////////////////////////////////////////////////////

// Golden value: logical shift right of the wide element, truncated to SEW. Only log2(2*SEW) bits of the shift amount are used.
#define NSHIFT(DT, ST, SST, x, s) ((DT)((ST)(x) >> ((s) & (8 * sizeof(ST) - 1))))

// Compare n elements of an in-memory buffer against a golden value computed
// from the element index i. Used where VCMP_* (32 elements max) is too small.
#define WV_CHECK(casenum, T, buf, n, expr)                                     \
  do {                                                                         \
    for (unsigned int i = 0; i < (n); i++) {                                   \
      T exp = (T)(expr);                                                       \
      if (buf[i] != exp) {                                                     \
        printf("[TC %d] Index %u FAILED. Got 0x%lx, expected 0x%lx.\n",        \
               casenum, i, (unsigned long)buf[i], (unsigned long)exp);         \
        num_failed++;                                                          \
        return;                                                                \
      }                                                                        \
    }                                                                          \
    printf("[TC %d] PASSED.\n", casenum);                                      \
  } while (0)

// Run vnsrl.wv VD, VS2, VS1 at VLMAX for the given (destination) SEW/LMUL and
// check every element. The shift amounts k * 5 + 1 cover values below, at and
// above 2*SEW (wrapping at SEW bits), so the ignored upper bits are exercised.
#define WV_VLMAX(casenum, EW, LMUL, DT, ST, SST, VLE_W, VLE_N, VSE_N, VD, VS2,  \
                 VS1)                                                          \
  do {                                                                         \
    unsigned long vl_;                                                         \
    VSETMAX(EW, LMUL);                                                         \
    read_vl(vl_);                                                              \
    ST *w_ = (ST *)snrt_l1alloc(vl_ * sizeof(ST));                             \
    DT *s_ = (DT *)snrt_l1alloc(vl_ * sizeof(DT));                             \
    DT *d_ = (DT *)snrt_l1alloc(vl_ * sizeof(DT));                             \
    for (unsigned int k = 0; k < vl_; k++) {                                   \
      w_[k] = (ST)(k * 0x9E3779B97F4A7C15ull + 0x0123456789ABCDEFull);         \
      s_[k] = (DT)(k * 5 + 1);                                                 \
    }                                                                          \
    asm volatile(VLE_W " " VS2 ", (%0)" ::"r"(w_) : "memory");                 \
    asm volatile(VLE_N " " VS1 ", (%0)" ::"r"(s_) : "memory");                 \
    asm volatile("vnsrl.wv " VD ", " VS2 ", " VS1);                              \
    asm volatile(VSE_N " " VD ", (%0)" ::"r"(d_) : "memory");                  \
    WV_CHECK(casenum, DT, d_, vl_, NSHIFT(DT, ST, SST, w_[i], s_[i]));         \
  } while (0)

// Shift-amount edges at e16 (wide e32, so 5 bits are used): 0, 31, 32 (-> 0),
// 33 (-> 1), 47 (-> 15), 63 (-> 31), 0xFFFF (-> 31), 16
void TEST_CASE11(void) {
  VSET(8, e16, m1);
  VLOAD_32(v4, 0x80000001, 0xFFFFFFFF, 0x12345678, 0xFEDCBA98, 0x80000000,
           0x7FFFFFFF, 0x0000FFFF, 0xFFFF0000);
  VLOAD_16(v12, 0x0000, 0x001F, 0x0020, 0x0021, 0x002F, 0x003F, 0xFFFF,
           0x0010);
  asm volatile("vnsrl.wv v8, v4, v12");
  VCMP_U16(28, v8, 0x0001, 0x0001, 0x5678, 0x5D4C, 0x0000, 0x0000, 0x0000,
           0xFFFF);
};

// Masked e16 with a sentinel: vl = 20 crosses a VRF word and ends in the
// lower half of the second vs1 word (on every config), with active elements
// in both halves of each vs1 word. Negative wide values sit where the shift
// amount reaches the sign bit, so vnsrl and vnsra differ.
void TEST_CASE12(void) {
  VSET(24, e16, m2);
  asm volatile("vmv.v.x v8, %0" ::"r"(0xBEEF));
  VSET(20, e16, m2);
  VLOAD_32(v4, 0x009D0000, 0x80CC1357, 0x00FB26AE, 0x012A3A05, 0x01594D5C,
           0x818860B3, 0x81B7740A, 0x81E68761, 0x82159AB8, 0x0244AE0F,
           0x0273C166, 0x02A2D4BD, 0x02D1E814, 0x8300FB6B, 0x832F0EC2,
           0x035E2219, 0x038D3570, 0x83BC48C7, 0x03EB5C1E, 0x041A6F75);
  VLOAD_16(v12, 0x0000, 0x0001, 0x0004, 0x0008, 0x000F, 0x0010, 0x0011,
           0x0014, 0x001F, 0x0020, 0x0021, 0x0028, 0x002F, 0x0030, 0x003F,
           0x0040, 0x0064, 0x00FF, 0x0005, 0x000C);
  VLOAD_8(v0, 0x5A, 0xC3, 0x0F);
  asm volatile("vnsrl.wv v8, v4, v12, v0.t");
  VSET(24, e16, m2);
  VCMP_U16(29, v8, 0xBEEF, 0x09AB, 0xBEEF, 0x2A3A, 0x02B2, 0xBEEF, 0x40DB,
           0xBEEF, 0x0001, 0xAE0F, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0x0001,
           0x2219, 0xD357, 0x0001, 0x5AE0, 0x41A6, 0xBEEF, 0xBEEF, 0xBEEF,
           0xBEEF);
};

// Full VLMAX at m4 (the largest legal LMUL: vs2 is m8), so vs1 spans several
// VRF words and registers, plus LMUL <= 1 (vs1 and vd fractional or single)
void TEST_CASE13(void) {
  WV_VLMAX(30, e8, m4, uint8_t, uint16_t, int16_t, "vle16.v", "vle8.v",
           "vse8.v", "v4", "v16", "v8");
  WV_VLMAX(31, e16, m4, uint16_t, uint32_t, int32_t, "vle32.v", "vle16.v",
           "vse16.v", "v4", "v16", "v8");
#if ELEN == 64
  WV_VLMAX(32, e32, m4, uint32_t, uint64_t, int64_t, "vle64.v", "vle32.v",
           "vse32.v", "v4", "v16", "v8");
#endif
  WV_VLMAX(33, e16, m1, uint16_t, uint32_t, int32_t, "vle32.v", "vle16.v",
           "vse16.v", "v4", "v16", "v8");
  WV_VLMAX(34, e8, mf2, uint8_t, uint16_t, int16_t, "vle16.v", "vle8.v",
           "vse8.v", "v4", "v16", "v8");
};

// Legal overlaps:
// - vd == vs1 (same EEW): the lower pass writes the lower half of each vd
//   word before the upper pass reads the upper half of the same vs1 word
// - vd in the lowest-numbered part of vs2 (v4..v5 inside v4..v7)
void TEST_CASE14(void) {
  WV_VLMAX(35, e8, m2, uint8_t, uint16_t, int16_t, "vle16.v", "vle8.v",
           "vse8.v", "v8", "v4", "v8");
  WV_VLMAX(36, e8, m2, uint8_t, uint16_t, int16_t, "vle16.v", "vle8.v",
           "vse8.v", "v4", "v4", "v12");
};

// vl = 27 at e8: the last vs1 word is partly filled and its upper half is
// needed (27 mod 32 = 27 on default, 27 mod 16 = 11 on 32b). Needs the bug 6
// fix (spatz_rtl_bug_notes.md): without it, elements 16..26 (default) are
// shifted by 0.
void TEST_CASE15(void) {
  VSET(32, e8, m2);
  asm volatile("vmv.v.x v8, %0" ::"r"(0xEF));
  VSET(27, e8, m2);
  VLOAD_16(v4, 0x8642, 0x9999, 0xACF0, 0xC047, 0xD39E, 0xE6F5, 0xFA4C, 0x0DA3,
           0x20FA, 0x3451, 0x47A8, 0x5AFF, 0x6E56, 0x81AD, 0x9504, 0xA85B,
           0xBBB2, 0xCF09, 0xE260, 0xF5B7, 0x090E, 0x1C65, 0x2FBC, 0x4313,
           0x566A, 0x69C1, 0x7D18);
  VLOAD_8(v12, 0x01, 0x04, 0x07, 0x0A, 0x0D, 0x10, 0x13, 0x16, 0x19, 0x1C, 0x1F,
          0x22, 0x25, 0x28, 0x2B, 0x2E, 0x31, 0x34, 0x37, 0x3A, 0x3D, 0x40,
          0x43, 0x46, 0x49, 0x4C, 0x4F);
  asm volatile("vnsrl.wv v8, v4, v12");
  VSET(32, e8, m2);
  VCMP_U8(37, v8, 0x21, 0x99, 0x59, 0x30, 0x06, 0xF5, 0x49, 0x36, 0x10, 0x03,
          0x00, 0xBF, 0x72, 0x81, 0x12, 0x02, 0xD9, 0xF0, 0xC4, 0x3D, 0x00,
          0x65, 0xF7, 0x0C, 0x2B, 0x06, 0x00, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF);
};

// Load a VLMAX e8/m4 .wv setup: wide source (e16) into v16..v23 and shift
// amounts (e8) into v8..v11. Returns vl and the source buffers.
#define WV_SETUP_E8M4(vl, w, s)                                                \
  do {                                                                         \
    VSETMAX(e8, m4);                                                           \
    read_vl(vl);                                                               \
    w = (uint16_t *)snrt_l1alloc(vl * sizeof(uint16_t));                       \
    s = (uint8_t *)snrt_l1alloc(vl * sizeof(uint8_t));                         \
    for (unsigned int k = 0; k < vl; k++) {                                    \
      w[k] = (uint16_t)(k * 0x9E3779B97F4A7C15ull + 0x0123456789ABCDEFull);    \
      s[k] = (uint8_t)(k * 5 + 1);                                             \
    }                                                                          \
    asm volatile("vle16.v v16, (%0)" ::"r"(w) : "memory");                     \
    asm volatile("vle8.v v8, (%0)" ::"r"(s) : "memory");                       \
  } while (0)

// WAR on vs1: each vs1 word is read twice (lower pass, then upper pass), so an
// instruction that overwrites vs1 right behind the .wv must not do so before
// the second read. The writer is on another unit (slide unit, then LSU), so
// it runs in parallel with the VFU. vd must use the OLD shift amounts.
void TEST_CASE16(void) {
  unsigned long vl;
  uint16_t *w;
  uint8_t *s;

  // Writer on the slide unit
  WV_SETUP_E8M4(vl, w, s);
  asm volatile("vnsrl.wv v4, v16, v8\n"
               "vmv.v.i v8, 0");
  uint8_t *d = (uint8_t *)snrt_l1alloc(vl * sizeof(uint8_t));
  uint8_t *z = (uint8_t *)snrt_l1alloc(vl * sizeof(uint8_t));
  asm volatile("vse8.v v4, (%0)" ::"r"(d) : "memory");
  asm volatile("vse8.v v8, (%0)" ::"r"(z) : "memory");
  WV_CHECK(38, uint8_t, d, vl, NSHIFT(uint8_t, uint16_t, int16_t, w[i], s[i]));
  WV_CHECK(39, uint8_t, z, vl, 0);

  // Writer on the LSU (loads zeros into vs1)
  WV_SETUP_E8M4(vl, w, s);
  uint8_t *zeros = (uint8_t *)snrt_l1alloc(vl * sizeof(uint8_t));
  for (unsigned int k = 0; k < vl; k++)
    zeros[k] = 0;
  asm volatile("vnsrl.wv v4, v16, v8\n"
               "vle8.v v8, (%0)" ::"r"(zeros)
               : "memory");
  asm volatile("vse8.v v4, (%0)" ::"r"(d) : "memory");
  asm volatile("vse8.v v8, (%0)" ::"r"(z) : "memory");
  WV_CHECK(40, uint8_t, d, vl, NSHIFT(uint8_t, uint16_t, int16_t, w[i], s[i]));
  WV_CHECK(41, uint8_t, z, vl, 0);
};

// RAW chaining at m4, on both sides of the .wv:
// - vs1 produced right before (vid.v: shift amount = element index)
// - vd consumed right after: vd is written in half-words (two passes per
//   word), so a consumer that chains too early would see a missing upper half
void TEST_CASE17(void) {
  unsigned long vl;
  uint16_t *w;
  uint8_t *s;

  // vs1 comes from vid.v alone: no earlier write to v8. A load into v8 right
  // before vid would race with it on 32b (spatz_rtl_bug_notes.md, bug 7;
  // vnsrl.c TEST_CASE20).
  VSETMAX(e8, m4);
  read_vl(vl);
  w = (uint16_t *)snrt_l1alloc(vl * sizeof(uint16_t));
  for (unsigned int k = 0; k < vl; k++)
    w[k] = (uint16_t)(k * 0x9E3779B97F4A7C15ull + 0x0123456789ABCDEFull);
  asm volatile("vle16.v v16, (%0)" ::"r"(w) : "memory");
  asm volatile("vid.v v8\n"
               "vnsrl.wv v4, v16, v8");
  uint8_t *d = (uint8_t *)snrt_l1alloc(vl * sizeof(uint8_t));
  asm volatile("vse8.v v4, (%0)" ::"r"(d) : "memory");
  WV_CHECK(42, uint8_t, d, vl,
           NSHIFT(uint8_t, uint16_t, int16_t, w[i], (uint8_t)i));

  WV_SETUP_E8M4(vl, w, s);
  asm volatile("vnsrl.wv v4, v16, v8\n"
               "vadd.vv v12, v4, v4");
  uint8_t *sum = (uint8_t *)snrt_l1alloc(vl * sizeof(uint8_t));
  asm volatile("vse8.v v4, (%0)" ::"r"(d) : "memory");
  asm volatile("vse8.v v12, (%0)" ::"r"(sum) : "memory");
  WV_CHECK(43, uint8_t, d, vl, NSHIFT(uint8_t, uint16_t, int16_t, w[i], s[i]));
  WV_CHECK(44, uint8_t, sum, vl,
           2 * NSHIFT(uint8_t, uint16_t, int16_t, w[i], s[i]));
};

// vl = 0: nothing may be written
void TEST_CASE18(void) {
  VSET(16, e16, m1);
  asm volatile("vmv.v.x v8, %0" ::"r"(0xBEEF));
  VLOAD_32(v4, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16);
  VLOAD_16(v12, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15);
  VSET(0, e16, m1);
  asm volatile("vnsrl.wv v8, v4, v12");
  VSET(16, e16, m1);
  VCMP_U16(45, v8, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF,
           0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF,
           0xBEEF);
};

// Masked with vd == vs1: masked-off elements keep their old value, which is
// their own shift amount. vl = 32 at e8 uses both halves of a vs1 word
// (default) and has active elements in each half.
void TEST_CASE19(void) {
  VSET(32, e8, m2);
  VLOAD_16(v4, 0x9C41, 0xC79E, 0xF2FB, 0x1E58, 0x49B5, 0x7512, 0xA06F, 0xCBCC,
           0xF729, 0x2286, 0x4DE3, 0x7940, 0xA49D, 0xCFFA, 0xFB57, 0x26B4,
           0x5211, 0x7D6E, 0xA8CB, 0xD428, 0xFF85, 0x2AE2, 0x563F, 0x819C,
           0xACF9, 0xD856, 0x03B3, 0x2F10, 0x5A6D, 0x85CA, 0xB127, 0xDC84);
  VLOAD_8(v8, 0x02, 0x09, 0x10, 0x17, 0x1E, 0x25, 0x2C, 0x33, 0x3A, 0x41, 0x48,
          0x4F, 0x56, 0x5D, 0x64, 0x6B, 0x72, 0x79, 0x80, 0x87, 0x8E, 0x95,
          0x9C, 0xA3, 0xAA, 0xB1, 0xB8, 0xBF, 0xC6, 0xCD, 0xD4, 0xDB);
  // Active: 1, 3, 4, 6, 8, 9, 14, 15, 16..19, 28..31
  VLOAD_8(v0, 0x5A, 0xC3, 0x0F, 0xF0);
  asm volatile("vnsrl.wv v8, v4, v8, v0.t");
  VCMP_U8(46, v8, 0x02, 0x63, 0x10, 0x3C, 0x01, 0x25, 0x0A, 0x33, 0x3D, 0x43,
          0x48, 0x4F, 0x56, 0x5D, 0xB5, 0x04, 0x84, 0x3E, 0xCB, 0xA8, 0x8E,
          0x95, 0x9C, 0xA3, 0xAA, 0xB1, 0xB8, 0xBF, 0x69, 0x04, 0x12, 0x1B);
};

// WAW between a load and a VFU write to the same register group: vle8.v v8
// (LSU) then vid.v v8 (VFU) at e8/m4. On the 32b config the load's writes to
// v9 land after vid's, so v9 keeps the loaded values (index 64..127 at
// VLEN = 512). Not specific to .wv: the .wv only reads what is in v8..v11.
// See spatz_rtl_bug_notes.md, bug 7.
void TEST_CASE20(void) {
  unsigned long vl;
  uint16_t *w;
  uint8_t *s;

  WV_SETUP_E8M4(vl, w, s);
  asm volatile("vid.v v8\n"
               "vnsrl.wv v4, v16, v8");
  uint8_t *d = (uint8_t *)snrt_l1alloc(vl * sizeof(uint8_t));
  uint8_t *idx = (uint8_t *)snrt_l1alloc(vl * sizeof(uint8_t));
  asm volatile("vse8.v v4, (%0)" ::"r"(d) : "memory");
  asm volatile("vse8.v v8, (%0)" ::"r"(idx) : "memory");
  // v8 first: it shows the WAW directly
  WV_CHECK(47, uint8_t, idx, vl, i);
  WV_CHECK(48, uint8_t, d, vl,
           NSHIFT(uint8_t, uint16_t, int16_t, w[i], (uint8_t)i));
};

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
  TEST_CASE11();
  TEST_CASE12();
  TEST_CASE13();
  TEST_CASE14();
  // TEST_CASE15(); BUG
  TEST_CASE16();
  TEST_CASE17();
  TEST_CASE18();
  TEST_CASE19();
  // TEST_CASE20(); BUG

  EXIT_CHECK();
}
