#include "bitset.h"
#include "unity.h"

void setUp(void) {}

void tearDown(void) {}

#define DEFINE_BITSET_SUITE(SUFFIX, TYPE, BITS, ALL_ONES)                      \
  static void test_##SUFFIX##_null_guards(void) {                              \
    b bit = 0;                                                                 \
    TEST_ASSERT_EQUAL_INT(1, gen_bitset_##SUFFIX##_set(NULL, 0));              \
    TEST_ASSERT_EQUAL_INT(1, gen_bitset_##SUFFIX##_reset(NULL, 0));            \
    TEST_ASSERT_EQUAL_INT(1, gen_bitset_##SUFFIX##_set_all(NULL));             \
    TEST_ASSERT_EQUAL_INT(1, gen_bitset_##SUFFIX##_reset_all(NULL));           \
    TEST_ASSERT_EQUAL_INT(1, gen_bitset_##SUFFIX##_get(NULL, 0, &bit));        \
    TYPE bs = 0;                                                               \
    TEST_ASSERT_EQUAL_INT(1, gen_bitset_##SUFFIX##_get(&bs, 0, NULL));         \
  }                                                                            \
                                                                               \
  static void test_##SUFFIX##_set_reset_single_bits(void) {                    \
    TYPE bs = 0;                                                               \
    TEST_ASSERT_EQUAL_INT(0, gen_bitset_##SUFFIX##_set(&bs, 0));               \
    TEST_ASSERT_EQUAL_UINT64((u64)((TYPE)1u << 0), (u64)bs);                   \
    TEST_ASSERT_EQUAL_INT(0, gen_bitset_##SUFFIX##_set(&bs, 0));               \
    TEST_ASSERT_EQUAL_UINT64((u64)((TYPE)1u << 0), (u64)bs);                   \
    TEST_ASSERT_EQUAL_INT(0, gen_bitset_##SUFFIX##_set(&bs, BITS - 1));        \
    TEST_ASSERT_EQUAL_UINT64(                                                  \
        (u64)(((TYPE)1u << (BITS - 1)) | ((TYPE)1u << 0)), (u64)bs);           \
    TEST_ASSERT_EQUAL_INT(0, gen_bitset_##SUFFIX##_reset(&bs, 0));             \
    TEST_ASSERT_EQUAL_UINT64((u64)((TYPE)1u << (BITS - 1)), (u64)bs);          \
    TEST_ASSERT_EQUAL_INT(0, gen_bitset_##SUFFIX##_reset(&bs, BITS - 1));      \
    TEST_ASSERT_EQUAL_UINT64(0, (u64)bs);                                      \
    TEST_ASSERT_EQUAL_INT(0, gen_bitset_##SUFFIX##_reset(&bs, 0));             \
    TEST_ASSERT_EQUAL_UINT64(0, (u64)bs);                                      \
  }                                                                            \
                                                                               \
  static void test_##SUFFIX##_out_of_range(void) {                             \
    TYPE bs = 0;                                                               \
    b bit = 0;                                                                 \
    TEST_ASSERT_EQUAL_INT(1, gen_bitset_##SUFFIX##_set(&bs, BITS));            \
    TEST_ASSERT_EQUAL_UINT64(0, (u64)bs);                                      \
    TEST_ASSERT_EQUAL_INT(0, gen_bitset_##SUFFIX##_set(&bs, 0));               \
    TEST_ASSERT_EQUAL_INT(1, gen_bitset_##SUFFIX##_reset(&bs, BITS));          \
    TEST_ASSERT_EQUAL_UINT64(1, (u64)bs);                                      \
    TEST_ASSERT_EQUAL_INT(1, gen_bitset_##SUFFIX##_get(&bs, BITS, &bit));      \
    TEST_ASSERT_EQUAL_INT(0, bit);                                             \
    TEST_ASSERT_EQUAL_UINT64(1, (u64)bs);                                      \
  }                                                                            \
                                                                               \
  static void test_##SUFFIX##_set_all_reset_all(void) {                        \
    TYPE bs = 0;                                                               \
    TEST_ASSERT_EQUAL_INT(0, gen_bitset_##SUFFIX##_set_all(&bs));              \
    TEST_ASSERT_EQUAL_UINT64((u64)(TYPE)(ALL_ONES), (u64)bs);                  \
    TEST_ASSERT_EQUAL_INT(0, gen_bitset_##SUFFIX##_set_all(&bs));              \
    TEST_ASSERT_EQUAL_UINT64((u64)(TYPE)(ALL_ONES), (u64)bs);                  \
    TEST_ASSERT_EQUAL_INT(0, gen_bitset_##SUFFIX##_reset_all(&bs));            \
    TEST_ASSERT_EQUAL_UINT64(0, (u64)bs);                                      \
    TEST_ASSERT_EQUAL_INT(0, gen_bitset_##SUFFIX##_reset_all(&bs));            \
    TEST_ASSERT_EQUAL_UINT64(0, (u64)bs);                                      \
  }                                                                            \
                                                                               \
  static void test_##SUFFIX##_get_reflects_state(void) {                       \
    TYPE bs = 0;                                                               \
    b bit = 1;                                                                 \
    TEST_ASSERT_EQUAL_INT(0, gen_bitset_##SUFFIX##_get(&bs, 0, &bit));         \
    TEST_ASSERT_EQUAL_INT(0, bit);                                             \
    TEST_ASSERT_EQUAL_INT(0, gen_bitset_##SUFFIX##_set(&bs, BITS - 1));        \
    TEST_ASSERT_EQUAL_INT(0, gen_bitset_##SUFFIX##_get(&bs, BITS - 1, &bit));  \
    TEST_ASSERT_EQUAL_INT(1, bit);                                             \
    TEST_ASSERT_EQUAL_INT(0, gen_bitset_##SUFFIX##_get(&bs, 0, &bit));         \
    TEST_ASSERT_EQUAL_INT(0, bit);                                             \
    TEST_ASSERT_EQUAL_UINT64((u64)((TYPE)1u << (BITS - 1)), (u64)bs);          \
  }                                                                            \
                                                                               \
  static void test_##SUFFIX##_every_bit_independent(void) {                    \
    for (u32 i = 0; i < BITS; ++i) {                                           \
      TYPE bs = 0;                                                             \
      b bit = 0;                                                               \
      TEST_ASSERT_EQUAL_INT(0, gen_bitset_##SUFFIX##_set(&bs, i));             \
      TEST_ASSERT_EQUAL_UINT64((u64)((TYPE)1u << i), (u64)bs);                 \
      TEST_ASSERT_EQUAL_INT(0, gen_bitset_##SUFFIX##_get(&bs, i, &bit));       \
      TEST_ASSERT_EQUAL_INT(1, bit);                                           \
      TEST_ASSERT_EQUAL_INT(0, gen_bitset_##SUFFIX##_reset(&bs, i));           \
      TEST_ASSERT_EQUAL_UINT64(0, (u64)bs);                                    \
    }                                                                          \
  }

#define RUN_BITSET_SUITE(SUFFIX)                                               \
  RUN_TEST(test_##SUFFIX##_null_guards);                                       \
  RUN_TEST(test_##SUFFIX##_set_reset_single_bits);                             \
  RUN_TEST(test_##SUFFIX##_out_of_range);                                      \
  RUN_TEST(test_##SUFFIX##_set_all_reset_all);                                 \
  RUN_TEST(test_##SUFFIX##_get_reflects_state);                                \
  RUN_TEST(test_##SUFFIX##_every_bit_independent)

DEFINE_BITSET_SUITE(8, bitset_8_T, 8, 0xff)
DEFINE_BITSET_SUITE(16, bitset_16_T, 16, 0xffff)
DEFINE_BITSET_SUITE(32, bitset_32_T, 32, 0xffffffff)
DEFINE_BITSET_SUITE(64, bitset_64_T, 64, 0xffffffffffffffff)

int main(void) {
  UNITY_BEGIN();
  RUN_BITSET_SUITE(8);
  RUN_BITSET_SUITE(16);
  RUN_BITSET_SUITE(32);
  RUN_BITSET_SUITE(64);
  return UNITY_END();
}
