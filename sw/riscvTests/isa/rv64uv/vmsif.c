// Copyright 2021 ETH Zurich and University of Bologna.
// Solderpad Hardware License, Version 0.51, see LICENSE for details.
// SPDX-License-Identifier: SHL-0.51
//
// vmsif.m: set-including-first mask bit. vd[i] = 1 for the elements i < vl that
// are before or at the first active set bit of vs2.
// With v0.t only active elements count, and inactive elements of vd keep
// their old value. Bits >= vl are tail: always agnostic for a mask
// destination, so they may keep their old value or become 1.
//
// vmsbf.c and vmsof.c run the same cases.

#include "vector_macros.h"

#define OP_BF 0
#define OP_IF 1
#define OP_OF 2
#define MSET_OP OP_IF

// Pseudo-random byte k of a stream (seed picks the stream)
static inline uint8_t rnd8_(unsigned k, unsigned seed) {
  return (uint8_t)(((k + seed) * 0x9E3779B1u) >> 13);
}

// Byte k of the v0 pattern (element i active iff i % 3 != 1) is
// mask3_[k % 3]: the pattern repeats every 3 bytes.
static const uint8_t mask3_[3] = {0x6D, 0xDB, 0xB6};

// Checks the first nbytes of the result against a C reference, one byte at a
// time: bits < vl exactly, bits >= vl must be either the old value or 1.
// Prints the first wrong byte and counts one failure.
static void mset_verify(int casenum, const uint8_t *res, const uint8_t *vs2,
                        const uint8_t *v0, const uint8_t *old, int masked,
                        unsigned vl, unsigned nbytes) {
  unsigned found = 0;
  for (unsigned k = 0; k < nbytes; k++) {
    unsigned lo = 8 * k;
    unsigned nv = (vl > lo) ? vl - lo : 0;
    unsigned valid = (nv >= 8) ? 0xFFu : (1u << nv) - 1;
    unsigned act = masked ? v0[k] : 0xFFu;
    unsigned set = vs2[k] & act & valid; // counted set bits of vs2
    unsigned f;
    if (found)
      f = 0;
    else if (!set)
      f = (MSET_OP == OP_OF) ? 0 : 0xFFu;
    else {
      unsigned p = __builtin_ctz(set); // the first set bit is in this byte
      f = (MSET_OP == OP_BF)   ? (1u << p) - 1
          : (MSET_OP == OP_IF) ? (2u << p) - 1
                               : (1u << p);
    }
    if (set)
      found = 1;
    unsigned exp = ((f & act) | (old[k] & ~act)) & valid;
    unsigned got = res[k];
    if ((got & valid) != exp) {
      printf("[TC %d] Byte %u FAILED. Got 0x%02x, expected 0x%02x in bits "
             "0x%02x (below vl = %u).\n",
             casenum, k, got & valid, exp, valid, vl);
      num_failed++;
      return;
    }
    if (~got & old[k] & ~valid & 0xFFu) {
      printf("[TC %d] Tail byte %u FAILED. Got 0x%02x, old 0x%02x: bits "
             "0x%02x (>= vl = %u) must keep their old value or be 1.\n",
             casenum, k, got, old[k], ~valid & 0xFFu, vl);
      num_failed++;
      return;
    }
  }
  printf("[TC %d] PASSED.\n", casenum);
}

// Naive tests, one byte (vl = 8)
void TEST_CASE1(void) {
  VSET(8, e8, m1);
  VLOAD_8(v16, 0x28);
  asm volatile("vmsif.m v8, v16");
  VCMP_U8(1, v8, 0x0F);

  VSET(8, e8, m1);
  VLOAD_8(v16, 0x00);
  asm volatile("vmsif.m v8, v16");
  VCMP_U8(2, v8, 0xFF);

  VSET(8, e8, m1);
  VLOAD_8(v16, 0x01);
  asm volatile("vmsif.m v8, v16");
  VCMP_U8(3, v8, 0x01);

  VSET(8, e8, m1);
  VLOAD_8(v16, 0x80);
  asm volatile("vmsif.m v8, v16");
  VCMP_U8(4, v8, 0xFF);
}

