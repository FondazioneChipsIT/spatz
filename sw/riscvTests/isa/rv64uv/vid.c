// Copyright 2021 ETH Zurich and University of Bologna.
// Solderpad Hardware License, Version 0.51, see LICENSE for details.
// SPDX-License-Identifier: SHL-0.51
//
// Author: Matheus Cavalcante <matheusd@iis.ee.ethz.ch>
//         Basile Bougenot <bbougenot@student.ethz.ch>

#include "vector_macros.h"

// Compare n elements of an in-memory buffer against a golden value computed
// from the element index i. Used where VCMP_* (32 elements max) is too small.
#define VID_CHECK(casenum, T, buf, n, expr)                                    \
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

// Unmasked, vl = 16, every SEW
void TEST_CASE1(void) {
  VSET(16, e8, m1);
  asm volatile("vid.v v8");
  VCMP_U8(1, v8, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15);

  VSET(16, e16, m1);
  asm volatile("vid.v v8");
  VCMP_U16(2, v8, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15);

  VSET(16, e32, m2);
  asm volatile("vid.v v8");
  VCMP_U32(3, v8, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15);

#if ELEN == 64
  VSET(16, e64, m4);
  asm volatile("vid.v v8");
  VCMP_U64(4, v8, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15);
#endif
};

// Masked, vl = 16, every SEW. vd is pre-filled with a sentinel so that
// masked-off elements are checked as undisturbed (a cleared vd would not
// catch a wrong write at index 0, since vid writes 0 there).
void TEST_CASE2(void) {
  VSET(16, e8, m1);
  asm volatile("vmv.v.x v8, %0" ::"r"(0xEF));
  VLOAD_8(v0, 0xAA, 0xAA);
  asm volatile("vid.v v8, v0.t");
  VCMP_U8(5, v8, 0xEF, 1, 0xEF, 3, 0xEF, 5, 0xEF, 7, 0xEF, 9, 0xEF, 11, 0xEF,
          13, 0xEF, 15);

  VSET(16, e16, m1);
  asm volatile("vmv.v.x v8, %0" ::"r"(0xBEEF));
  VLOAD_8(v0, 0xAA, 0xAA);
  asm volatile("vid.v v8, v0.t");
  VCMP_U16(6, v8, 0xBEEF, 1, 0xBEEF, 3, 0xBEEF, 5, 0xBEEF, 7, 0xBEEF, 9,
           0xBEEF, 11, 0xBEEF, 13, 0xBEEF, 15);

  VSET(16, e32, m2);
  asm volatile("vmv.v.x v8, %0" ::"r"(0xDEADBEEF));
  VLOAD_8(v0, 0xAA, 0xAA);
  asm volatile("vid.v v8, v0.t");
  VCMP_U32(7, v8, 0xDEADBEEF, 1, 0xDEADBEEF, 3, 0xDEADBEEF, 5, 0xDEADBEEF, 7,
           0xDEADBEEF, 9, 0xDEADBEEF, 11, 0xDEADBEEF, 13, 0xDEADBEEF, 15);

#if ELEN == 64
  VSET(16, e64, m4);
  VLOAD_64(v8, 0xDEADBEEFDEADBEEF, 0xDEADBEEFDEADBEEF, 0xDEADBEEFDEADBEEF,
           0xDEADBEEFDEADBEEF, 0xDEADBEEFDEADBEEF, 0xDEADBEEFDEADBEEF,
           0xDEADBEEFDEADBEEF, 0xDEADBEEFDEADBEEF, 0xDEADBEEFDEADBEEF,
           0xDEADBEEFDEADBEEF, 0xDEADBEEFDEADBEEF, 0xDEADBEEFDEADBEEF,
           0xDEADBEEFDEADBEEF, 0xDEADBEEFDEADBEEF, 0xDEADBEEFDEADBEEF,
           0xDEADBEEFDEADBEEF);
  VLOAD_8(v0, 0xAA, 0xAA);
  asm volatile("vid.v v8, v0.t");
  VCMP_U64(8, v8, 0xDEADBEEFDEADBEEF, 1, 0xDEADBEEFDEADBEEF, 3,
           0xDEADBEEFDEADBEEF, 5, 0xDEADBEEFDEADBEEF, 7, 0xDEADBEEFDEADBEEF, 9,
           0xDEADBEEFDEADBEEF, 11, 0xDEADBEEFDEADBEEF, 13, 0xDEADBEEFDEADBEEF,
           15);
#endif
};

