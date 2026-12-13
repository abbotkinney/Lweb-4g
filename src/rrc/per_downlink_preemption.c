#include "lweb_ran.h"
#include <string.h>

typedef struct { uint8_t *buf; size_t max_bytes; size_t bit_pos; } per_writer_t;
static bool per_put_bits(per_writer_t *w,uint32_t val,uint8_t nbits)
{
  if(!w||nbits>32||w->bit_pos+nbits>w->max_bytes*8U) return false;
  for(int i=(int)nbits-1;i>=0;i--) {
    if((val>>i)&1U) w->buf[w->bit_pos/8U]|=(uint8_t)(1U<<(7U-(w->bit_pos%8U)));
    w->bit_pos++;
  }
  return true;
}

/* Initial UPER layout hypothesis for a single serving-cell entry.
 * This is a prototype encoder, not a verified TS 38.331 ASN.1 implementation.
 * Confirm exact ASN.1 constraints, optional/extension bits and list bounds
 * against the target 3GPP release before interoperability use. */
size_t lweb_encode_per_downlink_preemption(const lweb_dl_preemption_cfg_t *cfg,
                                            uint8_t *per_buf,size_t max_buf_len)
{
  if(!cfg||!per_buf||cfg->dci_payload_size>126||cfg->serving_cell_id>31||
     cfg->position_in_dci>125||cfg->dci_payload_size<14||
     cfg->position_in_dci+14U>cfg->dci_payload_size) return 0;
  memset(per_buf,0,max_buf_len);
  per_writer_t w={.buf=per_buf,.max_bytes=max_buf_len,.bit_pos=0};
  if(!per_put_bits(&w,0,1) ||
     !per_put_bits(&w,cfg->int_rnti,16) ||
     !per_put_bits(&w,cfg->is_set1?1U:0U,1) ||
     !per_put_bits(&w,cfg->dci_payload_size,7) ||
     !per_put_bits(&w,0,5) ||
     !per_put_bits(&w,cfg->serving_cell_id,5) ||
     !per_put_bits(&w,cfg->position_in_dci,7)) return 0;
  return (w.bit_pos+7U)/8U;
}