/////////////////////////////////////////////////////////////////////////////
// Generic check. vs2 = v16, vd = v8, mask = v0; whole registers (VLEN bits)
// are loaded and checked, whatever the vtype. The data is built and checked
// a byte at a time, to keep the scalar part of the test short.
// - FIRST: index of the first set bit of vs2 (NONE: no set bit). Bytes after
//   it are pseudo-random, so later set bits must not matter.
// - MASKED: elements with i % 3 == 1 are inactive. vs2 also has set bits on
//   inactive elements before FIRST, which must be ignored. Pick FIRST with
//   FIRST % 3 != 1 to keep it active.
// - The old vd is pseudo-random, to see inactive and tail bits.
// The old vd is loaded first, so its load has finished long before the
// instruction overwrites v8 (avoids bug 7's load -> VFU WAW window).
/////////////////////////////////////////////////////////////////////////////

#define NONE 100000u

#define MSET(casenum, EW, LMUL, AVL, FIRST, MASKED)                            \
  do {                                                                         \
    unsigned long vl_, nb_;                                                    \
    VSETMAX(e8, m1);                                                           \
    read_vl(nb_); /* VLEN / 8 bytes */                                         \
    uint8_t *s_ = (uint8_t *)snrt_l1alloc(nb_);                                \
    uint8_t *m_ = (uint8_t *)snrt_l1alloc(nb_);                                \
    uint8_t *o_ = (uint8_t *)snrt_l1alloc(nb_);                                \
    uint8_t *r_ = (uint8_t *)snrt_l1alloc(nb_);                                \
    for (unsigned int k = 0; k < nb_; k++) {                                   \
      unsigned lo_ = 8 * k;                                                    \
      uint8_t mk_ = mask3_[k % 3];                                             \
      /* set bits on the inactive elements before FIRST (masked only) */       \
      uint8_t in_ = (MASKED) ? (uint8_t)~mk_ : 0;                              \
      if (lo_ + 7 < (FIRST)) {                                                 \
        s_[k] = in_;                                                           \
      } else if (lo_ > (FIRST)) {                                              \
        s_[k] = rnd8_(k, 7);                                                   \
      } else {                                                                 \
        unsigned j_ = (FIRST)-lo_;                                             \
        s_[k] = (uint8_t)((rnd8_(k, 7) & ~((2u << j_) - 1)) | (1u << j_) |     \
                          (in_ & ((1u << j_) - 1)));                           \
      }                                                                        \
      m_[k] = mk_;                                                             \
      o_[k] = rnd8_(k, 1234);                                                  \
    }                                                                          \
    VSET(nb_, e8, m1);                                                         \
    asm volatile("vle8.v v8, (%0)" ::"r"(o_) : "memory");                      \
    if (MASKED)                                                                \
      asm volatile("vle8.v v0, (%0)" ::"r"(m_) : "memory");                    \
    asm volatile("vle8.v v16, (%0)" ::"r"(s_) : "memory");                     \
    VSET(AVL, EW, LMUL);                                                       \
    read_vl(vl_);                                                              \
    if (MASKED)                                                                \
      asm volatile("vmsif.m v8, v16, v0.t");                                   \
    else                                                                       \
      asm volatile("vmsif.m v8, v16");                                         \
    VSET(nb_, e8, m1);                                                         \
    asm volatile("vse8.v v8, (%0)" ::"r"(r_) : "memory");                      \
    mset_verify(casenum, r_, s_, m_, o_, MASKED, vl_, nb_);                    \
  } while (0)

#define BIG 4096 // larger than any VLMAX: vsetvli clamps it to VLMAX

// e8/m8, full VLMAX (VLEN bits): the first set bit at the start, around the
// VRF word boundaries (128 on 32b, 256 on default/4ipu; smallvrf has
// VLEN = 256, so the larger positions are past vl there), at the end, and
// missing. Positions past vl behave like NONE.
void TEST_CASE2(void) {
  MSET(5, e8, m8, BIG, 0, 0);
  MSET(6, e8, m8, BIG, 1, 0);
  MSET(7, e8, m8, BIG, 63, 0);
  MSET(8, e8, m8, BIG, 127, 0);
  MSET(9, e8, m8, BIG, 128, 0);
  MSET(10, e8, m8, BIG, 129, 0);
  MSET(11, e8, m8, BIG, 255, 0);
  MSET(12, e8, m8, BIG, 256, 0);
  MSET(13, e8, m8, BIG, 300, 0);
  MSET(14, e8, m8, BIG, 511, 0);
  MSET(15, e8, m8, BIG, NONE, 0);
}

