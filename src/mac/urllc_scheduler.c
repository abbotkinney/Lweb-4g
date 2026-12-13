#include "lweb_ran.h"
#include "lweb_dci21.h"
#include <string.h>

static bool grants_overlap(const lweb_pdsch_grant_t *a, const lweb_pdsch_grant_t *b)
{
  if (!a || !b || !a->active || !b->active) return false;
  uint32_t a_sym_end=(uint32_t)a->sym_start+a->num_syms;
  uint32_t b_sym_end=(uint32_t)b->sym_start+b->num_syms;
  uint32_t a_rb_end=(uint32_t)a->rb_start+a->rb_size;
  uint32_t b_rb_end=(uint32_t)b->rb_start+b->rb_size;
  return a->sym_start < b_sym_end && b->sym_start < a_sym_end &&
         a->rb_start < b_rb_end && b->rb_start < a_rb_end;
}

bool lweb_schedule_urllc_preemption(const lweb_pdsch_grant_t *embb_grants,
                                    size_t num_embb,
                                    const lweb_pdsch_grant_t *urllc_grant,
                                    const lweb_dl_preemption_cfg_t *cfg,
                                    uint16_t bwp_rb_size,
                                    uint8_t *out_dci21_bytes)
{
  if (!urllc_grant || !cfg || !out_dci21_bytes ||
      (num_embb && !embb_grants) || !urllc_grant->active ||
      urllc_grant->five_qi < 82 || urllc_grant->five_qi > 85 ||
      cfg->dci_payload_size < 14 || cfg->dci_payload_size > LWEB_DCI21_MAX_BITS ||
      cfg->position_in_dci > cfg->dci_payload_size - 14 ||
      urllc_grant->num_syms == 0 || urllc_grant->sym_start >= LWEB_MAX_SYMS_PER_SLOT ||
      (uint16_t)urllc_grant->sym_start + urllc_grant->num_syms > LWEB_MAX_SYMS_PER_SLOT ||
      urllc_grant->rb_size == 0 ||
      (uint32_t)urllc_grant->rb_start + urllc_grant->rb_size > bwp_rb_size) return false;

  bool collision=false;
  for (size_t i=0; i<num_embb; i++) {
    if (embb_grants[i].five_qi == 9 && grants_overlap(&embb_grants[i],urllc_grant)) {
      collision=true; break;
    }
  }
  if (!collision) return false;
  memset(out_dci21_bytes,0,(cfg->dci_payload_size+7U)/8U);
  lweb_build_dci21_bitmap(out_dci21_bytes,cfg->dci_payload_size,
      cfg->position_in_dci,cfg->is_set1,urllc_grant->sym_start,
      urllc_grant->num_syms,urllc_grant->rb_start,urllc_grant->rb_size,
      bwp_rb_size,LWEB_MAX_SYMS_PER_SLOT);
  return true;
}
