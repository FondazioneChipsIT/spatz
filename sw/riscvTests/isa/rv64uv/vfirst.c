// Copyright 2021 ETH Zurich and University of Bologna.
// Solderpad Hardware License, Version 0.51, see LICENSE for details.
// SPDX-License-Identifier: SHL-0.51
//
// vfirst.m rd, vs2: rd = the index of the first set bit of vs2 among the
// active elements i < vl, or -1 if there is none.
// With v0.t only active elements count. rd is written even at vl = 0
// (-1).
//
// vcpop.c runs the same cases.

#include "vector_macros.h"

#define OP_CPOP 0
#define OP_FIRST 1
#define MSCAL_OP OP_FIRST

// Pseudo-random byte k of a stream (seed picks the stream)
static inline uint8_t rnd8_(unsigned k, unsigned seed) {
  return (uint8_t)(((k + seed) * 0x9E3779B1u) >> 13);
}

// Byte k of the v0 pattern (element i active iff i % 3 != 1) is
// mask3_[k % 3]: the pattern repeats every 3 bytes.
static const uint8_t mask3_[3] = {0x6D, 0xDB, 0xB6};

// C reference, one byte at a time
static long mscal_ref(const uint8_t *vs2, const uint8_t *v0, int masked,
                      unsigned vl) {
  long cnt = 0, first = -1;
  for (unsigned k = 0; k < (vl + 7) / 8; k++) {
    unsigned nv = vl - 8 * k;
    unsigned valid = (nv >= 8) ? 0xFFu : (1u << nv) - 1;
    unsigned set = vs2[k] & (masked ? v0[k] : 0xFFu) & valid;
    cnt += __builtin_popcount(set);
    if (first < 0 && set)
      first = 8 * k + __builtin_ctz(set);
  }
  return (MSCAL_OP == OP_CPOP) ? cnt : first;
}

static void mscal_check(int casenum, long got, long exp, unsigned long vl) {
  if (got != exp) {
    printf("[TC %d] FAILED. Got %ld, expected %ld (vl = %lu).\n", casenum, got,
           exp, vl);
    num_failed++;
  } else {
    printf("[TC %d] PASSED.\n", casenum);
  }
}

// Naive tests, one byte (vl = 8)
void TEST_CASE1(void) {
  long r;
  VSET(8, e8, m1);
  VLOAD_8(v16, 0x34);
  asm volatile("vfirst.m %0, v16" : "=r"(r));
  mscal_check(1, r, 2, 8);
  VSET(8, e8, m1);
  VLOAD_8(v16, 0x00);
  asm volatile("vfirst.m %0, v16" : "=r"(r));
  mscal_check(2, r, -1, 8);
  VSET(8, e8, m1);
  VLOAD_8(v16, 0x01);
  asm volatile("vfirst.m %0, v16" : "=r"(r));
  mscal_check(3, r, 0, 8);
  VSET(8, e8, m1);
  VLOAD_8(v16, 0x80);
  asm volatile("vfirst.m %0, v16" : "=r"(r));
  mscal_check(4, r, 7, 8);
  VSET(8, e8, m1);
  VLOAD_8(v16, 0xFF);
  asm volatile("vfirst.m %0, v16" : "=r"(r));
  mscal_check(5, r, 0, 8);
}

/////////////////////////////////////////////////////////////////////////////
// Generic check. vs2 = v16, mask = v0; whole registers (VLEN bits) are
// loaded, whatever the vtype, so the bits at and above vl are not zero and
// must be ignored.
// - FIRST: index of the first set bit of vs2 (NONE: no set bit).
// - ONES: the bits after FIRST are all set (else pseudo-random).
// - MASKED: elements with i % 3 == 1 are inactive. vs2 also has set bits on
//   inactive elements before FIRST, which must be ignored. Pick FIRST with
//   FIRST % 3 != 1 to keep it active.
/////////////////////////////////////////////////////////////////////////////

#define NONE 100000u

