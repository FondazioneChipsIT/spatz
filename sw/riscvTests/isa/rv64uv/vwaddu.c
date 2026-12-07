// Copyright 2021 ETH Zurich and University of Bologna.
// Solderpad Hardware License, Version 0.51, see LICENSE for details.
// SPDX-License-Identifier: SHL-0.51
//
// Author: Matheus Cavalcante <matheusd@iis.ee.ethz.ch>
//         Basile Bougenot <bbougenot@student.ethz.ch>

#include "vector_macros.h"
#define V8_GROUP "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15"

static inline uint32_t get_vlenb(void) {
  uint32_t vlenb;
  asm volatile("csrr %0, vlenb" : "=r"(vlenb));
  return vlenb;
}

void TEST_CASE1(void) {
  VSET(16, e8, m2);
  VLOAD_8(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vwaddu.vv v12, v4, v8");
  VSET(16, e16, m4);
  VCMP_U16(1, v12, 2, 4, 6, 8, 10, 12, 14, 16, 2, 4, 6, 8, 10, 12, 14, 16);

  VSET(16, e16, m2);
  VLOAD_16(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_16(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vwaddu.vv v12, v4, v8");
  VSET(16, e32, m4);
  VCMP_U32(2, v12, 2, 4, 6, 8, 10, 12, 14, 16, 2, 4, 6, 8, 10, 12, 14, 16);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_32(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_32(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vwaddu.vv v12, v4, v8");
  VSET(16, e64, m4);
  VCMP_U64(3, v12, 2, 4, 6, 8, 10, 12, 14, 16, 2, 4, 6, 8, 10, 12, 14, 16);
#endif
}

void TEST_CASE2(void) {
  VSET(16, e8, m2);
  VLOAD_8(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e16, m4);
  VCLEAR(v16);
  VSET(16, e8, m2);
  asm volatile("vwaddu.vv v16, v4, v8, v0.t");
  VSET(16, e16, m4);
  VCMP_U16(4, v16, 0, 4, 0, 8, 0, 12, 0, 16, 0, 4, 0, 8, 0, 12, 0, 16);

  VSET(16, e16, m2);
  VLOAD_16(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_16(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e32, m4);
  VCLEAR(v16);
  VSET(16, e16, m2);
  asm volatile("vwaddu.vv v16, v4, v8, v0.t");
  VSET(16, e32, m4);
  VCMP_U32(5, v16, 0, 4, 0, 8, 0, 12, 0, 16, 0, 4, 0, 8, 0, 12, 0, 16);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_32(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_32(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e64, m4);
  VCLEAR(v16);
  VSET(16, e32, m2);
  asm volatile("vwaddu.vv v16, v4, v8, v0.t");
  VSET(16, e64, m4);
  VCMP_U64(6, v16, 0, 4, 0, 8, 0, 12, 0, 16, 0, 4, 0, 8, 0, 12, 0, 16);
#endif
}

void TEST_CASE3(void) {
  const uint32_t scalar = 5;

  VSET(16, e8, m2);
  VLOAD_8(v4, 1, -2, 3, -4, 5, -6, 7, -8, 9, -10, 11, -12, 13, -14, 15, -16);
  asm volatile("vwaddu.vx v12, v4, %[A]" ::[A] "r"(scalar));
  VSET(16, e16, m4);
  VCMP_U16(7, v12, 6, 259, 8, 257, 10, 255, 12, 253, 14, 251, 16, 249, 18, 247,
           20, 245);

  VSET(16, e16, m2);
  VLOAD_16(v4, 1, -2, 3, -4, 5, -6, 7, -8, 9, -10, 11, -12, 13, -14, 15, -16);
  asm volatile("vwaddu.vx v12, v4, %[A]" ::[A] "r"(scalar));
  VSET(16, e32, m4);
  VCMP_U32(8, v12, 6, 65539, 8, 65537, 10, 65535, 12, 65533, 14, 65531, 16,
           65529, 18, 65527, 20, 65525);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_32(v4, 1, -2, 3, -4, 5, -6, 7, -8, 9, -10, 11, -12, 13, -14, 15, -16);
  asm volatile("vwaddu.vx v12, v4, %[A]" ::[A] "r"(scalar));
  VSET(16, e64, m4);
  VCMP_U64(9, v12, 6, 4294967299, 8, 4294967297, 10, 4294967295, 12, 4294967293,
           14, 4294967291, 16, 4294967289, 18, 4294967287, 20, 4294967285);
#endif
}

void TEST_CASE4(void) {
  const uint32_t scalar = 5;

  VSET(16, e8, m2);
  VLOAD_8(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e16, m4);
  VCLEAR(v16);
  VSET(16, e8, m2);
  asm volatile("vwaddu.vx v16, v4, %[A], v0.t" ::[A] "r"(scalar));
  VSET(16, e16, m4);
  VCMP_U16(10, v16, 0, 7, 0, 9, 0, 11, 0, 13, 0, 7, 0, 9, 0, 11, 0, 13);

  VSET(16, e16, m2);
  VLOAD_16(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e32, m4);
  VCLEAR(v16);
  VSET(16, e16, m2);
  asm volatile("vwaddu.vx v16, v4, %[A], v0.t" ::[A] "r"(scalar));
  VSET(16, e32, m4);
  VCMP_U32(11, v16, 0, 7, 0, 9, 0, 11, 0, 13, 0, 7, 0, 9, 0, 11, 0, 13);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_32(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e64, m4);
  VCLEAR(v16);
  VSET(16, e32, m2);
  asm volatile("vwaddu.vx v16, v4, %[A], v0.t" ::[A] "r"(scalar));
  VSET(16, e64, m4);
  VCMP_U64(12, v16, 0, 7, 0, 9, 0, 11, 0, 13, 0, 7, 0, 9, 0, 11, 0, 13);
#endif
}

void TEST_CASE5(void) {
  VSET(16, e8, m2);
  VLOAD_16(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vwaddu.wv v16, v4, v8");
  VSET(16, e16, m4);
  VCMP_U16(13, v16, 2, 4, 6, 8, 10, 12, 14, 16, 2, 4, 6, 8, 10, 12, 14, 16);

  VSET(16, e16, m2);
  VLOAD_32(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_16(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vwaddu.wv v16, v4, v8");
  VSET(16, e32, m4);
  VCMP_U32(14, v16, 2, 4, 6, 8, 10, 12, 14, 16, 2, 4, 6, 8, 10, 12, 14, 16);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_64(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_32(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  asm volatile("vwaddu.wv v16, v4, v8");
  VSET(16, e64, m4);
  VCMP_U64(15, v16, 2, 4, 6, 8, 10, 12, 14, 16, 2, 4, 6, 8, 10, 12, 14, 16);
#endif
}

void TEST_CASE6(void) {
  VSET(16, e8, m2);
  VLOAD_16(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e16, m4);
  VCLEAR(v16);
  VSET(16, e8, m2);
  asm volatile("vwaddu.wv v16, v4, v8, v0.t");
  VSET(16, e16, m4);
  VCMP_U16(16, v16, 0, 4, 0, 8, 0, 12, 0, 16, 0, 4, 0, 8, 0, 12, 0, 16);

  VSET(16, e16, m2);
  VLOAD_32(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_16(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e32, m4);
  VCLEAR(v16);
  VSET(16, e16, m2);
  asm volatile("vwaddu.wv v16, v4, v8, v0.t");
  VSET(16, e32, m4);
  VCMP_U32(17, v16, 0, 4, 0, 8, 0, 12, 0, 16, 0, 4, 0, 8, 0, 12, 0, 16);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_64(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_32(v8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e64, m4);
  VCLEAR(v16);
  VSET(16, e32, m2);
  asm volatile("vwaddu.wv v16, v4, v8, v0.t");
  VSET(16, e64, m4);
  VCMP_U64(18, v16, 0, 4, 0, 8, 0, 12, 0, 16, 0, 4, 0, 8, 0, 12, 0, 16);
#endif
}

void TEST_CASE7(void) {
  const uint32_t scalar = 5;

  VSET(16, e8, m2);
  VLOAD_16(v4, 1, -2, 3, -4, 5, -6, 7, -8, 9, -10, 11, -12, 13, -14, 15, -16);
  asm volatile("vwaddu.wx v16, v4, %[A]" ::[A] "r"(scalar));
  VSET(16, e16, m4);
  VCMP_U16(19, v16, 6, 3, 8, 1, 10, -1, 12, -3, 14, -5, 16, -7, 18, -9, 20, -11);

  VSET(16, e16, m2);
  VLOAD_32(v4, 1, -2, 3, -4, 5, -6, 7, -8, 9, -10, 11, -12, 13, -14, 15, -16);
  asm volatile("vwaddu.wx v16, v4, %[A]" ::[A] "r"(scalar));
  VSET(16, e32, m4);
  VCMP_U32(20, v16, 6, 3, 8, 1, 10, -1, 12, -3, 14, -5, 16, -7, 18, -9, 20, -11);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_64(v4, 1, -2, 3, -4, 5, -6, 7, -8, 9, -10, 11, -12, 13, -14, 15, -16);
  asm volatile("vwaddu.wx v16, v4, %[A]" ::[A] "r"(scalar));
  VSET(16, e64, m4);
  VCMP_U64(21, v16, 6, 3, 8, 1, 10, -1, 12, -3, 14, -5, 16, -7, 18, -9, 20, -11);
#endif
}

void TEST_CASE8(void) {
  const uint32_t scalar = 5;

  VSET(16, e8, m2);
  VLOAD_16(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e16, m4);
  VCLEAR(v16);
  VSET(16, e8, m2);
  asm volatile("vwaddu.wx v16, v4, %[A], v0.t" ::[A] "r"(scalar));
  VSET(16, e16, m4);
  VCMP_U16(22, v16, 0, 7, 0, 9, 0, 11, 0, 13, 0, 7, 0, 9, 0, 11, 0, 13);

  VSET(16, e16, m2);
  VLOAD_32(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e32, m4);
  VCLEAR(v16);
  VSET(16, e16, m2);
  asm volatile("vwaddu.wx v16, v4, %[A], v0.t" ::[A] "r"(scalar));
  VSET(16, e32, m4);
  VCMP_U32(23, v16, 0, 7, 0, 9, 0, 11, 0, 13, 0, 7, 0, 9, 0, 11, 0, 13);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_64(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e64, m4);
  VCLEAR(v16);
  VSET(16, e32, m2);
  asm volatile("vwaddu.wx v16, v4, %[A], v0.t" ::[A] "r"(scalar));
  VSET(16, e64, m4);
  VCMP_U64(24, v16, 0, 7, 0, 9, 0, 11, 0, 13, 0, 7, 0, 9, 0, 11, 0, 13);
#endif
}

void TEST_CASE9(void) {
  uint32_t vlenb = get_vlenb();
  uint32_t n     = 4 * vlenb;      // VLMAX for e8/m4
  uint32_t first = 7 * vlenb / 2;  // first EEW16 result element that lands in v15

  volatile uint8_t src[4 * vlenb] __attribute__((aligned(8)));
  for (uint32_t i = 0; i < n; i++)
    src[i] = (i < first) ? 0x11 : (uint8_t)(i - first + 5);

  VSET(vlenb / 2, e16, m1);
  asm volatile("vmv.v.i v15, -1" ::: "v15");

  VSET(n, e8, m4);
  asm volatile("vle8.v  v16, (%0)" :: "r"(src) : "v16", "v17", "v18", "v19", "memory");
  asm volatile("vmv.v.i v20, 0" ::: "v20", "v21", "v22", "v23");
  asm volatile("vwaddu.vv v8, v16, v20" ::: V8_GROUP);   // v8..v15 = zext(src)

  VSET(4, e16, m1);
  asm volatile("vslidedown.vi v4, v15, 0" ::: "v4");

  VCMP_U16(25, v4, 5, 6, 7, 8);
}

// .wv: vs2 is already 2*SEW wide and must be used as is (upper-half and
// sign bits set), only vs1 is extended (zero-extended). vs1 covers both sides of the
// sign boundary, so sign- and zero-extension give different results.
void TEST_CASE10(void) {
  VSET(16, e8, m2);
  VLOAD_16(v24, 0x1234, 0x8000, 0xffff, 0x7fff, 0x0100, 0x00ff, 0xff00, 0x8080,
           0x0001, 0xfffe, 0x4000, 0xc000, 0x00f0, 0x0f00, 0x5555, 0xaaaa);
  VLOAD_8(v8, 0x80, 0xff, 0x7f, 0x01, 0x80, 0xff, 0x01, 0x7f, 0xfe, 0x02, 0x81,
          0x40, 0xc0, 0x10, 0xaa, 0x55);
  asm volatile("vwaddu.wv v16, v24, v8");
  VSET(16, e16, m4);
  VCMP_U16(26, v16, 0x12b4, 0x80ff, 0x007e, 0x8000, 0x0180, 0x01fe, 0xff01,
           0x80ff, 0x00ff, 0x0000, 0x4081, 0xc040, 0x01b0, 0x0f10, 0x55ff,
           0xaaff);

  VSET(16, e16, m2);
  VLOAD_32(v24, 0x1234486e, 0x8000da5a, 0xffffa5a5, 0x7fff25a5, 0x01005b5a,
           0x00ff5aa5, 0xff00a55a, 0x8080dada, 0x00015a5b, 0xfffea5a4,
           0x40001a5a, 0xc0009a5a, 0x00f05aaa, 0x0f00555a, 0x55550f0f,
           0xaaaaf0f0);
  VLOAD_16(v8, 0x80bc, 0xffc3, 0x7f43, 0x013d, 0x80bc, 0xffc3, 0x013d, 0x7f43,
           0xfec2, 0x023e, 0x81bd, 0x407c, 0xc0fc, 0x102c, 0xaa96, 0x5569);
  asm volatile("vwaddu.wv v16, v24, v8");
  VSET(16, e32, m4);
  VCMP_U32(27, v16, 0x1234c92a, 0x8001da1d, 0x000024e8, 0x7fff26e2, 0x0100dc16,
           0x01005a68, 0xff00a697, 0x80815a1d, 0x0002591d, 0xfffea7e2,
           0x40009c17, 0xc000dad6, 0x00f11ba6, 0x0f006586, 0x5555b9a5,
           0xaaab4659);
#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_64(v24, 0x12341234486e1234, 0x80008000da5a8000, 0xffffffffa5a5ffff,
           0x7fff7fff25a57fff, 0x010001005b5a0100, 0x00ff00ff5aa500ff,
           0xff00ff00a55aff00, 0x80808080dada8080, 0x000100015a5b0001,
           0xfffefffea5a4fffe, 0x400040001a5a4000, 0xc000c0009a5ac000,
           0x00f000f05aaa00f0, 0x0f000f00555a0f00, 0x555555550f0f5555,
           0xaaaaaaaaf0f0aaaa);
  VLOAD_32(v8, 0x80bc8080, 0xffc3ffff, 0x7f437f7f, 0x013d0101, 0x80bc8080,
           0xffc3ffff, 0x013d0101, 0x7f437f7f, 0xfec2fefe, 0x023e0202,
           0x81bd8181, 0x407c4040, 0xc0fcc0c0, 0x102c1010, 0xaa96aaaa,
           0x55695555);
  asm volatile("vwaddu.wv v16, v24, v8");
  VSET(16, e64, m4);
  VCMP_U64(28, v16, 0x12341234c92a92b4, 0x80008001da1e7fff, 0x0000000024e97f7e,
           0x7fff7fff26e28100, 0x01000100dc168180, 0x00ff01005a6900fe,
           0xff00ff00a6980001, 0x808080815a1dffff, 0x00010002591dfeff,
           0xfffefffea7e30200, 0x400040009c17c181, 0xc000c000dad70040,
           0x00f000f11ba6c1b0, 0x0f000f0065861f10, 0x55555555b9a5ffff,
           0xaaaaaaab4659ffff);
#endif
}

// .wx: rs1 is truncated to SEW and then zero-extended. 0xabcdef80 is
// negative at every SEW, and its bits above SEW must be ignored.
void TEST_CASE11(void) {
  const uint32_t scalar = 0xabcdef80;

  VSET(16, e8, m2);
  VLOAD_16(v24, 0x1234, 0x8000, 0xffff, 0x7fff, 0x0100, 0x00ff, 0xff00, 0x8080,
           0x0001, 0xfffe, 0x4000, 0xc000, 0x00f0, 0x0f00, 0x5555, 0xaaaa);
  asm volatile("vwaddu.wx v16, v24, %[A]" ::[A] "r"(scalar));
  VSET(16, e16, m4);
  VCMP_U16(29, v16, 0x12b4, 0x8080, 0x007f, 0x807f, 0x0180, 0x017f, 0xff80,
           0x8100, 0x0081, 0x007e, 0x4080, 0xc080, 0x0170, 0x0f80, 0x55d5,
           0xab2a);

  VSET(16, e16, m2);
  VLOAD_32(v24, 0x1234486e, 0x8000da5a, 0xffffa5a5, 0x7fff25a5, 0x01005b5a,
           0x00ff5aa5, 0xff00a55a, 0x8080dada, 0x00015a5b, 0xfffea5a4,
           0x40001a5a, 0xc0009a5a, 0x00f05aaa, 0x0f00555a, 0x55550f0f,
           0xaaaaf0f0);
  asm volatile("vwaddu.wx v16, v24, %[A]" ::[A] "r"(scalar));
  VSET(16, e32, m4);
  VCMP_U32(30, v16, 0x123537ee, 0x8001c9da, 0x00009525, 0x80001525, 0x01014ada,
           0x01004a25, 0xff0194da, 0x8081ca5a, 0x000249db, 0xffff9524,
           0x400109da, 0xc00189da, 0x00f14a2a, 0x0f0144da, 0x5555fe8f,
           0xaaabe070);
#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_64(v24, 0x12341234486e1234, 0x80008000da5a8000, 0xffffffffa5a5ffff,
           0x7fff7fff25a57fff, 0x010001005b5a0100, 0x00ff00ff5aa500ff,
           0xff00ff00a55aff00, 0x80808080dada8080, 0x000100015a5b0001,
           0xfffefffea5a4fffe, 0x400040001a5a4000, 0xc000c0009a5ac000,
           0x00f000f05aaa00f0, 0x0f000f00555a0f00, 0x555555550f0f5555,
           0xaaaaaaaaf0f0aaaa);
  asm volatile("vwaddu.wx v16, v24, %[A]" ::[A] "r"(scalar));
  VSET(16, e64, m4);
  VCMP_U64(31, v16, 0x12341234f43c01b4, 0x8000800186286f80, 0x000000005173ef7f,
           0x7fff7fffd1736f7f, 0x010001010727f080, 0x00ff01000672f07f,
           0xff00ff015128ee80, 0x8080808186a87000, 0x000100020628ef81,
           0xfffeffff5172ef7e, 0x40004000c6282f80, 0xc000c0014628af80,
           0x00f000f10677f070, 0x0f000f010127fe80, 0x55555555badd44d5,
           0xaaaaaaab9cbe9a2a);
#endif
}

// vl = 40 at e8: the 80-byte wide vs2 and vd span three VRF words, the
// narrow vs1 two. Tail elements 40..47 must keep the sentinel. The result
// is stored to a local buffer, since VCMP holds at most 32 elements.
void TEST_CASE12(void) {
  uint16_t *res = (uint16_t *)snrt_l1alloc(48 * sizeof(uint16_t));
  VSET(48, e16, m4);
  VLOAD_16(v16, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef,
           0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef,
           0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef,
           0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef,
           0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef,
           0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef);
  VSET(40, e8, m2);
  VLOAD_16(v24, 0x9311, 0xb058, 0xcd9f, 0xeae6, 0x072d, 0x2474, 0x41bb, 0x5e02,
           0x7b49, 0x9890, 0xb5d7, 0xd21e, 0xef65, 0x0cac, 0x29f3, 0x463a,
           0x6381, 0x80c8, 0x9d0f, 0xba56, 0xd79d, 0xf4e4, 0x112b, 0x2e72,
           0x4bb9, 0x6800, 0x8547, 0xa28e, 0xbfd5, 0xdc1c, 0xf963, 0x16aa,
           0x33f1, 0x5038, 0x6d7f, 0x8ac6, 0xa70d, 0xc454, 0xe19b, 0xfee2);
  VLOAD_8(v8, 0x8b, 0xc0, 0xf5, 0x2a, 0x5f, 0x94, 0xc9, 0xfe, 0x33, 0x68, 0x9d,
          0xd2, 0x07, 0x3c, 0x71, 0xa6, 0xdb, 0x10, 0x45, 0x7a, 0xaf, 0xe4,
          0x19, 0x4e, 0x83, 0xb8, 0xed, 0x22, 0x57, 0x8c, 0xc1, 0xf6, 0x2b,
          0x60, 0x95, 0xca, 0xff, 0x34, 0x69, 0x9e);
  asm volatile("vwaddu.wv v16, v24, v8");
  VSET(48, e16, m4);
  asm volatile("vse16.v v16, (%0)" ::"r"(res) : "memory");
  VVCMP_U16(32, res, 0x939c, 0xb118, 0xce94, 0xeb10, 0x078c, 0x2508, 0x4284,
            0x5f00, 0x7b7c, 0x98f8, 0xb674, 0xd2f0, 0xef6c, 0x0ce8, 0x2a64,
            0x46e0, 0x645c, 0x80d8, 0x9d54, 0xbad0, 0xd84c, 0xf5c8, 0x1144,
            0x2ec0, 0x4c3c, 0x68b8, 0x8634, 0xa2b0, 0xc02c, 0xdca8, 0xfa24,
            0x17a0, 0x341c, 0x5098, 0x6e14, 0x8b90, 0xa80c, 0xc488, 0xe204,
            0xff80, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef,
            0xbeef);
}

// Masked .wx with the same layout: the e16 write enables come from five
// mask bytes across two destination words. Masked-off and tail elements
// keep the sentinel.
void TEST_CASE13(void) {
  const uint32_t scalar = 0xffffff83;
  uint16_t *res = (uint16_t *)snrt_l1alloc(48 * sizeof(uint16_t));
  VSET(48, e16, m4);
  VLOAD_16(v16, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef,
           0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef,
           0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef,
           0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef,
           0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef,
           0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef);
  VSET(40, e8, m2);
  VLOAD_16(v24, 0x9311, 0xb058, 0xcd9f, 0xeae6, 0x072d, 0x2474, 0x41bb, 0x5e02,
           0x7b49, 0x9890, 0xb5d7, 0xd21e, 0xef65, 0x0cac, 0x29f3, 0x463a,
           0x6381, 0x80c8, 0x9d0f, 0xba56, 0xd79d, 0xf4e4, 0x112b, 0x2e72,
           0x4bb9, 0x6800, 0x8547, 0xa28e, 0xbfd5, 0xdc1c, 0xf963, 0x16aa,
           0x33f1, 0x5038, 0x6d7f, 0x8ac6, 0xa70d, 0xc454, 0xe19b, 0xfee2);
  VLOAD_8(v0, 0x0f, 0xaa, 0x55, 0xf0, 0x3c);
  asm volatile("vwaddu.wx v16, v24, %[A], v0.t" ::[A] "r"(scalar));
  VSET(48, e16, m4);
  asm volatile("vse16.v v16, (%0)" ::"r"(res) : "memory");
  VVCMP_U16(33, res, 0x9394, 0xb0db, 0xce22, 0xeb69, 0xbeef, 0xbeef, 0xbeef,
            0xbeef, 0xbeef, 0x9913, 0xbeef, 0xd2a1, 0xbeef, 0x0d2f, 0xbeef,
            0x46bd, 0x6404, 0xbeef, 0x9d92, 0xbeef, 0xd820, 0xbeef, 0x11ae,
            0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xc058, 0xdc9f, 0xf9e6,
            0x172d, 0xbeef, 0xbeef, 0x6e02, 0x8b49, 0xa790, 0xc4d7, 0xbeef,
            0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef,
            0xbeef);
}

// vd == vs2 (same EEW, so the overlap is legal): each wide word is read
// before it is overwritten.
void TEST_CASE14(void) {
  VSET(16, e16, m2);
  VLOAD_32(v16, 0x1234486e, 0x8000da5a, 0xffffa5a5, 0x7fff25a5, 0x01005b5a,
           0x00ff5aa5, 0xff00a55a, 0x8080dada, 0x00015a5b, 0xfffea5a4,
           0x40001a5a, 0xc0009a5a, 0x00f05aaa, 0x0f00555a, 0x55550f0f,
           0xaaaaf0f0);
  VLOAD_16(v8, 0x80bc, 0xffc3, 0x7f43, 0x013d, 0x80bc, 0xffc3, 0x013d, 0x7f43,
           0xfec2, 0x023e, 0x81bd, 0x407c, 0xc0fc, 0x102c, 0xaa96, 0x5569);
  asm volatile("vwaddu.wv v16, v16, v8");
  VSET(16, e32, m4);
  VCMP_U32(34, v16, 0x1234c92a, 0x8001da1d, 0x000024e8, 0x7fff26e2, 0x0100dc16,
           0x01005a68, 0xff00a697, 0x80815a1d, 0x0002591d, 0xfffea7e2,
           0x40009c17, 0xc000dad6, 0x00f11ba6, 0x0f006586, 0x5555b9a5,
           0xaaab4659);
}

int main(void) {
  INIT_CHECK();
  enable_vec();

  // SKIP 2,4: masking not supported
  TEST_CASE1();
  TEST_CASE2();
  TEST_CASE3();
  TEST_CASE4();
  TEST_CASE9();
  TEST_CASE5();
  TEST_CASE6();
  TEST_CASE7();
  TEST_CASE8();
  TEST_CASE10();
  TEST_CASE11();
  TEST_CASE12();
  TEST_CASE13();
  TEST_CASE14();

  EXIT_CHECK();
}