// Tail: vl spans more than one VRF word and ends in the middle of the last
// one. Elements past vl must keep the sentinel.
void TEST_CASE3(void) {
  VSET(48, e8, m2);
  asm volatile("vmv.v.x v8, %0" ::"r"(0xEF));
  VSET(37, e8, m2);
  asm volatile("vid.v v8");
  VSET(48, e8, m2);
  // VCMP holds at most 32 elements: compare through a local buffer
  uint8_t *res = (uint8_t *)snrt_l1alloc(48);
  asm volatile("vse8.v v8, (%0)" ::"r"(res) : "memory");
  VVCMP_U8(9, res, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
           17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33,
           34, 35, 36, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF, 0xEF,
           0xEF, 0xEF);

  VSET(24, e16, m2);
  asm volatile("vmv.v.x v8, %0" ::"r"(0xBEEF));
  VSET(19, e16, m2);
  asm volatile("vid.v v8");
  VSET(24, e16, m2);
  VCMP_U16(10, v8, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
           17, 18, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF);

  VSET(12, e32, m2);
  asm volatile("vmv.v.x v8, %0" ::"r"(0xDEADBEEF));
  VSET(11, e32, m2);
  asm volatile("vid.v v8");
  VSET(12, e32, m2);
  VCMP_U32(11, v8, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 0xDEADBEEF);

#if ELEN == 64
  VSET(8, e64, m2);
  VLOAD_64(v8, 0xDEADBEEFDEADBEEF, 0xDEADBEEFDEADBEEF, 0xDEADBEEFDEADBEEF,
           0xDEADBEEFDEADBEEF, 0xDEADBEEFDEADBEEF, 0xDEADBEEFDEADBEEF,
           0xDEADBEEFDEADBEEF, 0xDEADBEEFDEADBEEF);
  VSET(5, e64, m2);
  asm volatile("vid.v v8");
  VSET(8, e64, m2);
  VCMP_U64(12, v8, 0, 1, 2, 3, 4, 0xDEADBEEFDEADBEEF, 0xDEADBEEFDEADBEEF,
           0xDEADBEEFDEADBEEF);
#endif
};

// Full VLMAX with large LMUL: the index keeps counting across VRF words and
// across the registers of the group. At e8/m8 with VLEN = 512, VLMAX = 512,
// so the index must wrap modulo 2^8 (element 256 -> 0).
void TEST_CASE4(void) {
  unsigned long vl;

  VSETMAX(e8, m8);
  read_vl(vl);
  asm volatile("vid.v v8");
  uint8_t *r8 = (uint8_t *)snrt_l1alloc(vl * sizeof(uint8_t));
  asm volatile("vse8.v v8, (%0)" ::"r"(r8) : "memory");
  VID_CHECK(13, uint8_t, r8, vl, i);

  VSETMAX(e16, m8);
  read_vl(vl);
  asm volatile("vid.v v8");
  uint16_t *r16 = (uint16_t *)snrt_l1alloc(vl * sizeof(uint16_t));
  asm volatile("vse16.v v8, (%0)" ::"r"(r16) : "memory");
  VID_CHECK(14, uint16_t, r16, vl, i);

  VSETMAX(e32, m4);
  read_vl(vl);
  asm volatile("vid.v v8");
  uint32_t *r32 = (uint32_t *)snrt_l1alloc(vl * sizeof(uint32_t));
  asm volatile("vse32.v v8, (%0)" ::"r"(r32) : "memory");
  VID_CHECK(15, uint32_t, r32, vl, i);

#if ELEN == 64
  VSETMAX(e64, m8);
  read_vl(vl);
  asm volatile("vid.v v8");
  uint64_t *r64 = (uint64_t *)snrt_l1alloc(vl * sizeof(uint64_t));
  asm volatile("vse64.v v8, (%0)" ::"r"(r64) : "memory");
  VID_CHECK(16, uint64_t, r64, vl, i);
#endif
};

