// Copyright 2021 ETH Zurich and University of Bologna.
// Solderpad Hardware License, Version 0.51, see LICENSE for details.
// SPDX-License-Identifier: SHL-0.51
//
// Author: Matheus Cavalcante <matheusd@iis.ee.ethz.ch>
//         Basile Bougenot <bbougenot@student.ethz.ch>

#include "vector_macros.h"

// Golden value: zero-extend a source element of type ST to type DT
// (SST, the signed source type, is unused here; vsext.c uses it)
#define EXT(DT, ST, SST, x) ((DT)(ST)(x))

// Compare n elements of an in-memory buffer against a golden value computed
// from the element index i. Used where VCMP_* (32 elements max) is too small.
#define VEXT_CHECK(casenum, T, buf, n, expr)                                   \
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

// Run vzext.vf2 VD, VS at VLMAX for the given (destination) SEW/LMUL, on a
// source pattern that crosses the sign bit, and check every element.
#define VF2_VLMAX(casenum, EW, LMUL, DT, ST, SST, LOAD, STORE, VD, VS)         \
  do {                                                                         \
    unsigned long vl_;                                                         \
    VSETMAX(EW, LMUL);                                                         \
    read_vl(vl_);                                                              \
    ST *s_ = (ST *)snrt_l1alloc(vl_ * sizeof(ST));                             \
    for (unsigned int k = 0; k < vl_; k++)                                     \
      s_[k] = (ST)(k * 0x07070707u + 0x79797979u);                             \
    asm volatile(LOAD " " VS ", (%0)" ::"r"(s_) : "memory");                   \
    asm volatile("vzext.vf2 " VD ", " VS);                                     \
    DT *d_ = (DT *)snrt_l1alloc(vl_ * sizeof(DT));                             \
    asm volatile(STORE " " VD ", (%0)" ::"r"(d_) : "memory");                  \
    VEXT_CHECK(casenum, DT, d_, vl_, EXT(DT, ST, SST, s_[i]));                 \
  } while (0)

void TEST_CASE1(void) {
  VSET(16, e16, m2);
  VLOAD_8(v2, 1, 2, -3, -4, 5, 6, -7, -8, -1, -2, 3, 4, -5, -6, 7, 8);
  asm volatile("vzext.vf2 v4, v2");
  VCMP_U16(1, v4, 1, 2, 253, 252, 5, 6, 249, 248, 255, 254, 3, 4, 251, 250, 7,
           8);

  VSET(16, e32, m2);
  VLOAD_16(v2, 1, 2, -3, -4, 5, 6, -7, -8, -1, -2, 3, 4, -5, -6, 7, 8);
  asm volatile("vzext.vf2 v4, v2");
  VCMP_U32(2, v4, 1, 2, 65533, 65532, 5, 6, 65529, 65528, 65535, 65534, 3, 4,
           65531, 65530, 7, 8);

#if ELEN == 64
  // m4 so that 16 elements also fit with VLEN = 256
  VSET(16, e64, m4);
  VLOAD_32(v2, 1, 2, -3, -4, 5, 6, -7, -8, -1, -2, 3, 4, -5, -6, 7, 8);
  asm volatile("vzext.vf2 v4, v2");
  VCMP_U64(3, v4, 1, 2, 4294967293, 4294967292, 5, 6, 4294967289, 4294967288,
           4294967295, 4294967294, 3, 4, 4294967291, 4294967290, 7, 8);
#endif
}

void TEST_CASE2(void) {
  VSET(16, e16, m2);
  VLOAD_8(v2, 1, 2, -3, -4, 5, 6, -7, -8, -1, -2, 3, 4, -5, -6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v4);
  asm volatile("vzext.vf2 v4, v2, v0.t");
  VCMP_U16(4, v4, 0, 2, 0, 252, 0, 6, 0, 248, 0, 254, 0, 4, 0, 250, 0, 8);

  VSET(16, e32, m2);
  VLOAD_16(v2, 1, 2, -3, -4, 5, 6, -7, -8, -1, -2, 3, 4, -5, -6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v4);
  asm volatile("vzext.vf2 v4, v2, v0.t");
  VCMP_U32(5, v4, 0, 2, 0, 65532, 0, 6, 0, 65528, 0, 65534, 0, 4, 0, 65530, 0,
           8);

#if ELEN == 64
  // m4 so that 16 elements also fit with VLEN = 256
  VSET(16, e64, m4);
  VLOAD_32(v2, 1, 2, -3, -4, 5, 6, -7, -8, -1, -2, 3, 4, -5, -6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v4);
  asm volatile("vzext.vf2 v4, v2, v0.t");
  VCMP_U64(6, v4, 0, 2, 0, 4294967292, 0, 6, 0, 4294967288, 0, 4294967294, 0, 4,
           0, 4294967290, 0, 8);
#endif
}