#define MSCAL(casenum, EW, LMUL, AVL, FIRST, ONES, MASKED)                     \
  do {                                                                         \
    unsigned long vl_, nb_;                                                    \
    long res_;                                                                 \
    VSETMAX(e8, m1);                                                           \
    read_vl(nb_); /* VLEN / 8 bytes */                                         \
    uint8_t *s_ = (uint8_t *)snrt_l1alloc(nb_);                                \
    uint8_t *m_ = (uint8_t *)snrt_l1alloc(nb_);                                \
    for (unsigned int k = 0; k < nb_; k++) {                                   \
      unsigned lo_ = 8 * k;                                                    \
      uint8_t mk_ = mask3_[k % 3];                                             \
      uint8_t in_ = (MASKED) ? (uint8_t)~mk_ : 0;                              \
      uint8_t fill_ = (ONES) ? 0xFF : rnd8_(k, 7);                             \
      if (lo_ + 7 < (FIRST)) {                                                 \
        s_[k] = in_;                                                           \
      } else if (lo_ > (FIRST)) {                                              \
        s_[k] = fill_;                                                         \
      } else {                                                                 \
        unsigned j_ = (FIRST)-lo_;                                             \
        s_[k] = (uint8_t)((fill_ & ~((2u << j_) - 1)) | (1u << j_) |           \
                          (in_ & ((1u << j_) - 1)));                           \
      }                                                                        \
      m_[k] = mk_;                                                             \
    }                                                                          \
    VSET(nb_, e8, m1);                                                         \
    if (MASKED)                                                                \
      asm volatile("vle8.v v0, (%0)" ::"r"(m_) : "memory");                    \
    asm volatile("vle8.v v16, (%0)" ::"r"(s_) : "memory");                     \
    VSET(AVL, EW, LMUL);                                                       \
    read_vl(vl_);                                                              \
    if (MASKED)                                                                \
      asm volatile("vfirst.m %0, v16, v0.t" : "=r"(res_));                     \
    else                                                                       \
      asm volatile("vfirst.m %0, v16" : "=r"(res_));                           \
    mscal_check(casenum, res_, mscal_ref(s_, m_, MASKED, vl_), vl_);           \
  } while (0)

#define BIG 4096 // larger than any VLMAX: vsetvli clamps it to VLMAX

// e8/m8, full VLMAX (VLEN bits): the first set bit at the start, around the
// VRF word boundaries (128 on 32b, 256 on default/4ipu/doublebw; smallvrf has
// VLEN = 256, so the larger positions are past vl there), at the end, and
// missing. Random bits after it.
void TEST_CASE2(void) {
  MSCAL(6, e8, m8, BIG, 0, 0, 0);
  MSCAL(7, e8, m8, BIG, 1, 0, 0);
  MSCAL(8, e8, m8, BIG, 127, 0, 0);
  MSCAL(9, e8, m8, BIG, 128, 0, 0);
  MSCAL(10, e8, m8, BIG, 129, 0, 0);
  MSCAL(11, e8, m8, BIG, 255, 0, 0);
  MSCAL(12, e8, m8, BIG, 256, 0, 0);
  MSCAL(13, e8, m8, BIG, 300, 0, 0);
  MSCAL(14, e8, m8, BIG, 511, 0, 0);
  MSCAL(15, e8, m8, BIG, NONE, 0, 0);
  // All ones: vcpop = vl, the largest count (VLEN)
  MSCAL(16, e8, m8, BIG, 0, 1, 0);
}

// vl not a multiple of 8, and ending in a later VRF word. With all bits set
// from FIRST on, the bits at and above vl are ones and must not count: with
// FIRST = vl the answer is 0 / -1, with FIRST = 0 it is vl / 0, with
// FIRST = vl - 1 it is 1 / vl - 1.
void TEST_CASE3(void) {
  MSCAL(17, e8, m8, 1, 0, 1, 0);
  MSCAL(18, e8, m8, 5, 5, 1, 0);
  MSCAL(19, e8, m8, 13, 0, 1, 0);
  MSCAL(20, e8, m8, 13, 12, 1, 0);
  MSCAL(21, e8, m8, 13, 13, 1, 0);
  MSCAL(22, e8, m8, 100, 0, 1, 0);
  MSCAL(23, e8, m8, 130, 129, 1, 0);
  MSCAL(24, e8, m8, 130, 130, 1, 0);
  MSCAL(25, e8, m8, 261, 0, 1, 0);
  MSCAL(26, e8, m8, 261, 261, 1, 0);
  MSCAL(27, e8, m8, 509, 0, 0, 0);
}

