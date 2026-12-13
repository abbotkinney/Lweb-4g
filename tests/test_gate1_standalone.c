#include "lweb_dci21.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
  const uint16_t int_rnti = 0x1234;
  const uint16_t dci_bits = 14;
  const uint8_t agg_lvl = 4;

  uint8_t tx_dci[16] = {0};
  lweb_build_dci21_bitmap(tx_dci, dci_bits, 0, false, 0, 2, 0, 50, 106, 14);
  assert(tx_dci[0] == 0xC0 && tx_dci[1] == 0x00);

  uint8_t rm_bits[1728] = {0};
  uint16_t E = lweb_polar_encode_dci(tx_dci, dci_bits, int_rnti, agg_lvl, rm_bits);
  assert(E == 432);

  int16_t llr[1728] = {0};
  for (uint16_t i = 0; i < E; i++) llr[i] = rm_bits[i] ? -127 : 127;

  uint8_t rx_dci[16] = {0};
  int rc = lweb_polar_decode_dci(llr, dci_bits, int_rnti, agg_lvl, rx_dci);
  printf("GATE 1 CLEAN-ROOM LOOPBACK: rc=%d | tx[0..1]=%02x %02x | rx[0..1]=%02x %02x\n",
         rc, tx_dci[0], tx_dci[1], rx_dci[0], rx_dci[1]);
  assert(rc == 0);
  assert(memcmp(tx_dci, rx_dci, 2) == 0);
  assert(lweb_polar_decode_dci(llr, dci_bits, 0x9999, agg_lvl, rx_dci) != 0);
  puts("PASS: experimental standalone loopback prototype.");
  return 0;
}