// Masked, full VLMAX with LMUL = 8: mask bits well past the first VRF word of
// v0 are used, together with the index wrap at e8.
void TEST_CASE5(void) {
  unsigned long vl, nbytes;

  // Mask: element i is active iff i % 3 == 0. VLMAX at e8/m8 is VLEN, so
  // VLEN/8 mask bytes cover every element at any SEW with LMUL <= 8.
  VSETMAX(e8, m8);
  read_vl(vl);
  nbytes = vl / 8;
  uint8_t *mask = (uint8_t *)snrt_l1alloc(nbytes);
  for (unsigned int b = 0; b < nbytes; b++) {
    uint8_t m = 0;
    for (unsigned int k = 0; k < 8; k++)
      if (((b * 8 + k) % 3) == 0)
        m |= (uint8_t)(1 << k);
    mask[b] = m;
  }
  VSET(nbytes, e8, m1);
  asm volatile("vle8.v v0, (%0)" ::"r"(mask) : "memory");

  VSETMAX(e8, m8);
  asm volatile("vmv.v.x v8, %0" ::"r"(0xEF));
  asm volatile("vid.v v8, v0.t");
  uint8_t *r8 = (uint8_t *)snrt_l1alloc(vl * sizeof(uint8_t));
  asm volatile("vse8.v v8, (%0)" ::"r"(r8) : "memory");
  VID_CHECK(17, uint8_t, r8, vl, (i % 3 == 0) ? i : 0xEF);

  VSETMAX(e32, m8);
  read_vl(vl);
  asm volatile("vmv.v.x v8, %0" ::"r"(0xDEADBEEF));
  asm volatile("vid.v v8, v0.t");
  uint32_t *r32 = (uint32_t *)snrt_l1alloc(vl * sizeof(uint32_t));
  asm volatile("vse32.v v8, (%0)" ::"r"(r32) : "memory");
  VID_CHECK(18, uint32_t, r32, vl, (i % 3 == 0) ? i : 0xDEADBEEF);
};

// vl = 0: vid must not write anything
void TEST_CASE6(void) {
  VSET(16, e16, m1);
  asm volatile("vmv.v.x v8, %0" ::"r"(0xBEEF));
  VSET(0, e16, m1);
  asm volatile("vid.v v8");
  VSET(16, e16, m1);
  VCMP_U16(19, v8, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF,
           0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF,
           0xBEEF);
};

// Hazards: vid has no vector sources, so make sure the dependencies on its
// destination are still tracked (RAW and WAR), and that an unmasked vid
// into v0 works (vs2 is encoded as v0 but must not be treated as a source).
void TEST_CASE7(void) {
  // RAW: consumers read vid's result right away
  VSET(16, e32, m2);
  asm volatile("vid.v v8");
  asm volatile("vadd.vv v12, v8, v8");
  VCMP_U32(20, v12, 0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30);

  asm volatile("vid.v v8");
  asm volatile("vadd.vx v8, v8, %0" ::"r"(100));
  VCMP_U32(21, v8, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111,
           112, 113, 114, 115);

  // WAR: vid overwrites a register that the previous instruction reads
  asm volatile("vmv.v.x v8, %0" ::"r"(1000));
  asm volatile("vadd.vi v16, v8, 1");
  asm volatile("vid.v v8");
  VCMP_U32(22, v16, 1001, 1001, 1001, 1001, 1001, 1001, 1001, 1001, 1001, 1001,
           1001, 1001, 1001, 1001, 1001, 1001);
  VCMP_U32(23, v8, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15);

  // Unmasked vid into v0
  VSET(16, e8, m1);
  asm volatile("vid.v v0");
  VCMP_U8(24, v0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15);
};

