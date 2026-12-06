#include "bitset.h"

#include "log.h"

static s32 bitset_mask_u64(u32 bitpos, u32 max_bits, u64 *out_mask) {
  if (!out_mask || bitpos >= max_bits) {
    ERROR("Could not create a bitmask for bitset");
    return 1;
  }
  *out_mask = (u64)1u << bitpos;
  return 0;
}

static s32 valid_bitset_8(const bitset_8_T *bitset, u32 bitpos) {
  if (!bitset) {
    ERROR("Can not set NULL pointer bitset.\n");
    return 1;
  }
  if (bitpos > 7u) {
    ERROR("Bitpos is too big for bitset_8_T.\n");
    return 1;
  }
  return 0;
}

s32 gen_bitset_8_set(bitset_8_T *bitset, u32 bitpos) {

  if (valid_bitset_8(bitset, bitpos)) {
    return 1;
  }

  u64 mask;
  s32 err = bitset_mask_u64(bitpos, 8, &mask);
  if (err)
    return 1;

  *bitset |= (bitset_8_T)mask;

  return 0;
};

s32 gen_bitset_8_reset(bitset_8_T *bitset, u32 bitpos) {

  if (valid_bitset_8(bitset, bitpos)) {
    return 1;
  }

  u64 mask;
  s32 err = bitset_mask_u64(bitpos, 8, &mask);
  if (err)
    return 1;

  *bitset &= (bitset_8_T)(~mask);

  return 0;
};

s32 gen_bitset_8_set_all(bitset_8_T *bitset) {
  if (valid_bitset_8(bitset, 0)) {
    return 1;
  }

  *bitset = (bitset_8_T)0xff;
  return 0;
};

s32 gen_bitset_8_reset_all(bitset_8_T *bitset) {
  if (valid_bitset_8(bitset, 0)) {
    return 1;
  }

  *bitset = (bitset_8_T)0x00;
  return 0;
};

s32 gen_bitset_8_get(const bitset_8_T *bitset, u32 bitpos, b *bit) {

  if (valid_bitset_8(bitset, bitpos)) {
    return 1;
  }
  if (!bit) {
    ERROR("Can not get bit into NULL pointer.\n");
    return 1;
  }

  u64 mask;
  s32 err = bitset_mask_u64(bitpos, 8, &mask);
  if (err)
    return 1;

  *bit = (*bitset) & (bitset_8_T)mask ? 1 : 0;

  return 0;
};

static s32 valid_bitset_16(const bitset_16_T *bitset, u32 bitpos) {
  if (!bitset) {
    ERROR("Can not set NULL pointer bitset.\n");
    return 1;
  }
  if (bitpos > 15u) {
    ERROR("Bitpos is too big for bitset_16_T.\n");
    return 1;
  }
  return 0;
}

s32 gen_bitset_16_set(bitset_16_T *bitset, u32 bitpos) {

  if (valid_bitset_16(bitset, bitpos)) {
    return 1;
  }

  u64 mask;
  s32 err = bitset_mask_u64(bitpos, 16, &mask);
  if (err)
    return 1;

  *bitset |= (bitset_16_T)mask;

  return 0;
};

s32 gen_bitset_16_reset(bitset_16_T *bitset, u32 bitpos) {

  if (valid_bitset_16(bitset, bitpos)) {
    return 1;
  }

  u64 mask;
  s32 err = bitset_mask_u64(bitpos, 16, &mask);
  if (err)
    return 1;

  *bitset &= (bitset_16_T)(~mask);

  return 0;
};

s32 gen_bitset_16_set_all(bitset_16_T *bitset) {
  if (valid_bitset_16(bitset, 0)) {
    return 1;
  }

  *bitset = (bitset_16_T)0xffff;
  return 0;
};

s32 gen_bitset_16_reset_all(bitset_16_T *bitset) {
  if (valid_bitset_16(bitset, 0)) {
    return 1;
  }

  *bitset = (bitset_16_T)0x0000;
  return 0;
};

s32 gen_bitset_16_get(const bitset_16_T *bitset, u32 bitpos, b *bit) {

  if (valid_bitset_16(bitset, bitpos)) {
    return 1;
  }
  if (!bit) {
    ERROR("Can not get bit into NULL pointer.\n");
    return 1;
  }

  u64 mask;
  s32 err = bitset_mask_u64(bitpos, 16, &mask);
  if (err)
    return 1;

  *bit = (*bitset) & (bitset_16_T)mask ? 1 : 0;

  return 0;
};