void TEST_CASE3(void) {
  VSET(16, e32, m2);
  VLOAD_8(v2, 1, 2, -3, -4, 5, 6, -7, -8, -1, -2, 3, 4, -5, -6, 7, 8);
  asm volatile("vzext.vf4 v4, v2");
  VCMP_U32(7, v4, 1, 2, 253, 252, 5, 6, 249, 248, 255, 254, 3, 4, 251, 250, 7,
           8);

  VSET(16, e64, m2);
  VLOAD_16(v2, 1, 2, -3, -4, 5, 6, -7, -8, -1, -2, 3, 4, -5, -6, 7, 8);
  asm volatile("vzext.vf4 v4, v2");
  VCMP_U64(8, v4, 1, 2, 65533, 65532, 5, 6, 65529, 65528, 65535, 65534, 3, 4,
           65531, 65530, 7, 8);
}

void TEST_CASE4(void) {
  VSET(16, e32, m2);
  VLOAD_8(v2, 1, 2, -3, -4, 5, 6, -7, -8, -1, -2, 3, 4, -5, -6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v4);
  asm volatile("vzext.vf4 v4, v2, v0.t");
  VCMP_U32(9, v4, 0, 2, 0, 252, 0, 6, 0, 248, 0, 254, 0, 4, 0, 250, 0, 8);

  VSET(16, e64, m2);
  VLOAD_16(v2, 1, 2, -3, -4, 5, 6, -7, -8, -1, -2, 3, 4, -5, -6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v4);
  asm volatile("vzext.vf4 v4, v2, v0.t");
  VCMP_U64(10, v4, 0, 2, 0, 65532, 0, 6, 0, 65528, 0, 65534, 0, 4, 0, 65530, 0,
           8);
}

void TEST_CASE5(void) {
  VSET(16, e64, m2);
  VLOAD_8(v2, 1, 2, -3, -4, 5, 6, -7, -8, -1, -2, 3, 4, -5, -6, 7, 8);
  asm volatile("vzext.vf8 v4, v2");
  VCMP_U64(11, v4, 1, 2, 253, 252, 5, 6, 249, 248, 255, 254, 3, 4, 251, 250, 7,
           8);
}

void TEST_CASE6(void) {
  VSET(16, e64, m2);
  VLOAD_8(v2, 1, 2, -3, -4, 5, 6, -7, -8, -1, -2, 3, 4, -5, -6, 7, 8);
  VLOAD_8(v0, 0xAA, 0xAA);
  VCLEAR(v4);
  asm volatile("vzext.vf8 v4, v2, v0.t");
  VCMP_U64(12, v4, 0, 2, 0, 65532, 0, 6, 0, 65528, 0, 65534, 0, 4, 0, 65530, 0,
           8);
}

// Sign boundaries: values around the source sign bit must NOT be
// sign-extended (vsext.c has the same inputs with the sign-extended results)
void TEST_CASE7(void) {
  VSET(8, e16, m1);
  VLOAD_8(v2, 0x00, 0x01, 0x7F, 0x80, 0x81, 0xFE, 0xFF, 0x55);
  asm volatile("vzext.vf2 v4, v2");
  VCMP_U16(13, v4, 0x0000, 0x0001, 0x007F, 0x0080, 0x0081, 0x00FE, 0x00FF,
           0x0055);

  VSET(8, e32, m1);
  VLOAD_16(v2, 0x0000, 0x0001, 0x7FFF, 0x8000, 0x8001, 0xFFFE, 0xFFFF, 0x5555);
  asm volatile("vzext.vf2 v4, v2");
  VCMP_U32(14, v4, 0x00000000, 0x00000001, 0x00007FFF, 0x00008000, 0x00008001,
           0x0000FFFE, 0x0000FFFF, 0x00005555);

#if ELEN == 64
  VSET(8, e64, m2);
  VLOAD_32(v2, 0x00000000, 0x00000001, 0x7FFFFFFF, 0x80000000, 0x80000001,
           0xFFFFFFFE, 0xFFFFFFFF, 0x55555555);
  asm volatile("vzext.vf2 v4, v2");
  VCMP_U64(15, v4, 0x0000000000000000, 0x0000000000000001, 0x000000007FFFFFFF,
           0x0000000080000000, 0x0000000080000001, 0x00000000FFFFFFFE,
           0x00000000FFFFFFFF, 0x0000000055555555);
#endif
}