// Tail: vl not a multiple of 8, and ending in a later VRF word. With no set
// bit, vmsbf/vmsif set every bit below vl, so a wrong tail cut shows; with
// the first set bit at vl - 1 the last valid bit decides.
void TEST_CASE3(void) {
  MSET(16, e8, m8, 1, NONE, 0);
  MSET(17, e8, m8, 5, NONE, 0);
  MSET(18, e8, m8, 13, NONE, 0);
  MSET(19, e8, m8, 100, NONE, 0);
  MSET(20, e8, m8, 130, NONE, 0);
  MSET(21, e8, m8, 250, NONE, 0);
  MSET(22, e8, m8, 261, NONE, 0);
  MSET(23, e8, m8, 509, NONE, 0);
  MSET(24, e8, m8, 13, 12, 0);
  MSET(25, e8, m8, 130, 129, 0);
  MSET(26, e8, m8, 261, 260, 0);
}

// Other SEW/LMUL: only vl matters, but the controller cuts the mask into
// SEW-wide chunks, so the word walk and the tail cut differ per SEW
void TEST_CASE4(void) {
  MSET(27, e8, m1, BIG, 40, 0);
  MSET(28, e8, mf2, BIG, NONE, 0);
  MSET(29, e16, m8, 37, NONE, 0);
  MSET(30, e16, m8, BIG, 140, 0);
  MSET(31, e32, m4, 21, 20, 0);
  MSET(32, e32, m8, BIG, 70, 0);
#if ELEN == 64
  MSET(33, e64, m8, 3, NONE, 0);
  MSET(34, e64, m8, BIG, 33, 0);
#endif
}

// Masked: inactive set bits before FIRST are ignored, inactive vd bits keep
// their old value. v0 is read word by word on the vs1 port, so mask bits past
// the first VRF word must work too (bug 4 does not apply).
void TEST_CASE5(void) {
  MSET(35, e8, m8, BIG, 0, 1);
  MSET(36, e8, m8, BIG, 5, 1);
  MSET(37, e8, m8, BIG, 129, 1);
  MSET(38, e8, m8, BIG, 300, 1);
  MSET(39, e8, m8, BIG, NONE, 1);
  MSET(40, e8, m8, 77, 74, 1);
  MSET(41, e8, m8, 261, NONE, 1);
  MSET(42, e16, m8, 200, 150, 1);
}

// Back to back, in one asm block: the first instruction finds a set bit in
// its first word, the second has no set bit at all. If the "found in an
// earlier word" state were not cleared between them, the second would come
// out wrong from its second word on.
void TEST_CASE6(void) {
  unsigned long vl, nb;
  VSETMAX(e8, m1);
  read_vl(nb);
  uint8_t *s1 = (uint8_t *)snrt_l1alloc(nb);
  uint8_t *s2 = (uint8_t *)snrt_l1alloc(nb);
  uint8_t *o1 = (uint8_t *)snrt_l1alloc(nb);
  uint8_t *o2 = (uint8_t *)snrt_l1alloc(nb);
  uint8_t *r1 = (uint8_t *)snrt_l1alloc(nb);
  uint8_t *r2 = (uint8_t *)snrt_l1alloc(nb);
  for (unsigned int k = 0; k < nb; k++) {
    s1[k] = (k == 0) ? 0x08 : 0x5A;
    s2[k] = 0;
    o1[k] = 0x3C;
    o2[k] = 0xC3;
  }
  VSET(nb, e8, m1);
  asm volatile("vle8.v v8, (%0)" ::"r"(o1) : "memory");
  asm volatile("vle8.v v4, (%0)" ::"r"(o2) : "memory");
  asm volatile("vle8.v v16, (%0)" ::"r"(s1) : "memory");
  asm volatile("vle8.v v24, (%0)" ::"r"(s2) : "memory");
  VSETMAX(e8, m8);
  read_vl(vl);
  asm volatile("vmsif.m v8, v16\n"
               "vmsif.m v4, v24");
  VSET(nb, e8, m1);
  asm volatile("vse8.v v8, (%0)" ::"r"(r1) : "memory");
  asm volatile("vse8.v v4, (%0)" ::"r"(r2) : "memory");
  mset_verify(43, r1, s1, s1, o1, 0, vl, nb);
  mset_verify(44, r2, s2, s2, o2, 0, vl, nb);
}

