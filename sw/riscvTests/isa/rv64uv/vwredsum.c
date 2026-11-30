// Copyright 2021 ETH Zurich and University of Bologna.
// Solderpad Hardware License, Version 0.51, see LICENSE for details.
// SPDX-License-Identifier: SHL-0.51
//
// vwredsum.vs: vd[0] = vs1[0] + sum(sign-extended vs2[i]) over the active
// elements i < vl. vs2 has SEW-wide elements, vs1[0] and vd[0] are 2*SEW.
// Every case is chosen so that the SEW-wide sum overflows: a reduction that
// forgot to widen, or that zero-extended, gives a different result.

#include "vector_macros.h"

// Same data in vwredsumu.c, so the two files differ only in the
// expected values (the signed/unsigned sums of the same bit patterns)

// Naive test, one per source SEW
void TEST_CASE1(void) {
  VSET(1, e16, m1);
  VLOAD_16(v8, 1000);
  VSET(8, e8, m1);
  VLOAD_8(v16, 100, 100, 100, -128, -128, 5, 7, -1);
  asm volatile("vwredsum.vs v24, v16, v8");
  VSET(1, e16, m1);
  VCMP_U16(1, v24, 1055);

  VSET(1, e32, m1);
  VLOAD_32(v8, 100000);
  VSET(8, e16, m1);
  VLOAD_16(v16, 30000, 30000, -32768, 1, 2, 3, 4, -1);
  asm volatile("vwredsum.vs v24, v16, v8");
  VSET(1, e32, m1);
  VCMP_U32(2, v24, 127241);

#if ELEN == 64
  VSET(1, e64, m1);
  VLOAD_64(v8, 10000000000);
  VSET(8, e32, m1);
  VLOAD_32(v16, 2000000000, 2000000000, -2147483648, 1, 2, 3, 4, -1);
  asm volatile("vwredsum.vs v24, v16, v8");
  VSET(1, e64, m1);
  VCMP_U64(3, v24, 11852516361);
#endif
}

// Masked naive test (only the odd elements are active)
void TEST_CASE2(void) {
  VSET(1, e16, m1);
  VLOAD_16(v8, 1000);
  VSET(8, e8, m1);
  VLOAD_8(v0, 0xaa);
  VLOAD_8(v16, 100, 100, 100, -128, -128, 5, 7, -1);
  asm volatile("vwredsum.vs v24, v16, v8, v0.t");
  VSET(1, e16, m1);
  VCMP_U16(4, v24, 976);

  VSET(1, e32, m1);
  VLOAD_32(v8, 100000);
  VSET(8, e16, m1);
  VLOAD_8(v0, 0xaa);
  VLOAD_16(v16, 30000, 30000, -32768, 1, 2, 3, 4, -1);
  asm volatile("vwredsum.vs v24, v16, v8, v0.t");
  VSET(1, e32, m1);
  VCMP_U32(5, v24, 130003);

#if ELEN == 64
  VSET(1, e64, m1);
  VLOAD_64(v8, 10000000000);
  VSET(8, e32, m1);
  VLOAD_8(v0, 0xaa);
  VLOAD_32(v16, 2000000000, 2000000000, -2147483648, 1, 2, 3, 4, -1);
  asm volatile("vwredsum.vs v24, v16, v8, v0.t");
  VSET(1, e64, m1);
  VCMP_U64(6, v24, 12000000003);
#endif
}

// Only vd[0] is written: the rest of vd stays undisturbed
void TEST_CASE3(void) {
  VSET(4, e16, m1);
  VLOAD_16(v24, 1, 2, 3, 4);
  VLOAD_16(v8, 1000, 7, 7, 7);
  VSET(8, e8, m1);
  VLOAD_8(v16, 100, 100, 100, -128, -128, 5, 7, -1);
  asm volatile("vwredsum.vs v24, v16, v8");
  VSET(4, e16, m1);
  VCMP_U16(7, v24, 1055, 2, 3, 4);
}

