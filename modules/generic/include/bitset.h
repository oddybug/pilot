/**
 * @file
 * @brief A simple type to manage bitsets.
 */

#ifndef BITSET_H
#define BITSET_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef u8 bitset_8_T;
typedef u16 bitset_16_T;
typedef u32 bitset_32_T;
typedef u64 bitset_64_T;

/**
 * @brief Set the bit at position @p bitpos to 1.
 *
 * @param bitset Pointer to the bitset to modify.
 * @param bitpos Zero-based bit position to set (0..7).
 * @return 0 on success, 1 on error.
 */
s32 gen_bitset_8_set(bitset_8_T *bitset, u32 bitpos);

/**
 * @brief Reset the bit at position @p bitpos to 0.
 *
 * @param bitset Pointer to the bitset to modify.
 * @param bitpos Zero-based bit position to reset (0..7).
 * @return 0 on success, 1 on error.
 */
s32 gen_bitset_8_reset(bitset_8_T *bitset, u32 bitpos);

/**
 * @brief Set all bits in the bitset to 1.
 *
 * @param bitset Pointer to the bitset to modify.
 * @return 0 on success, 1 on error.
 */
s32 gen_bitset_8_set_all(bitset_8_T *bitset);

/**
 * @brief Reset all bits in the bitset to 0.
 *
 * @param bitset Pointer to the bitset to clear.
 * @return 0 on success, 1 on error.
 */
s32 gen_bitset_8_reset_all(bitset_8_T *bitset);

/**
 * @brief Get the bit value at position @p pos.
 *
 * @param bitset Pointer to the bitset to read.
 * @param pos    Zero-based bit position to read (0..7).
 * @param bit    Output pointer receiving the bit value (0 or 1).
 * @return 0 on success, 1 on error.
 */
s32 gen_bitset_8_get(const bitset_8_T *bitset, u32 bitpos, b *bit);

/**
 * @brief Set the bit at position @p bitpos to 1.
 *
 * @param bitset Pointer to the bitset to modify.
 * @param bitpos Zero-based bit position to set (0..15).
 * @return 0 on success, 1 on error.
 */
s32 gen_bitset_16_set(bitset_16_T *bitset, u32 bitpos);

/**
 * @brief Reset the bit at position @p bitpos to 0.
 *
 * @param bitset Pointer to the bitset to modify.
 * @param bitpos Zero-based bit position to reset (0..15).
 * @return 0 on success, 1 on error.
 */
s32 gen_bitset_16_reset(bitset_16_T *bitset, u32 bitpos);

/**
 * @brief Set all bits in the bitset to 1.
 *
 * @param bitset Pointer to the bitset to modify.
 * @return 0 on success, 1 on error.
 */
s32 gen_bitset_16_set_all(bitset_16_T *bitset);

/**
 * @brief Reset all bits in the bitset to 0.
 *
 * @param bitset Pointer to the bitset to clear.
 * @return 0 on success, 1 on error.
 */
s32 gen_bitset_16_reset_all(bitset_16_T *bitset);

/**
 * @brief Get the bit value at position @p pos.
 *
 * @param bitset Pointer to the bitset to read.
 * @param pos    Zero-based bit position to read (0..15).
 * @param bit    Output pointer receiving the bit value (0 or 1).
 * @return 0 on success, 1 on error.
 */
s32 gen_bitset_16_get(const bitset_16_T *bitset, u32 bitpos, b *bit);

/**
 * @brief Set the bit at position @p bitpos to 1.
 *
 * @param bitset Pointer to the bitset to modify.
 * @param bitpos Zero-based bit position to set (0..31).
 * @return 0 on success, 1 on error.
 */
s32 gen_bitset_32_set(bitset_32_T *bitset, u32 bitpos);

/**
 * @brief Reset the bit at position @p bitpos to 0.
 *
 * @param bitset Pointer to the bitset to modify.
 * @param bitpos Zero-based bit position to reset (0..31).
 * @return 0 on success, 1 on error.
 */
s32 gen_bitset_32_reset(bitset_32_T *bitset, u32 bitpos);

/**
 * @brief Set all bits in the bitset to 1.
 *
 * @param bitset Pointer to the bitset to modify.
 * @return 0 on success, 1 on error.
 */
s32 gen_bitset_32_set_all(bitset_32_T *bitset);

/**
 * @brief Reset all bits in the bitset to 0.
 *
 * @param bitset Pointer to the bitset to clear.
 * @return 0 on success, 1 on error.
 */
s32 gen_bitset_32_reset_all(bitset_32_T *bitset);

/**
 * @brief Get the bit value at position @p pos.
 *
 * @param bitset Pointer to the bitset to read.
 * @param pos    Zero-based bit position to read (0..31).
 * @param bit    Output pointer receiving the bit value (0 or 1).
 * @return 0 on success, 1 on error.
 */
s32 gen_bitset_32_get(const bitset_32_T *bitset, u32 bitpos, b *bit);

/**
 * @brief Set the bit at position @p bitpos to 1.
 *
 * @param bitset Pointer to the bitset to modify.
 * @param bitpos Zero-based bit position to set (0..63).
 * @return 0 on success, 1 on error.
 */
s32 gen_bitset_64_set(bitset_64_T *bitset, u32 bitpos);

/**
 * @brief Reset the bit at position @p bitpos to 0.
 *
 * @param bitset Pointer to the bitset to modify.
 * @param bitpos Zero-based bit position to reset (0..63).
 * @return 0 on success, 1 on error.
 */
s32 gen_bitset_64_reset(bitset_64_T *bitset, u32 bitpos);

/**
 * @brief Set all bits in the bitset to 1.
 *
 * @param bitset Pointer to the bitset to modify.
 * @return 0 on success, 1 on error.
 */
s32 gen_bitset_64_set_all(bitset_64_T *bitset);

/**
 * @brief Reset all bits in the bitset to 0.
 *
 * @param bitset Pointer to the bitset to clear.
 * @return 0 on success, 1 on error.
 */
s32 gen_bitset_64_reset_all(bitset_64_T *bitset);

/**
 * @brief Get the bit value at position @p pos.
 *
 * @param bitset Pointer to the bitset to read.
 * @param pos    Zero-based bit position to read (0..63).
 * @param bit    Output pointer receiving the bit value (0 or 1).
 * @return 0 on success, 1 on error.
 */
s32 gen_bitset_64_get(const bitset_64_T *bitset, u32 bitpos, b *bit);

#ifdef __cplusplus
}
#endif

#endif // !BITSET_H