static s32 valid_bitset_32(const bitset_32_T *bitset, u32 bitpos) {
  if (!bitset) {
    ERROR("Can not set NULL pointer bitset.\n");
    return 1;
  }
  if (bitpos > 31u) {
    ERROR("Bitpos is too big for bitset_32_T.\n");
    return 1;
  }
  return 0;
}

s32 gen_bitset_32_set(bitset_32_T *bitset, u32 bitpos) {

  if (valid_bitset_32(bitset, bitpos)) {
    return 1;
  }

  u64 mask;
  s32 err = bitset_mask_u64(bitpos, 32, &mask);
  if (err)
    return 1;

  *bitset |= (bitset_32_T)mask;

  return 0;
};

s32 gen_bitset_32_reset(bitset_32_T *bitset, u32 bitpos) {

  if (valid_bitset_32(bitset, bitpos)) {
    return 1;
  }

  u64 mask;
  s32 err = bitset_mask_u64(bitpos, 32, &mask);
  if (err)
    return 1;

  *bitset &= (bitset_32_T)(~mask);

  return 0;
};

s32 gen_bitset_32_set_all(bitset_32_T *bitset) {
  if (valid_bitset_32(bitset, 0)) {
    return 1;
  }

  *bitset = (bitset_32_T)0xffffffff;
  return 0;
};

s32 gen_bitset_32_reset_all(bitset_32_T *bitset) {
  if (valid_bitset_32(bitset, 0)) {
    return 1;
  }

  *bitset = (bitset_32_T)0x00000000;
  return 0;
};

s32 gen_bitset_32_get(const bitset_32_T *bitset, u32 bitpos, b *bit) {

  if (valid_bitset_32(bitset, bitpos)) {
    return 1;
  }
  if (!bit) {
    ERROR("Can not get bit into NULL pointer.\n");
    return 1;
  }

  u64 mask;
  s32 err = bitset_mask_u64(bitpos, 32, &mask);
  if (err)
    return 1;

  *bit = (*bitset) & (bitset_32_T)mask ? 1 : 0;

  return 0;
};

static s32 valid_bitset_64(const bitset_64_T *bitset, u32 bitpos) {
  if (!bitset) {
    ERROR("Can not set NULL pointer bitset.\n");
    return 1;
  }
  if (bitpos > 63u) {
    ERROR("Bitpos is too big for bitset_64_T.\n");
    return 1;
  }
  return 0;
}

s32 gen_bitset_64_set(bitset_64_T *bitset, u32 bitpos) {

  if (valid_bitset_64(bitset, bitpos)) {
    return 1;
  }

  u64 mask;
  s32 err = bitset_mask_u64(bitpos, 64, &mask);
  if (err)
    return 1;

  *bitset |= (bitset_64_T)mask;

  return 0;
};

s32 gen_bitset_64_reset(bitset_64_T *bitset, u32 bitpos) {

  if (valid_bitset_64(bitset, bitpos)) {
    return 1;
  }

  u64 mask;
  s32 err = bitset_mask_u64(bitpos, 64, &mask);
  if (err)
    return 1;

  *bitset &= (bitset_64_T)(~mask);

  return 0;
};

s32 gen_bitset_64_set_all(bitset_64_T *bitset) {
  if (valid_bitset_64(bitset, 0)) {
    return 1;
  }

  *bitset = (bitset_64_T)0xffffffffffffffff;
  return 0;
};

s32 gen_bitset_64_reset_all(bitset_64_T *bitset) {
  if (valid_bitset_64(bitset, 0)) {
    return 1;
  }

  *bitset = (bitset_64_T)0x0000000000000000;
  return 0;
};

s32 gen_bitset_64_get(const bitset_64_T *bitset, u32 bitpos, b *bit) {

  if (valid_bitset_64(bitset, bitpos)) {
    return 1;
  }
  if (!bit) {
    ERROR("Can not get bit into NULL pointer.\n");
    return 1;
  }

  u64 mask;
  s32 err = bitset_mask_u64(bitpos, 64, &mask);
  if (err)
    return 1;

  *bit = (*bitset) & (bitset_64_T)mask ? 1 : 0;

  return 0;
};