// The usual use: find the first zero byte (strlen-like). vmseq writes the
// mask through the compare path and vmsif.m reads it right after (RAW). e8/m1
// keeps the compare inside one VRF word of mask bits.
void TEST_CASE7(void) {
  unsigned long vl;
  VSETMAX(e8, m1);
  read_vl(vl);
  uint8_t *d = (uint8_t *)snrt_l1alloc(vl);
  uint8_t *s = (uint8_t *)snrt_l1alloc(vl);
  uint8_t *o = (uint8_t *)snrt_l1alloc(vl);
  uint8_t *r = (uint8_t *)snrt_l1alloc(vl);
  for (unsigned int k = 0; k < vl; k++) {
    d[k] = (k == 21 || k == 50) ? 0 : (uint8_t)(k * 7 + 1) | 1;
    s[k] = 0;
    o[k] = 0x96;
  }
  for (unsigned int i = 0; i < vl; i++)
    s[i >> 3] |= (uint8_t)((d[i] == 0) << (i & 7));
  asm volatile("vle8.v v8, (%0)" ::"r"(o) : "memory");
  asm volatile("vle8.v v24, (%0)" ::"r"(d) : "memory");
  asm volatile("vmseq.vi v16, v24, 0\n"
               "vmsif.m v8, v16");
  asm volatile("vse8.v v8, (%0)" ::"r"(r) : "memory");
  mset_verify(45, r, s, s, o, 0, vl, (vl + 7) / 8);
}

// The result used as a mask right away (the second half of the strlen
// pattern): vmsif.m v0, v16 (unmasked, vd = v0 is legal), then a masked vadd
// in the same asm block, which must wait for the new v0. e8/m1 keeps the
// vadd's v0 inside one VRF word (the VFU's own v0 fetch, bug 4). The vadd runs
// with mu, so its inactive elements must keep their old value.
void TEST_CASE8(void) {
  unsigned long vl, tmp;
  VSETMAX(e8, m1);
  read_vl(vl);
  uint8_t *s = (uint8_t *)snrt_l1alloc(vl);
  uint8_t *o = (uint8_t *)snrt_l1alloc(vl);
  uint8_t *d = (uint8_t *)snrt_l1alloc(vl);
  uint8_t *r0 = (uint8_t *)snrt_l1alloc(vl);
  uint8_t *rd = (uint8_t *)snrt_l1alloc(vl);
  for (unsigned int k = 0; k < vl; k++) {
    s[k] = (k < 2) ? 0 : (k == 2) ? 0x10 : rnd8_(k, 7); // first set bit: 20
    o[k] = rnd8_(k, 99);
    d[k] = (uint8_t)(k * 3 + 5);
  }
  asm volatile("vle8.v v0, (%0)" ::"r"(o) : "memory");
  asm volatile("vle8.v v24, (%0)" ::"r"(d) : "memory");
  asm volatile("vle8.v v16, (%0)" ::"r"(s) : "memory");
  asm volatile("vsetvli %0, %1, e8, m1, ta, mu" : "=r"(tmp) : "r"(vl));
  asm volatile("vmsif.m v0, v16\n"
               "vadd.vi v24, v24, 1, v0.t");
  asm volatile("vse8.v v0, (%0)" ::"r"(r0) : "memory");
  asm volatile("vse8.v v24, (%0)" ::"r"(rd) : "memory");
  mset_verify(46, r0, s, s, o, 0, vl, vl / 8);
  // Check the vadd against the v0 that was actually written
  for (unsigned int i = 0; i < vl; i++) {
    uint8_t exp = ((r0[i >> 3] >> (i & 7)) & 1) ? (uint8_t)(d[i] + 1) : d[i];
    if (rd[i] != exp) {
      printf("[TC 47] Index %u FAILED. Got %u, expected %u.\n", i, rd[i], exp);
      num_failed++;
      return;
    }
  }
  printf("[TC 47] PASSED.\n");
}

