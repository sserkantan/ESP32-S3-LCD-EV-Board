// EVBoard AirRadar: DMR AMBE+2 ses çözücüsü.
// OpenDMR'ın (github.com/MW0MWZ/OpenDMR) çözme yolu; çözücü mbelib-neo'dur. Lisans: GPL-2.0 (LICENSE, CREDITS).
// Havadaki bit sırasından DVSI sırasına çevirme tabloları DSD'den (rW, rX, rY, rZ).
#include "dmr_ambe.h"
#include <string.h>
#include <stdlib.h>
#include "mbelib.h"
#include "cgolay24128.h"

extern "C" int ambe2450_prepare(void);
extern "C" void mbe_releaseFftPlan(void);

static mbe_parms* ambeParms = nullptr;                  // cur, prev, prev_enhanced

static const uint8_t rW[36] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,2,0,2,0,2,0,2,0,2,0,2,0,2};
static const uint8_t rX[36] = {23,10,22,9,21,8,20,7,19,6,18,5,17,4,16,3,15,2,14,1,13,0,12,10,11,9,10,8,9,7,8,6,7,5,6,4};
static const uint8_t rY[36] = {0,2,0,2,0,2,0,2,0,3,0,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3};
static const uint8_t rZ[36] = {5,3,4,2,3,1,2,0,1,13,0,12,22,11,21,10,20,9,19,8,18,7,17,6,16,5,15,4,14,3,13,2,12,1,11,0};

bool dmrAmbeInit() {
  if (ambeParms) return true;
  if (!ambe2450_prepare()) return false;
  ambeParms = (mbe_parms*)calloc(3, sizeof(mbe_parms));
  if (!ambeParms) return false;
  mbe_initMbeParms(&ambeParms[0], &ambeParms[1], &ambeParms[2]);
  return true;
}

void dmrAmbeFree() {
  mbe_releaseFftPlan();                                 // (iç bellekteki FFT planı)
  free(ambeParms);
  ambeParms = nullptr;                                  // (PSRAM'deki kosinüs tabloları kalır, yeniden hesaplanmaz)
}

void dmrAmbeReset() {
  if (ambeParms) mbe_initMbeParms(&ambeParms[0], &ambeParms[1], &ambeParms[2]);
}

static uint32_t prngMask23(uint32_t aOrig) {             // B bloğunun karıştırma maskesi
  uint16_t pr[24];
  pr[0] = (uint16_t)(16U * aOrig);
  for (int i = 1; i < 24; i++) pr[i] = (uint16_t)((173U * (uint32_t)pr[i - 1] + 13849U) % 65536U);
  uint32_t mask = 0;
  for (int i = 1; i <= 23; i++) if (pr[i] / 32768U) mask |= (1U << (23 - i));
  return mask;
}

int dmrAmbeDecodeAir(const uint8_t air[9], int16_t pcm[160]) {
  // Havadaki sıradan C0..C3 bloklarına (mbelib ambe_fr düzeni: her satırda en anlamlı bit sonda)
  char fr[4][24];
  memset(fr, 0, sizeof(fr));
  for (int i = 0; i < 36; i++) {
    fr[rW[i]][rX[i]] = (air[(2 * i) >> 3] >> (7 - ((2 * i) & 7))) & 1;
    fr[rY[i]][rZ[i]] = (air[(2 * i + 1) >> 3] >> (7 - ((2 * i + 1) & 7))) & 1;
  }
  uint32_t a = 0, b = 0, c = 0;
  for (int j = 23; j >= 0; j--) a = (a << 1) | (uint32_t)fr[0][j];
  for (int j = 22; j >= 0; j--) b = (b << 1) | (uint32_t)fr[1][j];
  for (int j = 10; j >= 0; j--) c = (c << 1) | (uint32_t)fr[2][j];
  for (int j = 13; j >= 0; j--) c = (c << 1) | (uint32_t)fr[3][j];
  const uint32_t aOrig = CGolay24128::decode24128(a);
  const int errs = __builtin_popcount(a ^ CGolay24128::encode24128(aOrig));
  const uint32_t bOrig = CGolay24128::decode23127(b ^ prngMask23(aOrig));
  char d[49];
  for (int i = 0; i < 12; i++) d[i] = (char)((aOrig >> (11 - i)) & 1);
  for (int i = 0; i < 12; i++) d[12 + i] = (char)((bOrig >> (11 - i)) & 1);
  for (int i = 0; i < 25; i++) d[24 + i] = (char)((c >> (24 - i)) & 1);
  int e1 = 0, e2 = 0;
  char es[64] = {0};
  mbe_processAmbe2450Data(pcm, &e1, &e2, es, d, &ambeParms[0], &ambeParms[1], &ambeParms[2], 3);
  return errs;
}