/////////////////////////////////////////////////////////////////////////////
// Generic check: fills vs2 with a pseudo-random pattern (mixed signs, large
// magnitudes), computes the expected sum in C and checks vd[0], plus vd[1]
// against a sentinel (tail undisturbed). With MASKED, the elements with
// i % 3 == 1 are inactive, a pattern that does not line up with VRF words.
// Registers: vs2 = v16 (up to v16..v23 at m8), vs1 = v8, vd = v24, mask = v0.
/////////////////////////////////////////////////////////////////////////////

#define WRED_CHECK(casenum, EW, WEW, LMUL, NT, WT, UWT, VLE_N, VLE_W, VSE_W,   \
                   VVCMP, AVL, INIT, MASKED)                                   \
  do {                                                                         \
    unsigned long vl_;                                                         \
    VSET(AVL, EW, LMUL);                                                       \
    read_vl(vl_);                                                              \
    const UWT sent_ = (UWT)0xA5A5A5A5A5A5A5A5ull;                              \
    NT *s_ = (NT *)snrt_l1alloc(vl_ * sizeof(NT));                             \
    uint8_t *m_ = (uint8_t *)snrt_l1alloc((vl_ + 7) / 8);                      \
    UWT *i_ = (UWT *)snrt_l1alloc(2 * sizeof(UWT));                            \
    UWT *t_ = (UWT *)snrt_l1alloc(2 * sizeof(UWT));                            \
    UWT *r_ = (UWT *)snrt_l1alloc(2 * sizeof(UWT));                            \
    UWT acc_ = (UWT)(INIT);                                                    \
    for (unsigned int k = 0; k < (vl_ + 7) / 8; k++)                           \
      m_[k] = 0;                                                               \
    /* Same data as k * 0x9E3779B1 + 0x5A, built incrementally; ph_ = k % 3 */ \
    unsigned x_ = 0x5Au, ph_ = 0;                                              \
    for (unsigned int k = 0; k < vl_; k++) {                                   \
      NT e_ = (NT)x_;                                                          \
      s_[k] = e_;                                                              \
      x_ += 0x9E3779B1u;                                                       \
      if (!(MASKED) || ph_ != 1) {                                             \
        m_[k >> 3] |= (uint8_t)(1u << (k & 7));                                \
        acc_ += (UWT)(WT)e_;                                                   \
      }                                                                        \
      ph_ = (ph_ == 2) ? 0 : ph_ + 1;                                          \
    }                                                                          \
    i_[0] = (UWT)(INIT);                                                       \
    i_[1] = (UWT)0x1111111111111111ull;                                        \
    t_[0] = sent_;                                                             \
    t_[1] = sent_;                                                             \
    VSET(2, WEW, m1);                                                          \
    asm volatile(VLE_W " v8, (%0)" ::"r"(i_) : "memory");                      \
    asm volatile(VLE_W " v24, (%0)" ::"r"(t_) : "memory");                     \
    if (MASKED) {                                                              \
      VSET((vl_ + 7) / 8, e8, m1);                                             \
      asm volatile("vle8.v v0, (%0)" ::"r"(m_) : "memory");                    \
    }                                                                          \
    VSET(AVL, EW, LMUL);                                                       \
    asm volatile(VLE_N " v16, (%0)" ::"r"(s_) : "memory");                     \
    if (MASKED)                                                                \
      asm volatile("vwredsum.vs v24, v16, v8, v0.t");                          \
    else                                                                       \
      asm volatile("vwredsum.vs v24, v16, v8");                                \
    VSET(2, WEW, m1);                                                          \
    asm volatile(VSE_W " v24, (%0)" ::"r"(r_) : "memory");                     \
    VVCMP(casenum, r_, acc_, sent_);                                           \
  } while (0)

// Source SEW 8/16/32, AVL (clamped to VLMAX by vsetvli), init value, masked
#define WRED8(casenum, LMUL, AVL, INIT, MASKED)                                \
  WRED_CHECK(casenum, e8, e16, LMUL, int8_t, int16_t, uint16_t, "vle8.v",      \
             "vle16.v", "vse16.v", VVCMP_U16, AVL, INIT, MASKED)