// Run vid.v at VLMAX for the given SEW/LMUL and check every element against i
#define VID_VLMAX_CHECK(casenum, T, EW, LMUL, STORE)                           \
  do {                                                                         \
    unsigned long vl_;                                                         \
    VSETMAX(EW, LMUL);                                                         \
    read_vl(vl_);                                                              \
    asm volatile("vid.v v8");                                                  \
    T *r_ = (T *)snrt_l1alloc(vl_ * sizeof(T));                                \
    asm volatile(STORE " v8, (%0)" ::"r"(r_) : "memory");                      \
    VID_CHECK(casenum, T, r_, vl_, i);                                         \
  } while (0)

// Fractional LMUL. A fractional group is still one register, but holds less
// than one register's worth of elements (VLMAX = VLEN / SEW * LMUL).
// SEW <= LMUL * ELEN must hold, so mf8 at e8, mf4 at e16 and mf2 at e32 are
// only legal with ELEN = 64.
void TEST_CASE8(void) {
  VID_VLMAX_CHECK(25, uint8_t, e8, mf2, "vse8.v");
  VID_VLMAX_CHECK(26, uint8_t, e8, mf4, "vse8.v");
  VID_VLMAX_CHECK(27, uint16_t, e16, mf2, "vse16.v");
#if ELEN == 64
  VID_VLMAX_CHECK(28, uint8_t, e8, mf8, "vse8.v");
  VID_VLMAX_CHECK(29, uint16_t, e16, mf4, "vse16.v");
  VID_VLMAX_CHECK(30, uint32_t, e32, mf2, "vse32.v");
#endif

  // Masked, with a sentinel (VLMAX at e8/mf2 is 16 even with VLEN = 256)
  VSET(16, e8, mf2);
  asm volatile("vmv.v.x v8, %0" ::"r"(0xEF));
  VLOAD_8(v0, 0x55, 0x55);
  asm volatile("vid.v v8, v0.t");
  VCMP_U8(31, v8, 0, 0xEF, 2, 0xEF, 4, 0xEF, 6, 0xEF, 8, 0xEF, 10, 0xEF, 12,
          0xEF, 14, 0xEF);
};

// RAW chaining over a whole m8 group: the consumer is issued right behind vid
// (same asm block, nothing in between) and chains on it word by word across
// all eight registers.
void TEST_CASE9(void) {
  unsigned long vl;

  VSETMAX(e8, m8);
  read_vl(vl);
  asm volatile("vid.v v8\n"
               "vadd.vv v16, v8, v8");
  uint8_t *r8 = (uint8_t *)snrt_l1alloc(vl * sizeof(uint8_t));
  asm volatile("vse8.v v16, (%0)" ::"r"(r8) : "memory");
  VID_CHECK(32, uint8_t, r8, vl, 2 * i);

  VSETMAX(e16, m8);
  read_vl(vl);
  asm volatile("vid.v v8\n"
               "vadd.vv v16, v8, v8");
  uint16_t *r16 = (uint16_t *)snrt_l1alloc(vl * sizeof(uint16_t));
  asm volatile("vse16.v v16, (%0)" ::"r"(r16) : "memory");
  VID_CHECK(33, uint16_t, r16, vl, 2 * i);
};

int main(void) {
  INIT_CHECK();
  enable_vec();

  TEST_CASE1();
  TEST_CASE2();
  TEST_CASE3();
  TEST_CASE4();
  //TEST_CASE5(); bug
  TEST_CASE6();
  TEST_CASE7();
  TEST_CASE8();
  TEST_CASE9();

  EXIT_CHECK();
}