// Destination LMUL = 8 at full VLMAX (source at m4), over many VRF words.
// Widening ops reject LMUL = 8 and SEW = MAXEW; vzext.vf2 must accept both.
// On ELEN = 32, e32 is the MAXEW case.
void TEST_CASE8(void) {
  VF2_VLMAX(16, e16, m8, uint16_t, uint8_t, int8_t, "vle8.v", "vse16.v", "v16",
            "v8");
  VF2_VLMAX(17, e32, m8, uint32_t, uint16_t, int16_t, "vle16.v", "vse32.v",
            "v16", "v8");
#if ELEN == 64
  VF2_VLMAX(18, e64, m8, uint64_t, uint32_t, int32_t, "vle32.v", "vse64.v",
            "v16", "v8");
#endif
}

// Destination LMUL <= 1, so the source has a fractional EMUL. SEW <= LMUL *
// ELEN must hold for both destination and source, so some only run with
// ELEN = 64.
void TEST_CASE9(void) {
  VF2_VLMAX(19, e16, m1, uint16_t, uint8_t, int8_t, "vle8.v", "vse16.v", "v4",
            "v2");
  VF2_VLMAX(20, e32, m1, uint32_t, uint16_t, int16_t, "vle16.v", "vse32.v",
            "v4", "v2");
  VF2_VLMAX(21, e16, mf2, uint16_t, uint8_t, int8_t, "vle8.v", "vse16.v", "v4",
            "v2");
#if ELEN == 64
  VF2_VLMAX(22, e16, mf4, uint16_t, uint8_t, int8_t, "vle8.v", "vse16.v", "v4",
            "v2");
  VF2_VLMAX(23, e32, mf2, uint32_t, uint16_t, int16_t, "vle16.v", "vse32.v",
            "v4", "v2");
  VF2_VLMAX(24, e64, m1, uint64_t, uint32_t, int32_t, "vle32.v", "vse64.v",
            "v4", "v2");
#endif
}

// Tail and masking, with sentinels so untouched elements are checked
void TEST_CASE10(void) {
  // Tail: 35 e16 elements fill two destination VRF words and end 3 elements
  // into the third. In the source, 35 e8 elements end in the lower half of a
  // source word on every config (vl mod 32 = 3, or mod 16 on 32b), which keeps
  // clear of the widening tail bug (TEST_CASE14).
  VSET(40, e16, m4);
  asm volatile("vmv.v.x v4, %0" ::"r"(0xBEEF));
  VSET(35, e16, m4);
  VLOAD_8(v2, 0x75, 0x80, 0x8B, 0x96, 0xA1, 0xAC, 0xB7, 0xC2, 0xCD, 0xD8, 0xE3,
          0xEE, 0xF9, 0x04, 0x0F, 0x1A, 0x25, 0x30, 0x3B, 0x46, 0x51, 0x5C,
          0x67, 0x72, 0x7D, 0x88, 0x93, 0x9E, 0xA9, 0xB4, 0xBF, 0xCA, 0xD5,
          0xE0, 0xEB);
  asm volatile("vzext.vf2 v4, v2");
  VSET(40, e16, m4);
  // VCMP holds at most 32 elements: compare through a local buffer
  uint16_t *res = (uint16_t *)snrt_l1alloc(40 * sizeof(uint16_t));
  asm volatile("vse16.v v4, (%0)" ::"r"(res) : "memory");
  VVCMP_U16(25, res, 0x0075, 0x0080, 0x008B, 0x0096, 0x00A1, 0x00AC, 0x00B7,
            0x00C2, 0x00CD, 0x00D8, 0x00E3, 0x00EE, 0x00F9, 0x0004, 0x000F,
            0x001A, 0x0025, 0x0030, 0x003B, 0x0046, 0x0051, 0x005C, 0x0067,
            0x0072, 0x007D, 0x0088, 0x0093, 0x009E, 0x00A9, 0x00B4, 0x00BF,
            0x00CA, 0x00D5, 0x00E0, 0x00EB, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF,
            0xBEEF);

  // Masked: active elements 1, 3, 4, 6, 10, 11, 12, 13
  VSET(16, e32, m2);
  asm volatile("vmv.v.x v4, %0" ::"r"(0xDEADBEEF));
  VLOAD_16(v2, 0x0001, 0x8002, 0x7FFF, 0xFFFF, 0x1234, 0x8000, 0x00FF, 0xFF00,
           0xABCD, 0x5555, 0x0000, 0xC000, 0x4000, 0x8765, 0x0F0F, 0xF0F0);
  VLOAD_8(v0, 0x5A, 0x3C);
  asm volatile("vzext.vf2 v4, v2, v0.t");
  VCMP_U32(26, v4, 0xDEADBEEF, 0x00008002, 0xDEADBEEF, 0x0000FFFF, 0x00001234,
           0xDEADBEEF, 0x000000FF, 0xDEADBEEF, 0xDEADBEEF, 0xDEADBEEF,
           0x00000000, 0x0000C000, 0x00004000, 0x00008765, 0xDEADBEEF,
           0xDEADBEEF);
}

