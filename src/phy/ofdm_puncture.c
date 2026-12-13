#include "lweb_ran.h"

static uint16_t extract_mask14_msb(const uint8_t *bytes, uint16_t pos)
{
  uint16_t mask=0;
  for (int i=0;i<14;i++) {
    uint16_t bit_idx=(uint16_t)(pos+i);
    uint8_t bit=(uint8_t)((bytes[bit_idx/8]>>(7-(bit_idx%8)))&1U);
    if(bit) mask|=(uint16_t)(1U<<(13-i));
  }
  return mask;
}

void lweb_puncture_ofdm_grid(lweb_c16_t **tx_grid,uint8_t num_antennas,
                             uint16_t fft_size,uint16_t first_carrier_offset,
                             uint16_t bwp_rb_start,uint16_t bwp_rb_size,
                             const uint8_t *dci21_bytes,uint16_t position_in_dci,
                             bool is_set1,const lweb_pdsch_grant_t *urllc_grant)
{
  if(!tx_grid || !num_antennas || !fft_size || !bwp_rb_size || !dci21_bytes) return;
  uint16_t mask14=extract_mask14_msb(dci21_bytes,position_in_dci);
  if(!mask14) return;
  uint32_t bwp_end=(uint32_t)bwp_rb_start+bwp_rb_size;
  uint16_t bwp_mid=(uint16_t)(bwp_rb_start+bwp_rb_size/2U);
  for(uint8_t sym=0;sym<LWEB_MAX_SYMS_PER_SLOT;sym++) {
    bool blank_lower=false,blank_upper=false;
    if(!is_set1) {
      unsigned m=(sym*14U)/LWEB_MAX_SYMS_PER_SLOT;
      if(mask14&(1U<<(13U-m))) blank_lower=blank_upper=true;
    } else {
      unsigned m=(sym*7U)/LWEB_MAX_SYMS_PER_SLOT;
      if(mask14&(1U<<(13U-2U*m))) blank_lower=true;
      if(mask14&(1U<<(12U-2U*m))) blank_upper=true;
    }
    if(!blank_lower&&!blank_upper) continue;
    uint32_t rb_begin=blank_lower?bwp_rb_start:bwp_mid;
    uint32_t rb_end=blank_upper?bwp_end:bwp_mid;
    bool urllc_sym=urllc_grant&&urllc_grant->active&&
      sym>=urllc_grant->sym_start&&
      sym<(uint16_t)urllc_grant->sym_start+urllc_grant->num_syms;
    for(uint8_t ant=0;ant<num_antennas;ant++) {
      if(!tx_grid[ant]) continue;
      lweb_c16_t *row=&tx_grid[ant][(size_t)sym*fft_size];
      for(uint32_t rb=rb_begin;rb<rb_end;rb++) {
        if(urllc_sym&&rb>=urllc_grant->rb_start&&
           rb<(uint32_t)urllc_grant->rb_start+urllc_grant->rb_size) continue;
        uint32_t sc_base=(first_carrier_offset+rb*LWEB_SUBCARRIERS_PER_RB)%fft_size;
        for(uint8_t sc=0;sc<LWEB_SUBCARRIERS_PER_RB;sc++) {
          uint32_t idx=(sc_base+sc)%fft_size;
          row[idx].r=0; row[idx].i=0;
        }
      }
    }
  }
}
