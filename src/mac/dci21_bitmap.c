#include "lweb_dci21.h"
#include <string.h>

static inline void set_bit_msb(uint8_t *buf, uint16_t bit_idx) {
  buf[bit_idx / 8] |= (uint8_t)(1U << (7 - (bit_idx % 8)));
}

void lweb_build_dci21_bitmap(uint8_t *out_bytes,
                             uint16_t total_dci_bits,
                             uint16_t position_in_dci,
                             bool is_set1,
                             uint8_t start_sym,
                             uint8_t num_syms,
                             uint16_t rb_start,
                             uint16_t rb_size,
                             uint16_t bwp_rb_size,
                             uint8_t ref_num_syms)
{
  if (!out_bytes || total_dci_bits == 0 || total_dci_bits > LWEB_DCI21_MAX_BITS ||
      position_in_dci > total_dci_bits || ref_num_syms == 0) return;

  uint16_t mask14 = 0;
  if (!is_set1) {
    for (int m = 0; m < 14; m++) {
      uint8_t grp_start = (uint8_t)((m * ref_num_syms) / 14);
      uint8_t grp_end = (uint8_t)(((m + 1) * ref_num_syms) / 14);
      if (grp_end == grp_start) grp_end = (uint8_t)(grp_start + 1);
      if (start_sym < grp_end && (start_sym + num_syms) > grp_start)
        mask14 |= (uint16_t)(1U << (13 - m));
    }
  } else {
    uint16_t bwp_mid = bwp_rb_size / 2;
    bool hits_lower = (rb_start < bwp_mid);
    bool hits_upper = ((uint32_t)rb_start + rb_size) > bwp_mid;
    for (int m = 0; m < 7; m++) {
      uint8_t grp_start = (uint8_t)((m * ref_num_syms) / 7);
      uint8_t grp_end = (uint8_t)(((m + 1) * ref_num_syms) / 7);
      if (grp_end == grp_start) grp_end = (uint8_t)(grp_start + 1);
      if (start_sym < grp_end && (start_sym + num_syms) > grp_start) {
        if (hits_lower) mask14 |= (uint16_t)(1U << (13 - (2 * m)));
        if (hits_upper) mask14 |= (uint16_t)(1U << (13 - (2 * m + 1)));
      }
    }
  }
  for (int i = 0; i < 14; i++) {
    uint16_t bit_pos = (uint16_t)(position_in_dci + i);
    if (bit_pos >= total_dci_bits) break;
    if (mask14 & (1U << (13 - i))) set_bit_msb(out_bytes, bit_pos);
  }
}