// Other SEW/LMUL: only vl matters, but the controller cuts the mask into
// SEW-wide chunks, so the word walk and the last word differ per SEW
void TEST_CASE4(void) {
  MSCAL(28, e8, m1, BIG, 40, 0, 0);
  MSCAL(29, e8, mf2, BIG, 0, 1, 0);
  MSCAL(30, e16, m8, 37, 0, 1, 0);
  MSCAL(31, e16, m8, BIG, 140, 0, 0);
  MSCAL(32, e32, m4, 21, 20, 1, 0);
  MSCAL(33, e32, m8, BIG, 70, 0, 0);
#if ELEN == 64
  MSCAL(34, e64, m8, 3, 0, 1, 0);
  MSCAL(35, e64, m8, BIG, 33, 0, 0);
#endif
}

// Masked: set bits on inactive elements (before FIRST and after it) must not
// count. v0 is read word by word on the vs1 port, so mask bits past the first
// VRF word must work too (bug 4 does not apply).
void TEST_CASE5(void) {
  MSCAL(36, e8, m8, BIG, 0, 0, 1);
  MSCAL(37, e8, m8, BIG, 5, 0, 1);
  MSCAL(38, e8, m8, BIG, 129, 0, 1);
  MSCAL(39, e8, m8, BIG, 300, 0, 1);
  MSCAL(40, e8, m8, BIG, NONE, 0, 1);
  MSCAL(41, e8, m8, BIG, 0, 1, 1);
  MSCAL(42, e8, m8, 77, 74, 1, 1);
  MSCAL(43, e16, m8, 200, 150, 0, 1);
}

// vl = 0: no element is processed, but rd must still be written
// (-1). rd holds 12345 before, so a missing write shows. Unmasked and masked.
void TEST_CASE6(void) {
  long r;
  VSET(16, e8, m1);
  VLOAD_8(v16, 0xFF, 0xFF);
  VLOAD_8(v0, 0xFF, 0xFF);
  VSET(0, e8, m1);
  r = 12345;
  asm volatile("vfirst.m %0, v16" : "+r"(r));
  mscal_check(44, r, -1, 0);
  r = 12345;
  asm volatile("vfirst.m %0, v16, v0.t" : "+r"(r));
  mscal_check(45, r, -1, 0);
  VSET(16, e8, m1);
}

// Back to back, in one asm block, into different registers: the first finds a
// set bit at index 3, the second has none. The running count and the "found"
// state must be cleared between them.
void TEST_CASE7(void) {
  unsigned long vl, nb;
  long a, b;
  VSETMAX(e8, m1);
  read_vl(nb);
  uint8_t *s1 = (uint8_t *)snrt_l1alloc(nb);
  uint8_t *s2 = (uint8_t *)snrt_l1alloc(nb);
  for (unsigned int k = 0; k < nb; k++) {
    s1[k] = (k == 0) ? 0x08 : rnd8_(k, 3);
    s2[k] = 0;
  }
  asm volatile("vle8.v v16, (%0)" ::"r"(s1) : "memory");
  asm volatile("vle8.v v24, (%0)" ::"r"(s2) : "memory");
  VSETMAX(e8, m8);
  read_vl(vl);
  asm volatile("vfirst.m %0, v16\n"
               "vfirst.m %1, v24"
               : "=&r"(a), "=&r"(b));
  mscal_check(46, a, mscal_ref(s1, s1, 0, vl), vl);
  mscal_check(47, b, mscal_ref(s2, s2, 0, vl), vl);
}

