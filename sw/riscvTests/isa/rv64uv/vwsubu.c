// Copyright 2021 ETH Zurich and University of Bologna.
// Solderpad Hardware License, Version 0.51, see LICENSE for details.
// SPDX-License-Identifier: SHL-0.51
//
// Author: Matheus Cavalcante <matheusd@iis.ee.ethz.ch>
//         Basile Bougenot <bbougenot@student.ethz.ch>

#include "vector_macros.h"

void TEST_CASE1(void) {
  VSET(16, e8, m2);
  VLOAD_8(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v8, 8, 7, 6, 5, 4, 3, 2, 1, 8, 7, 6, 5, 4, 3, 2, 1);
  asm volatile("vwsubu.vv v12, v4, v8");
  VSET(16, e16, m4);
  VCMP_U16(1, v12, -7, -5, -3, -1, 1, 3, 5, 7, -7, -5, -3, -1, 1, 3, 5, 7);

  VSET(16, e16, m2);
  VLOAD_16(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_16(v8, 8, 7, 6, 5, 4, 3, 2, 1, 8, 7, 6, 5, 4, 3, 2, 1);
  asm volatile("vwsubu.vv v12, v4, v8");
  VSET(16, e32, m4);
  VCMP_U32(2, v12, -7, -5, -3, -1, 1, 3, 5, 7, -7, -5, -3, -1, 1, 3, 5, 7);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_32(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_32(v8, 8, 7, 6, 5, 4, 3, 2, 1, 8, 7, 6, 5, 4, 3, 2, 1);
  asm volatile("vwsubu.vv v12, v4, v8");
  VSET(16, e64, m4);
  VCMP_U64(3, v12, -7, -5, -3, -1, 1, 3, 5, 7, -7, -5, -3, -1, 1, 3, 5, 7);
#endif
}

void TEST_CASE2(void) {
  VSET(16, e8, m2);
  VLOAD_8(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v8, 8, 7, 6, 5, 4, 3, 2, 1, 8, 7, 6, 5, 4, 3, 2, 1);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e16, m4);
  VCLEAR(v16);
  VSET(16, e8, m2);
  asm volatile("vwsubu.vv v16, v4, v8, v0.t");
  VSET(16, e16, m4);
  VCMP_U16(4, v16, 0, -5, 0, -1, 0, 3, 0, 7, 0, -5, 0, -1, 0, 3, 0, 7);

  VSET(16, e16, m2);
  VLOAD_16(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_16(v8, 8, 7, 6, 5, 4, 3, 2, 1, 8, 7, 6, 5, 4, 3, 2, 1);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e32, m4);
  VCLEAR(v16);
  VSET(16, e16, m2);
  asm volatile("vwsubu.vv v16, v4, v8, v0.t");
  VSET(16, e32, m4);
  VCMP_U32(5, v16, 0, -5, 0, -1, 0, 3, 0, 7, 0, -5, 0, -1, 0, 3, 0, 7);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_32(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_32(v8, 8, 7, 6, 5, 4, 3, 2, 1, 8, 7, 6, 5, 4, 3, 2, 1);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e64, m4);
  VCLEAR(v16);
  VSET(16, e32, m2);
  asm volatile("vwsubu.vv v16, v4, v8, v0.t");
  VSET(16, e64, m4);
  VCMP_U64(6, v16, 0, -5, 0, -1, 0, 3, 0, 7, 0, -5, 0, -1, 0, 3, 0, 7);
#endif
}

void TEST_CASE3(void) {
  const uint32_t scalar = 5;

  VSET(16, e8, m2);
  VLOAD_8(v4, 1, -2, 3, -4, 5, -6, 7, -8, 9, -10, 11, -12, 13, -14, 15, -16);
  asm volatile("vwsubu.vx v12, v4, %[A]" ::[A] "r"(scalar));
  VSET(16, e16, m4);
  VCMP_U16(7, v12, -4, 249, -2, 247, 0, 245, 2, 243, 4, 241, 6, 239, 8, 237, 10,
           235);

  VSET(16, e16, m2);
  VLOAD_16(v4, 1, -2, 3, -4, 5, -6, 7, -8, 9, -10, 11, -12, 13, -14, 15, -16);
  asm volatile("vwsubu.vx v12, v4, %[A]" ::[A] "r"(scalar));
  VSET(16, e32, m4);
  VCMP_U32(8, v12, -4, 65529, -2, 65527, 0, 65525, 2, 65523, 4, 65521, 6, 65519,
           8, 65517, 10, 65515);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_32(v4, 1, -2, 3, -4, 5, -6, 7, -8, 9, -10, 11, -12, 13, -14, 15, -16);
  asm volatile("vwsubu.vx v12, v4, %[A]" ::[A] "r"(scalar));
  VSET(16, e64, m4);
  VCMP_U64(9, v12, -4, 4294967289, -2, 4294967287, 0, 4294967285, 2, 4294967283,
           4, 4294967281, 6, 4294967279, 8, 4294967277, 10, 4294967275);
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
  asm volatile("vwsubu.vx v16, v4, %[A], v0.t" ::[A] "r"(scalar));
  VSET(16, e16, m4);
  VCMP_U16(10, v16, 0, -3, 0, -1, 0, 1, 0, 3, 0, -3, 0, -1, 0, 1, 0, 3);

  VSET(16, e16, m2);
  VLOAD_16(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e32, m4);
  VCLEAR(v16);
  VSET(16, e16, m2);
  asm volatile("vwsubu.vx v16, v4, %[A], v0.t" ::[A] "r"(scalar));
  VSET(16, e32, m4);
  VCMP_U32(11, v16, 0, -3, 0, -1, 0, 1, 0, 3, 0, -3, 0, -1, 0, 1, 0, 3);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_32(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e64, m4);
  VCLEAR(v16);
  VSET(16, e32, m2);
  asm volatile("vwsubu.vx v16, v4, %[A], v0.t" ::[A] "r"(scalar));
  VSET(16, e64, m4);
  VCMP_U64(12, v16, 0, -3, 0, -1, 0, 1, 0, 3, 0, -3, 0, -1, 0, 1, 0, 3);
#endif
}

void TEST_CASE5(void) {
  VSET(16, e8, m2);
  VLOAD_16(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v8, 8, 7, 6, 5, 4, 3, 2, 1, 8, 7, 6, 5, 4, 3, 2, 1);
  asm volatile("vwsubu.wv v16, v4, v8");
  VSET(16, e16, m4);
  VCMP_U16(13, v16, -7, -5, -3, -1, 1, 3, 5, 7, -7, -5, -3, -1, 1, 3, 5, 7);

  VSET(16, e16, m2);
  VLOAD_32(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_16(v8, 8, 7, 6, 5, 4, 3, 2, 1, 8, 7, 6, 5, 4, 3, 2, 1);
  asm volatile("vwsubu.wv v16, v4, v8");
  VSET(16, e32, m4);
  VCMP_U32(14, v16, -7, -5, -3, -1, 1, 3, 5, 7, -7, -5, -3, -1, 1, 3, 5, 7);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_64(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_32(v8, 8, 7, 6, 5, 4, 3, 2, 1, 8, 7, 6, 5, 4, 3, 2, 1);
  asm volatile("vwsubu.wv v16, v4, v8");
  VSET(16, e64, m4);
  VCMP_U64(15, v16, -7, -5, -3, -1, 1, 3, 5, 7, -7, -5, -3, -1, 1, 3, 5, 7);
#endif
}

void TEST_CASE6(void) {
  VSET(16, e8, m2);
  VLOAD_16(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v8, 8, 7, 6, 5, 4, 3, 2, 1, 8, 7, 6, 5, 4, 3, 2, 1);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e16, m4);
  VCLEAR(v16);
  VSET(16, e8, m2);
  asm volatile("vwsubu.wv v16, v4, v8, v0.t");
  VSET(16, e16, m4);
  VCMP_U16(16, v16, 0, -5, 0, -1, 0, 3, 0, 7, 0, -5, 0, -1, 0, 3, 0, 7);

  VSET(16, e16, m2);
  VLOAD_32(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_16(v8, 8, 7, 6, 5, 4, 3, 2, 1, 8, 7, 6, 5, 4, 3, 2, 1);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e32, m4);
  VCLEAR(v16);
  VSET(16, e16, m2);
  asm volatile("vwsubu.wv v16, v4, v8, v0.t");
  VSET(16, e32, m4);
  VCMP_U32(17, v16, 0, -5, 0, -1, 0, 3, 0, 7, 0, -5, 0, -1, 0, 3, 0, 7);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_64(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_32(v8, 8, 7, 6, 5, 4, 3, 2, 1, 8, 7, 6, 5, 4, 3, 2, 1);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e64, m4);
  VCLEAR(v16);
  VSET(16, e32, m2);
  asm volatile("vwsubu.wv v16, v4, v8, v0.t");
  VSET(16, e64, m4);
  VCMP_U64(18, v16, 0, -5, 0, -1, 0, 3, 0, 7, 0, -5, 0, -1, 0, 3, 0, 7);
#endif
}

void TEST_CASE7(void) {
  const uint32_t scalar = 5;

  VSET(16, e8, m2);
  VLOAD_16(v4, 1, -2, 3, -4, 5, -6, 7, -8, 9, -10, 11, -12, 13, -14, 15, -16);
  asm volatile("vwsubu.wx v16, v4, %[A]" ::[A] "r"(scalar));
  VSET(16, e16, m4);
  VCMP_U16(19, v16, -4, -7, -2, -9, 0, -11, 2, -13, 4, -15, 6, -17, 8, -19, 10,
           -21);

  VSET(16, e16, m2);
  VLOAD_32(v4, 1, -2, 3, -4, 5, -6, 7, -8, 9, -10, 11, -12, 13, -14, 15, -16);
  asm volatile("vwsubu.wx v16, v4, %[A]" ::[A] "r"(scalar));
  VSET(16, e32, m4);
  VCMP_U32(20, v16, -4, -7, -2, -9, 0, -11, 2, -13, 4, -15, 6, -17, 8, -19, 10,
           -21);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_64(v4, 1, -2, 3, -4, 5, -6, 7, -8, 9, -10, 11, -12, 13, -14, 15, -16);
  asm volatile("vwsubu.wx v16, v4, %[A]" ::[A] "r"(scalar));
  VSET(16, e64, m4);
  VCMP_U64(21, v16, -4, -7, -2, -9, 0, -11, 2, -13, 4, -15, 6, -17, 8, -19, 10,
           -21);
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
  asm volatile("vwsubu.wx v16, v4, %[A], v0.t" ::[A] "r"(scalar));
  VSET(16, e16, m4);
  VCMP_U16(22, v16, 0, -3, 0, -1, 0, 1, 0, 3, 0, -3, 0, -1, 0, 1, 0, 3);

  VSET(16, e16, m2);
  VLOAD_32(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e32, m4);
  VCLEAR(v16);
  VSET(16, e16, m2);
  asm volatile("vwsubu.wx v16, v4, %[A], v0.t" ::[A] "r"(scalar));
  VSET(16, e32, m4);
  VCMP_U32(23, v16, 0, -3, 0, -1, 0, 1, 0, 3, 0, -3, 0, -1, 0, 1, 0, 3);

#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_64(v4, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VSET(16, e64, m4);
  VCLEAR(v16);
  VSET(16, e32, m2);
  asm volatile("vwsubu.wx v16, v4, %[A], v0.t" ::[A] "r"(scalar));
  VSET(16, e64, m4);
  VCMP_U64(24, v16, 0, -3, 0, -1, 0, 1, 0, 3, 0, -3, 0, -1, 0, 1, 0, 3);
#endif
}

// .wv: vs2 is already 2*SEW wide and must be used as is (upper-half and
// sign bits set), only vs1 is extended (zero-extended). vs1 covers both sides of the
// sign boundary, so sign- and zero-extension give different results.
void TEST_CASE9(void) {
  VSET(16, e8, m2);
  VLOAD_16(v24, 0x1234, 0x8000, 0xffff, 0x7fff, 0x0100, 0x00ff, 0xff00, 0x8080,
           0x0001, 0xfffe, 0x4000, 0xc000, 0x00f0, 0x0f00, 0x5555, 0xaaaa);
  VLOAD_8(v8, 0x80, 0xff, 0x7f, 0x01, 0x80, 0xff, 0x01, 0x7f, 0xfe, 0x02, 0x81,
          0x40, 0xc0, 0x10, 0xaa, 0x55);
  asm volatile("vwsubu.wv v16, v24, v8");
  VSET(16, e16, m4);
  VCMP_U16(25, v16, 0x11b4, 0x7f01, 0xff80, 0x7ffe, 0x0080, 0x0000, 0xfeff,
           0x8001, 0xff03, 0xfffc, 0x3f7f, 0xbfc0, 0x0030, 0x0ef0, 0x54ab,
           0xaa55);

  VSET(16, e16, m2);
  VLOAD_32(v24, 0x1234486e, 0x8000da5a, 0xffffa5a5, 0x7fff25a5, 0x01005b5a,
           0x00ff5aa5, 0xff00a55a, 0x8080dada, 0x00015a5b, 0xfffea5a4,
           0x40001a5a, 0xc0009a5a, 0x00f05aaa, 0x0f00555a, 0x55550f0f,
           0xaaaaf0f0);
  VLOAD_16(v8, 0x80bc, 0xffc3, 0x7f43, 0x013d, 0x80bc, 0xffc3, 0x013d, 0x7f43,
           0xfec2, 0x023e, 0x81bd, 0x407c, 0xc0fc, 0x102c, 0xaa96, 0x5569);
  asm volatile("vwsubu.wv v16, v24, v8");
  VSET(16, e32, m4);
  VCMP_U32(26, v16, 0x1233c7b2, 0x7fffda97, 0xffff2662, 0x7fff2468, 0x00ffda9e,
           0x00fe5ae2, 0xff00a41d, 0x80805b97, 0x00005b99, 0xfffea366,
           0x3fff989d, 0xc00059de, 0x00ef99ae, 0x0f00452e, 0x55546479,
           0xaaaa9b87);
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
  asm volatile("vwsubu.wv v16, v24, v8");
  VSET(16, e64, m4);
  VCMP_U64(27, v16, 0x12341233c7b191b4, 0x80007fffda968001, 0xffffffff26628080,
           0x7fff7fff24687efe, 0x010000ffda9d8080, 0x00ff00fe5ae10100,
           0xff00ff00a41dfdff, 0x808080805b970101, 0x000100005b980103,
           0xfffefffea366fdfc, 0x40003fff989cbe7f, 0xc000c00059de7fc0,
           0x00f000ef99ad4030, 0x0f000f00452dfef0, 0x555555546478aaab,
           0xaaaaaaaa9b875555);
#endif
}

// .wx: rs1 is truncated to SEW and then zero-extended. 0xabcdef80 is
// negative at every SEW, and its bits above SEW must be ignored.
void TEST_CASE10(void) {
  const uint32_t scalar = 0xabcdef80;

  VSET(16, e8, m2);
  VLOAD_16(v24, 0x1234, 0x8000, 0xffff, 0x7fff, 0x0100, 0x00ff, 0xff00, 0x8080,
           0x0001, 0xfffe, 0x4000, 0xc000, 0x00f0, 0x0f00, 0x5555, 0xaaaa);
  asm volatile("vwsubu.wx v16, v24, %[A]" ::[A] "r"(scalar));
  VSET(16, e16, m4);
  VCMP_U16(28, v16, 0x11b4, 0x7f80, 0xff7f, 0x7f7f, 0x0080, 0x007f, 0xfe80,
           0x8000, 0xff81, 0xff7e, 0x3f80, 0xbf80, 0x0070, 0x0e80, 0x54d5,
           0xaa2a);

  VSET(16, e16, m2);
  VLOAD_32(v24, 0x1234486e, 0x8000da5a, 0xffffa5a5, 0x7fff25a5, 0x01005b5a,
           0x00ff5aa5, 0xff00a55a, 0x8080dada, 0x00015a5b, 0xfffea5a4,
           0x40001a5a, 0xc0009a5a, 0x00f05aaa, 0x0f00555a, 0x55550f0f,
           0xaaaaf0f0);
  asm volatile("vwsubu.wx v16, v24, %[A]" ::[A] "r"(scalar));
  VSET(16, e32, m4);
  VCMP_U32(29, v16, 0x123358ee, 0x7fffeada, 0xfffeb625, 0x7ffe3625, 0x00ff6bda,
           0x00fe6b25, 0xfeffb5da, 0x807feb5a, 0x00006adb, 0xfffdb624,
           0x3fff2ada, 0xbfffaada, 0x00ef6b2a, 0x0eff65da, 0x55541f8f,
           0xaaaa0170);
#if ELEN == 64
  VSET(16, e32, m2);
  VLOAD_64(v24, 0x12341234486e1234, 0x80008000da5a8000, 0xffffffffa5a5ffff,
           0x7fff7fff25a57fff, 0x010001005b5a0100, 0x00ff00ff5aa500ff,
           0xff00ff00a55aff00, 0x80808080dada8080, 0x000100015a5b0001,
           0xfffefffea5a4fffe, 0x400040001a5a4000, 0xc000c0009a5ac000,
           0x00f000f05aaa00f0, 0x0f000f00555a0f00, 0x555555550f0f5555,
           0xaaaaaaaaf0f0aaaa);
  asm volatile("vwsubu.wx v16, v24, %[A]" ::[A] "r"(scalar));
  VSET(16, e64, m4);
  VCMP_U64(30, v16, 0x123412339ca022b4, 0x800080002e8c9080, 0xfffffffef9d8107f,
           0x7fff7ffe79d7907f, 0x010000ffaf8c1180, 0x00ff00feaed7117f,
           0xff00fefff98d0f80, 0x808080802f0c9100, 0x00010000ae8d1081,
           0xfffefffdf9d7107e, 0x40003fff6e8c5080, 0xc000bfffee8cd080,
           0x00f000efaedc1170, 0x0f000effa98c1f80, 0x55555554634165d5,
           0xaaaaaaaa4522bb2a);
#endif
}

// vl = 40 at e8: the 80-byte wide vs2 and vd span three VRF words, the
// narrow vs1 two. Tail elements 40..47 must keep the sentinel. The result
// is stored to a local buffer, since VCMP holds at most 32 elements.
void TEST_CASE11(void) {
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
  asm volatile("vwsubu.wv v16, v24, v8");
  VSET(48, e16, m4);
  asm volatile("vse16.v v16, (%0)" ::"r"(res) : "memory");
  VVCMP_U16(31, res, 0x9286, 0xaf98, 0xccaa, 0xeabc, 0x06ce, 0x23e0, 0x40f2,
            0x5d04, 0x7b16, 0x9828, 0xb53a, 0xd14c, 0xef5e, 0x0c70, 0x2982,
            0x4594, 0x62a6, 0x80b8, 0x9cca, 0xb9dc, 0xd6ee, 0xf400, 0x1112,
            0x2e24, 0x4b36, 0x6748, 0x845a, 0xa26c, 0xbf7e, 0xdb90, 0xf8a2,
            0x15b4, 0x33c6, 0x4fd8, 0x6cea, 0x89fc, 0xa60e, 0xc420, 0xe132,
            0xfe44, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef,
            0xbeef);
}

// Masked .wx with the same layout: the e16 write enables come from five
// mask bytes across two destination words. Masked-off and tail elements
// keep the sentinel.
void TEST_CASE12(void) {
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
  asm volatile("vwsubu.wx v16, v24, %[A], v0.t" ::[A] "r"(scalar));
  VSET(48, e16, m4);
  asm volatile("vse16.v v16, (%0)" ::"r"(res) : "memory");
  VVCMP_U16(32, res, 0x928e, 0xafd5, 0xcd1c, 0xea63, 0xbeef, 0xbeef, 0xbeef,
            0xbeef, 0xbeef, 0x980d, 0xbeef, 0xd19b, 0xbeef, 0x0c29, 0xbeef,
            0x45b7, 0x62fe, 0xbeef, 0x9c8c, 0xbeef, 0xd71a, 0xbeef, 0x10a8,
            0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbf52, 0xdb99, 0xf8e0,
            0x1627, 0xbeef, 0xbeef, 0x6cfc, 0x8a43, 0xa68a, 0xc3d1, 0xbeef,
            0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef, 0xbeef,
            0xbeef);
}

// vd == vs2 (same EEW, so the overlap is legal): each wide word is read
// before it is overwritten.
void TEST_CASE13(void) {
  VSET(16, e16, m2);
  VLOAD_32(v16, 0x1234486e, 0x8000da5a, 0xffffa5a5, 0x7fff25a5, 0x01005b5a,
           0x00ff5aa5, 0xff00a55a, 0x8080dada, 0x00015a5b, 0xfffea5a4,
           0x40001a5a, 0xc0009a5a, 0x00f05aaa, 0x0f00555a, 0x55550f0f,
           0xaaaaf0f0);
  VLOAD_16(v8, 0x80bc, 0xffc3, 0x7f43, 0x013d, 0x80bc, 0xffc3, 0x013d, 0x7f43,
           0xfec2, 0x023e, 0x81bd, 0x407c, 0xc0fc, 0x102c, 0xaa96, 0x5569);
  asm volatile("vwsubu.wv v16, v16, v8");
  VSET(16, e32, m4);
  VCMP_U32(33, v16, 0x1233c7b2, 0x7fffda97, 0xffff2662, 0x7fff2468, 0x00ffda9e,
           0x00fe5ae2, 0xff00a41d, 0x80805b97, 0x00005b99, 0xfffea366,
           0x3fff989d, 0xc00059de, 0x00ef99ae, 0x0f00452e, 0x55546479,
           0xaaaa9b87);
}

int main(void) {
  INIT_CHECK();
  enable_vec();

  // SKIP 2,4: masking not supported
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

  EXIT_CHECK();
}