// vs2 == v0 with v0.t (legal: only vd may not overlap v0). Both read ports
// read v0, and every active element has its vs2 bit set, so the first active
// element decides everything. v0 is 0 in its first 3 bytes, so the elements
// before the first active one are all inactive and must keep their old value.
// e8/m8, full VLMAX: all VRF words of v0.
void TEST_CASE9(void) {
  unsigned long vl, nb;
  VSETMAX(e8, m1);
  read_vl(nb);
  uint8_t *m = (uint8_t *)snrt_l1alloc(nb);
  uint8_t *o = (uint8_t *)snrt_l1alloc(nb);
  uint8_t *r = (uint8_t *)snrt_l1alloc(nb);
  for (unsigned int k = 0; k < nb; k++) {
    m[k] = (k < 3) ? 0 : (uint8_t)(rnd8_(k, 5) | 0x01);
    o[k] = rnd8_(k, 321);
  }
  VSET(nb, e8, m1);
  asm volatile("vle8.v v8, (%0)" ::"r"(o) : "memory");
  asm volatile("vle8.v v0, (%0)" ::"r"(m) : "memory");
  VSETMAX(e8, m8);
  read_vl(vl);
  asm volatile("vmsif.m v8, v0, v0.t");
  VSET(nb, e8, m1);
  asm volatile("vse8.v v8, (%0)" ::"r"(r) : "memory");
  mset_verify(48, r, m, m, o, 1, vl, nb);
}

// A masked and an unmasked instruction back to back, in both orders. They
// use different read ports (masked: v0 on the vs1 port and the old vd on the
// vd port), so switching between them must not mix up operands. e8/m8, full
// VLMAX; the first set bits are in the second VRF word on default/4ipu and in
// a later word on 32b.
void TEST_CASE10(void) {
  unsigned long vl, nb;
  VSETMAX(e8, m1);
  read_vl(nb);
  uint8_t *m = (uint8_t *)snrt_l1alloc(nb);
  uint8_t *s1 = (uint8_t *)snrt_l1alloc(nb);
  uint8_t *s2 = (uint8_t *)snrt_l1alloc(nb);
  uint8_t *o1 = (uint8_t *)snrt_l1alloc(nb);
  uint8_t *o2 = (uint8_t *)snrt_l1alloc(nb);
  uint8_t *r1 = (uint8_t *)snrt_l1alloc(nb);
  uint8_t *r2 = (uint8_t *)snrt_l1alloc(nb);
  for (unsigned int k = 0; k < nb; k++) {
    m[k] = mask3_[k % 3];
    // masked operand: set bits only on inactive elements before byte 17
    s1[k] = (k < 17) ? (uint8_t)~mask3_[k % 3] : rnd8_(k, 11);
    s2[k] = (k < 40) ? 0 : rnd8_(k, 13);
    o1[k] = rnd8_(k, 17);
    o2[k] = rnd8_(k, 19);
  }

  for (int order = 0; order < 2; order++) {
    VSET(nb, e8, m1);
    asm volatile("vle8.v v8, (%0)" ::"r"(o1) : "memory");
    asm volatile("vle8.v v4, (%0)" ::"r"(o2) : "memory");
    asm volatile("vle8.v v0, (%0)" ::"r"(m) : "memory");
    asm volatile("vle8.v v16, (%0)" ::"r"(s1) : "memory");
    asm volatile("vle8.v v24, (%0)" ::"r"(s2) : "memory");
    VSETMAX(e8, m8);
    read_vl(vl);
    if (order == 0)
      asm volatile("vmsif.m v8, v16, v0.t\n"
                   "vmsif.m v4, v24");
    else
      asm volatile("vmsif.m v4, v24\n"
                   "vmsif.m v8, v16, v0.t");
    VSET(nb, e8, m1);
    asm volatile("vse8.v v8, (%0)" ::"r"(r1) : "memory");
    asm volatile("vse8.v v4, (%0)" ::"r"(r2) : "memory");
    mset_verify(49 + 2 * order, r1, s1, m, o1, 1, vl, nb);
    mset_verify(50 + 2 * order, r2, s2, m, o2, 0, vl, nb);
  }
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
