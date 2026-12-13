#include "lweb_dci21.h"
#include "lweb_ran.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
  lweb_dl_preemption_cfg_t cfg={.int_rnti=0x1234,.is_set1=false,
    .dci_payload_size=14,.serving_cell_id=0,.position_in_dci=0,
    .search_space_id=3,.coreset_id=1};
  uint8_t per[16]={0};
  assert(lweb_encode_per_downlink_preemption(&cfg,per,sizeof(per))==6);

  lweb_pdsch_grant_t embb={.rnti=0x4601,.rb_start=0,.rb_size=106,
    .sym_start=0,.num_syms=14,.five_qi=9,.active=true};
  lweb_pdsch_grant_t urllc={.rnti=0x4602,.rb_start=10,.rb_size=20,
    .sym_start=0,.num_syms=2,.five_qi=82,.active=true};
  uint8_t dci[16]={0};
  assert(lweb_schedule_urllc_preemption(&embb,1,&urllc,&cfg,106,dci));
  assert(dci[0]==0xC0);

  lweb_c16_t *grid[1];
  grid[0]=calloc(14U*2048U,sizeof(lweb_c16_t));
  assert(grid[0]);
  for(size_t i=0;i<14U*2048U;i++){grid[0][i].r=100;grid[0][i].i=-100;}
  lweb_puncture_ofdm_grid(grid,1,2048,0,0,106,dci,0,false,&urllc);
  assert(grid[0][0].r==0 && grid[0][0].i==0);
  assert(grid[0][12U*12U].r==100 && grid[0][12U*12U].i==-100);
  assert(grid[0][4U*2048U].r==100);
  free(grid[0]);
  puts("PASS: Module 2/3 prototype unit tests.");
  return 0;
}