// The usual use (strlen-like): vmseq writes the mask through the compare path,
// vfirst.m reads it right after (RAW), and a scalar instruction uses rd right
// after that. e8/m1 keeps the compare inside one VRF word of mask bits.
void TEST_CASE8(void) {
  unsigned long vl;
  long r;
  VSETMAX(e8, m1);
  read_vl(vl);
  uint8_t *d = (uint8_t *)snrt_l1alloc(vl);
  uint8_t *s = (uint8_t *)snrt_l1alloc(vl);
  for (unsigned int k = 0; k < vl; k++) {
    d[k] = (k == 21 || k == 22 || k == 50) ? 0 : (uint8_t)((k * 7 + 1) | 1);
    s[k] = 0;
  }
  for (unsigned int i = 0; i < vl; i++)
    s[i >> 3] |= (uint8_t)((d[i] == 0) << (i & 7));
  asm volatile("vle8.v v24, (%0)" ::"r"(d) : "memory");
  asm volatile("vmseq.vi v16, v24, 0\n"
               "vfirst.m %0, v16\n"
               "addi %0, %0, 100"
               : "=r"(r));
  mscal_check(48, r, mscal_ref(s, s, 0, vl) + 100, vl);
}

// RAW from another new mask instruction: vmsof.m keeps only the first set
// bit, so vfirst of its result is the same index. e8/m8, full VLMAX; first set
// bit in a later VRF word.
void TEST_CASE9(void) {
  unsigned long vl, nb;
  long r;
  VSETMAX(e8, m1);
  read_vl(nb);
  uint8_t *s = (uint8_t *)snrt_l1alloc(nb);
  for (unsigned int k = 0; k < nb; k++)
    s[k] = (k < 20) ? 0 : (k == 20) ? 0x40 : rnd8_(k, 9); // first set bit: 166
  asm volatile("vle8.v v16, (%0)" ::"r"(s) : "memory");
  VSETMAX(e8, m8);
  read_vl(vl);
  asm volatile("vmsof.m v8, v16\n"
               "vfirst.m %0, v8"
               : "=r"(r));
  mscal_check(49, r, (vl > 166) ? 166 : -1, vl);
}

// Responses from different sources interleaved, in one asm block and into
// different registers:
// - a long vfirst.m (e8/m8, full VLMAX) still running in the VFU
// - vfirst.m at vl = 0, answered by the controller right away, so it can finish
//   before the long one
// - vmv.x.s (the existing scalar VFU path)
// - vsetvli (a CSR response)
// Each must land in its own register with its own value.
void TEST_CASE10(void) {
  unsigned long vl, nb;
  long a, b, c, d;
  VSETMAX(e8, m1);
  read_vl(nb);
  uint8_t *s = (uint8_t *)snrt_l1alloc(nb);
  for (unsigned int k = 0; k < nb; k++)
    s[k] = (k == 0) ? 0x08 : rnd8_(k, 21);
  asm volatile("vle8.v v16, (%0)" ::"r"(s) : "memory");
  VSET(1, e32, m1);
  VLOAD_32(v24, 0x87654321);
  VSETMAX(e8, m8);
  read_vl(vl);
  asm volatile("vsetvli x0, %[big], e8, m8, ta, ma\n"
               "vfirst.m %[a], v16\n"
               "vsetivli x0, 0, e8, m1, ta, ma\n"
               "vfirst.m %[b], v16\n"
               "vsetivli x0, 1, e32, m1, ta, ma\n"
               "vmv.x.s %[c], v24\n"
               "vsetvli %[d], %[avl], e16, m2, ta, ma"
               : [a] "=&r"(a), [b] "=&r"(b), [c] "=&r"(c), [d] "=&r"(d)
               : [big] "r"(4096L), [avl] "r"(23L));
  mscal_check(50, a, mscal_ref(s, s, 0, vl), vl);
  mscal_check(51, b, -1, 0);
  mscal_check(52, c, (long)(int32_t)0x87654321, 1);
  mscal_check(53, d, 23, 23);
}

// The same rd twice: a long vfirst.m into rd, then vfirst.m at vl = 0 into the
// same rd.
// The vl = 0 one is answered first by the controller; the final value must
// still be the second instruction's (-1), not the long one's.
void TEST_CASE11(void) {
  unsigned long nb;
  long r;
  VSETMAX(e8, m1);
  read_vl(nb);
  uint8_t *s = (uint8_t *)snrt_l1alloc(nb);
  for (unsigned int k = 0; k < nb; k++)
    s[k] = (k == 0) ? 0x08 : rnd8_(k, 23);
  asm volatile("vle8.v v16, (%0)" ::"r"(s) : "memory");
  asm volatile("vsetvli x0, %[big], e8, m8, ta, ma\n"
               "vfirst.m %[r], v16\n"
               "vsetivli x0, 0, e8, m1, ta, ma\n"
               "vfirst.m %[r], v16"
               : [r] "=&r"(r)
               : [big] "r"(4096L));
  mscal_check(54, r, -1, 0);
}

