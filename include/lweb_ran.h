#ifndef LWEB_RAN_H
#define LWEB_RAN_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#define LWEB_MAX_SYMS_PER_SLOT 14
#define LWEB_SUBCARRIERS_PER_RB 12

typedef struct { int16_t r; int16_t i; } lweb_c16_t;
typedef struct {
  uint16_t rnti, rb_start, rb_size;
  uint8_t sym_start, num_syms, five_qi;
  bool active;
} lweb_pdsch_grant_t;
typedef struct {
  uint16_t int_rnti;
  bool is_set1;
  uint16_t dci_payload_size, serving_cell_id, position_in_dci;
  uint8_t search_space_id, coreset_id;
} lweb_dl_preemption_cfg_t;

/* Experimental scheduling/RE-grid APIs; not yet 3GPP-conformance validated. */
bool lweb_schedule_urllc_preemption(const lweb_pdsch_grant_t *embb_grants,
                                    size_t num_embb,
                                    const lweb_pdsch_grant_t *urllc_grant,
                                    const lweb_dl_preemption_cfg_t *cfg,
                                    uint16_t bwp_rb_size,
                                    uint8_t *out_dci21_bytes);
void lweb_puncture_ofdm_grid(lweb_c16_t **tx_grid, uint8_t num_antennas,
                             uint16_t fft_size, uint16_t first_carrier_offset,
                             uint16_t bwp_rb_start, uint16_t bwp_rb_size,
                             const uint8_t *dci21_bytes, uint16_t position_in_dci,
                             bool is_set1, const lweb_pdsch_grant_t *urllc_grant);
size_t lweb_encode_per_downlink_preemption(const lweb_dl_preemption_cfg_t *cfg,
                                            uint8_t *per_buf, size_t max_buf_len);
#endif