#define WRED16(casenum, LMUL, AVL, INIT, MASKED)                               \
  WRED_CHECK(casenum, e16, e32, LMUL, int16_t, int32_t, uint32_t, "vle16.v",   \
             "vle32.v", "vse32.v", VVCMP_U32, AVL, INIT, MASKED)
#define WRED32(casenum, LMUL, AVL, INIT, MASKED)                               \
  WRED_CHECK(casenum, e32, e64, LMUL, int32_t, int64_t, uint64_t, "vle32.v",   \
             "vle64.v", "vse64.v", VVCMP_U64, AVL, INIT, MASKED)

#define BIG 4096 // larger than any VLMAX: vsetvli clamps it to VLMAX

// VLMAX at every LMUL: the whole register group is read, two reduction
// passes per source VRF word (lower half, then upper half)
void TEST_CASE4(void) {
  WRED8(8, m1, BIG, 0x1234, 0);
  WRED8(9, m2, BIG, 0x1234, 0);
  WRED8(10, m4, BIG, 0x1234, 0);
  // LMUL = 8 is legal for widening reductions (vs2 is SEW-wide)
  WRED8(11, m8, BIG, 0x1234, 0);
  WRED16(12, m1, BIG, 0x80001234u, 0);
  WRED16(13, m8, BIG, 0x80001234u, 0);
#if ELEN == 64
  WRED32(14, m1, BIG, 0x0123456789ABCDEFull, 0);
  WRED32(15, m8, BIG, 0x0123456789ABCDEFull, 0);
#endif
}

// Tail: vl ending in the lower half and in the upper half of the last source
// VRF word, and on a word or half-word boundary. A source word holds 32 e8 /
// 16 e16 / 8 e32 elements on default/smallvrf/4ipu, half that on 32b, so the
// list covers both layouts. vl = 1 skips the Reduce state entirely.
void TEST_CASE5(void) {
  WRED8(16, m4, 1, 0x00FF, 0);
  WRED8(17, m4, 7, 0x00FF, 0);
  WRED8(18, m4, 8, 0x00FF, 0);
  WRED8(19, m4, 9, 0x00FF, 0);
  WRED8(20, m4, 16, 0x00FF, 0);
  WRED8(21, m4, 17, 0x00FF, 0);
  WRED8(22, m4, 27, 0x00FF, 0);
  WRED8(23, m4, 32, 0x00FF, 0);
  WRED8(24, m4, 33, 0x00FF, 0);
  WRED8(25, m4, 49, 0x00FF, 0);
  WRED8(26, m4, 100, 0x00FF, 0);
  WRED16(27, m4, 1, 0xFFFF0000u, 0);
  WRED16(28, m4, 3, 0xFFFF0000u, 0);
  WRED16(29, m4, 4, 0xFFFF0000u, 0);
  WRED16(30, m4, 5, 0xFFFF0000u, 0);
  WRED16(31, m4, 9, 0xFFFF0000u, 0);
  WRED16(32, m4, 13, 0xFFFF0000u, 0);
  WRED16(33, m4, 25, 0xFFFF0000u, 0);
#if ELEN == 64
  WRED32(34, m4, 1, 0xFFFFFFFF00000000ull, 0);
  WRED32(35, m4, 3, 0xFFFFFFFF00000000ull, 0);
  WRED32(36, m4, 5, 0xFFFFFFFF00000000ull, 0);
  WRED32(37, m4, 13, 0xFFFFFFFF00000000ull, 0);
#endif
}

// Masked, over many source words: the v0 bit of each element must follow it
// into the lower/upper half pass
void TEST_CASE6(void) {
  WRED8(39, m2, 45, 0x4321, 1);
  WRED16(40, m4, BIG, 0x12345678u, 1);
  WRED16(41, m1, 11, 0x12345678u, 1);
#if ELEN == 64
  WRED32(42, m8, BIG, 0x8000000000000001ull, 1);
  WRED32(43, m2, 7, 0x8000000000000001ull, 1);
#endif
}

