#ifndef LWEB_DCI21_H
#define LWEB_DCI21_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#define LWEB_DCI21_MAX_BITS 126
#define LWEB_POLAR_N_MAX    512

/* Experimental DCI 2_1 bitmap prototype; not yet 3GPP-conformance validated. */
void lweb_build_dci21_bitmap(uint8_t *out_bytes,
                             uint16_t total_dci_bits,
                             uint16_t position_in_dci,
                             bool is_set1,
                             uint8_t start_sym,
                             uint8_t num_syms,
                             uint16_t rb_start,
                             uint16_t rb_size,
                             uint16_t bwp_rb_size,
                             uint8_t ref_num_syms);

uint32_t lweb_crc24c_dci(const uint8_t *msg_bits, uint16_t num_bits, uint16_t rnti);

uint16_t lweb_polar_encode_dci(const uint8_t *dci_bytes,
                               uint16_t dci_bits,
                               uint16_t int_rnti,
                               uint8_t agg_level,
                               uint8_t *rate_matched_bits);

int lweb_polar_decode_dci(const int16_t *llr,
                          uint16_t dci_bits,
                          uint16_t int_rnti,
                          uint8_t agg_level,
                          uint8_t *decoded_dci_bytes);

#endif