// rd = x0: legal, the result is discarded. Snitch marks rd busy for this
// group without excluding x0, so the response must clear it again: the next
// instruction reading x0 must not hang, and x0 must still read 0.
void TEST_CASE12(void) {
  unsigned long vl, nb;
  long r;
  VSETMAX(e8, m1);
  read_vl(nb);
  uint8_t *s = (uint8_t *)snrt_l1alloc(nb);
  for (unsigned int k = 0; k < nb; k++)
    s[k] = rnd8_(k, 25) | 0x01;
  asm volatile("vle8.v v16, (%0)" ::"r"(s) : "memory");
  VSETMAX(e8, m8);
  read_vl(vl);
  asm volatile("vfirst.m x0, v16\n"
               "addi %0, x0, 7"
               : "=r"(r));
  mscal_check(55, r, 7, vl);
}

// vs2 == v0 with v0.t (legal: the result is a scalar). Both read ports read
// v0, so the counted bits are exactly the set bits of v0. v0 is 0 in its
// first 3 bytes. e8/m8, full VLMAX: all VRF words of v0.
void TEST_CASE13(void) {
  unsigned long vl, nb;
  long r;
  VSETMAX(e8, m1);
  read_vl(nb);
  uint8_t *m = (uint8_t *)snrt_l1alloc(nb);
  for (unsigned int k = 0; k < nb; k++)
    m[k] = (k < 3) ? 0 : rnd8_(k, 27);
  asm volatile("vle8.v v0, (%0)" ::"r"(m) : "memory");
  VSETMAX(e8, m8);
  read_vl(vl);
  asm volatile("vfirst.m %0, v0, v0.t" : "=r"(r));
  mscal_check(56, r, mscal_ref(m, m, 1, vl), vl);
}

// A masked and an unmasked instruction back to back, in both orders, into
// different registers. They use different read ports (masked: v0 on the vs1
// port), so switching between them must not mix up operands. e8/m8, full
// VLMAX; the unmasked operand is 0 up to byte 40.
void TEST_CASE14(void) {
  unsigned long vl, nb;
  long a, b;
  VSETMAX(e8, m1);
  read_vl(nb);
  uint8_t *m = (uint8_t *)snrt_l1alloc(nb);
  uint8_t *s1 = (uint8_t *)snrt_l1alloc(nb);
  uint8_t *s2 = (uint8_t *)snrt_l1alloc(nb);
  for (unsigned int k = 0; k < nb; k++) {
    m[k] = mask3_[k % 3];
    // masked operand: set bits only on inactive elements before byte 17
    s1[k] = (k < 17) ? (uint8_t)~mask3_[k % 3] : rnd8_(k, 11);
    s2[k] = (k < 40) ? 0 : rnd8_(k, 13);
  }
  asm volatile("vle8.v v0, (%0)" ::"r"(m) : "memory");
  asm volatile("vle8.v v16, (%0)" ::"r"(s1) : "memory");
  asm volatile("vle8.v v24, (%0)" ::"r"(s2) : "memory");
  VSETMAX(e8, m8);
  read_vl(vl);
  asm volatile("vfirst.m %0, v16, v0.t\n"
               "vfirst.m %1, v24"
               : "=&r"(a), "=&r"(b));
  mscal_check(57, a, mscal_ref(s1, m, 1, vl), vl);
  mscal_check(58, b, mscal_ref(s2, m, 0, vl), vl);
  asm volatile("vfirst.m %0, v24\n"
               "vfirst.m %1, v16, v0.t"
               : "=&r"(b), "=&r"(a));
  mscal_check(59, a, mscal_ref(s1, m, 1, vl), vl);
  mscal_check(60, b, mscal_ref(s2, m, 0, vl), vl);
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
  TEST_CASE11();
  TEST_CASE12();
  TEST_CASE13();
  TEST_CASE14();

  EXIT_CHECK();
}