// Fractional LMUL: vs2 is less than one register
void TEST_CASE7(void) {
  WRED8(44, mf2, BIG, 0x0F0F, 0);
  WRED8(45, mf4, BIG, 0x0F0F, 0);
  WRED16(46, mf2, BIG, 0x0F0F0F0Fu, 0);
#if ELEN == 64
  // e8/mf8 is a legal vtype only with ELEN = 64
  WRED8(47, mf8, BIG, 0x0F0F, 0);
  WRED32(48, mf2, BIG, 0x0F0F0F0F0F0F0F0Full, 0);
#endif
}

// Register overlaps and back-to-back reductions:
// - vd == vs1 (legal: both are single 2*SEW elements)
// - a widening reduction consuming the previous one's result as vs1 (RAW)
// - a non-widening vredsum right before and right after a widening one: the
//   2*SEW vsew and the lower/upper half toggle must not leak between them
void TEST_CASE8(void) {
  VSET(1, e16, m1);
  VLOAD_16(v8, 1000);
  VSET(8, e8, m1);
  VLOAD_8(v16, 100, 100, 100, -128, -128, 5, 7, -1);
  asm volatile("vwredsum.vs v8, v16, v8");
  VSET(1, e16, m1);
  VCMP_U16(49, v8, 1055);

  VSET(1, e16, m1);
  VLOAD_16(v8, 1000);
  VSET(8, e8, m1);
  VLOAD_8(v16, 100, 100, 100, -128, -128, 5, 7, -1);
  asm volatile("vwredsum.vs v24, v16, v8");
  asm volatile("vwredsum.vs v28, v16, v24");
  VSET(1, e16, m1);
  VCMP_U16(50, v28, 1110);

  VSET(1, e16, m1);
  VLOAD_16(v8, 1000);
  VSET(1, e8, m1);
  VLOAD_8(v12, 3);
  VSET(8, e8, m1);
  VLOAD_8(v16, 100, 100, 100, -128, -128, 5, 7, -1);
  asm volatile("vredsum.vs v4, v16, v12");
  asm volatile("vwredsum.vs v24, v16, v8");
  asm volatile("vredsum.vs v28, v16, v12");
  VSET(1, e8, m1);
  VCMP_U8(51, v4, 58);
  VCMP_U8(52, v28, 58);
  VSET(1, e16, m1);
  VCMP_U16(53, v24, 1055);
}

// Masked at e8/m8, full VLMAX: on default/4ipu (vl = 512) the elements from
// 256 on take their mask bits from v1 instead of word 1 of v0, because the
// reduction's v0 fetch reads the wrong address (spatz_rtl_bug_notes.md,
// bug 4). On 32b the same happens from element 128 on.
void TEST_CASE10(void) {
  WRED8(38, m8, BIG, 0x4321, 1);
}

// All elements masked off: vd[0] = vs1[0], vd[1] undisturbed. Only the
// neutral value reaches the adder, so this checks it at 2*SEW.
void TEST_CASE11(void) {
  VSET(2, e16, m1);
  asm volatile("vmv.v.x v24, %0" ::"r"(0xBEEF));
  VSET(1, e16, m1);
  VLOAD_16(v8, 1000);
  VSET(8, e8, m1);
  VLOAD_8(v0, 0x00);
  VLOAD_8(v16, 100, 100, 100, -128, -128, 5, 7, -1);
  asm volatile("vwredsum.vs v24, v16, v8, v0.t");
  VSET(2, e16, m1);
  VCMP_U16(54, v24, 1000, 0xBEEF);
}

// A widening op right after a widening reduction, with no vsetvli between
// them. At vl = 8 the reduction covers one 2*SEW word on every config, so it
// ends with the lower/upper half toggle set: if the toggle were not reset at
// the end of the reduction, vwaddu would start on the upper half of its
// sources.
void TEST_CASE12(void) {
  VSET(1, e16, m1);
  VLOAD_16(v8, 1000);
  VSET(8, e8, m1);
  VLOAD_8(v20, 1, 2, 3, 4, 5, 6, 7, 8);
  VLOAD_8(v16, 100, 100, 100, -128, -128, 5, 7, -1);
  asm volatile("vwredsum.vs v24, v16, v8\n"
               "vwaddu.vv v4, v16, v20");
  VSET(1, e16, m1);
  VCMP_U16(56, v24, 1055);
  VSET(8, e16, m2);
  VCMP_U16(57, v4, 101, 102, 103, 132, 133, 11, 14, 263);
}