// Destination v31 at m1: the scoreboard gives widening ops a destination span
// of 2 x LMUL with LMUL rounded up to 1, i.e. v31..v32. Check the result and
// that a consumer issued right behind it reads the right value.
void TEST_CASE11(void) {
  VSET(8, e16, m1);
  VLOAD_8(v30, 0x01, 0x80, 0xFF, 0x7F, 0x02, 0x90, 0x03, 0xFE);
  asm volatile("vzext.vf2 v31, v30\n"
               "vadd.vv v8, v31, v31");
  VCMP_U16(27, v31, 0x0001, 0x0080, 0x00FF, 0x007F, 0x0002, 0x0090, 0x0003,
           0x00FE);
  VCMP_U16(28, v8, 0x0002, 0x0100, 0x01FE, 0x00FE, 0x0004, 0x0120, 0x0006,
           0x01FC);
}

// RAW chaining over a whole m8 group: the consumer is issued right behind the
// extension (same asm block, nothing in between)
void TEST_CASE12(void) {
  unsigned long vl;

  VSETMAX(e16, m8);
  read_vl(vl);
  uint8_t *src = (uint8_t *)snrt_l1alloc(vl * sizeof(uint8_t));
  for (unsigned int k = 0; k < vl; k++)
    src[k] = (uint8_t)(k * 0x07070707u + 0x79797979u);
  asm volatile("vle8.v v8, (%0)" ::"r"(src) : "memory");
  asm volatile("vzext.vf2 v16, v8\n"
               "vadd.vv v24, v16, v16");
  uint16_t *ext = (uint16_t *)snrt_l1alloc(vl * sizeof(uint16_t));
  uint16_t *sum = (uint16_t *)snrt_l1alloc(vl * sizeof(uint16_t));
  asm volatile("vse16.v v16, (%0)" ::"r"(ext) : "memory");
  asm volatile("vse16.v v24, (%0)" ::"r"(sum) : "memory");
  VEXT_CHECK(29, uint16_t, ext, vl, EXT(uint16_t, uint8_t, int8_t, src[i]));
  VEXT_CHECK(30, uint16_t, sum, vl,
             2 * EXT(uint16_t, uint8_t, int8_t, src[i]));
}

// Legal overlap: the source (m2, v6..v7) is the highest-numbered part of the
// destination group (m4, v4..v7). RVV allows this for widening-style ops with
// source EMUL >= 1; the source must be read before it is overwritten.
void TEST_CASE13(void) {
  VF2_VLMAX(31, e16, m4, uint16_t, uint8_t, int8_t, "vle8.v", "vse16.v", "v4",
            "v6");
}

// Tail ending in the upper half of the last source word: 19 e8 source
// elements, so the second (upper) pass over the source word needs bytes
// 16..18. Exposes the widening read-tail bug (spatz_rtl_bug_notes.md, bug 6):
// elements 16..18 come back as 0. Affects every widening op, not only vext.
void TEST_CASE14(void) {
  VSET(24, e16, m2);
  asm volatile("vmv.v.x v4, %0" ::"r"(0xBEEF));
  VSET(19, e16, m2);
  VLOAD_8(v2, 0x00, 0x01, 0x7F, 0x80, 0x81, 0xFF, 0xFE, 0x10, 0x90, 0x20, 0xA0,
          0x30, 0xB0, 0x40, 0xC0, 0x50, 0xD0, 0x60, 0xE0);
  asm volatile("vzext.vf2 v4, v2");
  VSET(24, e16, m2);
  VCMP_U16(32, v4, 0x0000, 0x0001, 0x007F, 0x0080, 0x0081, 0x00FF, 0x00FE,
           0x0010, 0x0090, 0x0020, 0x00A0, 0x0030, 0x00B0, 0x0040, 0x00C0,
           0x0050, 0x00D0, 0x0060, 0x00E0, 0xBEEF, 0xBEEF, 0xBEEF, 0xBEEF,
           0xBEEF);
}

int main(void) {
  INIT_CHECK();
  enable_vec();

  TEST_CASE1();
  TEST_CASE2();
  // vzext.vf4 / vzext.vf8 are not supported yet (tier 3)
  // TEST_CASE3();
  // TEST_CASE4();
  // TEST_CASE5();
  // TEST_CASE6();
  TEST_CASE7();
  TEST_CASE8();
  TEST_CASE9();
  TEST_CASE10();
  TEST_CASE11();
  TEST_CASE12();
  TEST_CASE13();
  // TEST_CASE14(); // BUG

  EXIT_CHECK();
}