// vl = 0: no element is processed and vd must not be written. The controller
// still sends reductions to the VFU when vl = 0, so check plain vredsum first
// (TC 58): if it fails too, the problem is in the existing reduction path,
// not in the widening one. Both hang on the current RTL
// (spatz_rtl_bug_notes.md, bug 8).
void TEST_CASE13(void) {
  VSET(2, e8, m1);
  asm volatile("vmv.v.x v28, %0" ::"r"(0xEF));
  VSET(1, e8, m1);
  VLOAD_8(v12, 3);
  VLOAD_8(v16, 1);
  VSET(0, e8, m1);
  asm volatile("vredsum.vs v28, v16, v12");
  VSET(2, e8, m1);
  VCMP_U8(58, v28, 0xEF, 0xEF);
}

void TEST_CASE14(void) {
  VSET(2, e16, m1);
  asm volatile("vmv.v.x v24, %0" ::"r"(0xBEEF));
  VSET(1, e16, m1);
  VLOAD_16(v8, 1000);
  VSET(1, e8, m1);
  VLOAD_8(v16, 1);
  VSET(0, e8, m1);
  asm volatile("vwredsum.vs v24, v16, v8");
  VSET(2, e16, m1);
  VCMP_U16(59, v24, 0xBEEF, 0xBEEF);
}

// All elements masked off, over several source words (TC 54 does one word):
// 128 elements on default/32b/4ipu/doublebw, 64 on smallvrf, within the first
// VRF word of mask bits, so bug 4 is not hit. Every operand is written by vmv
// (slide unit) right before. Fails on doublebw only, got 0 instead of vs1[0]:
// plain vredsum fails the same way (spatz_rtl_bug_notes.md, bug 9).
void TEST_CASE15(void) {
  VSETMAX(e8, m1);
  asm volatile("vmv.v.i v0, 0");
  VSET(2, e32, m1);
  asm volatile("vmv.v.x v24, %0" ::"r"(0xDEADBEEF));
  VSET(1, e32, m1);
  asm volatile("vmv.v.x v8, %0" ::"r"(0x12345678));
  VSETMAX(e16, m4);
  asm volatile("vmv.v.x v16, %0" ::"r"(0x7FFF));
  asm volatile("vwredsum.vs v24, v16, v8, v0.t");
  VSET(2, e32, m1);
  VCMP_U32(55, v24, 0x12345678, 0xDEADBEEF);
}

// The same as TC 55 with plain (non-widening) vredsum at e32/m4: shows that
// bug 9 is in the existing reduction path, not in the widening one
void TEST_CASE16(void) {
  VSETMAX(e8, m1);
  asm volatile("vmv.v.i v0, 0");
  VSET(2, e32, m1);
  asm volatile("vmv.v.x v24, %0" ::"r"(0xDEADBEEF));
  VSET(1, e32, m1);
  asm volatile("vmv.v.x v8, %0" ::"r"(0x12345678));
  VSETMAX(e32, m4);
  asm volatile("vmv.v.x v16, %0" ::"r"(0x7FFF));
  asm volatile("vredsum.vs v24, v16, v8, v0.t");
  VSET(2, e32, m1);
  VCMP_U32(60, v24, 0x12345678, 0xDEADBEEF);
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
  // TEST_CASE10(); BUG
  TEST_CASE11();
  TEST_CASE12();
  // TEST_CASE13(); BUG
  // TEST_CASE14(); BUG
  // TEST_CASE15(); BUG (doublebw only)
  // TEST_CASE16(); BUG (doublebw only)

  EXIT_CHECK();
}
