// EVBoard AirRadar: DMR AMBE+2 ses çözücüsü.
// Çözücü mbelib-neo'dur (Golay C0+C1 ECC, uyarlamalı yumuşatma, çerçeve tekrarı ve sessizleştirme dahil). Lisans: GPL-2.0 (LICENSE, CREDITS).
// Havadaki bit sırasından DVSI sırasına çevirme tabloları DSD'den (rW, rX, rY, rZ).
#include "dmr_ambe.h"
#include <string.h>
#include <stdlib.h>
#ifdef ESP_PLATFORM
#include <esp_heap_caps.h>
#endif
#include "mbelib.h"

extern "C" int ambe2450_prepare(void);
extern "C" int mbe_prepareFftPlan(void);
extern "C" void mbe_releaseFftPlan(void);

struct AmbeParms {
  mbe_parms cur;
  mbe_parms prev;
  mbe_parms prevEnh;
};

static AmbeParms* ambeParms = nullptr;

static const uint8_t rW[36] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,2,0,2,0,2,0,2,0,2,0,2,0,2};
static const uint8_t rX[36] = {23,10,22,9,21,8,20,7,19,6,18,5,17,4,16,3,15,2,14,1,13,0,12,10,11,9,10,8,9,7,8,6,7,5,6,4};
static const uint8_t rY[36] = {0,2,0,2,0,2,0,2,0,3,0,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3};
static const uint8_t rZ[36] = {5,3,4,2,3,1,2,0,1,13,0,12,22,11,21,10,20,9,19,8,18,7,17,6,16,5,15,4,14,3,13,2,12,1,11,0};

static AmbeParms* allocAmbeParms() {
#ifdef ESP_PLATFORM
  // Keep hot 50 Hz synthesis state in internal SRAM so AMBE decoding does not contend with RGB LCD PSRAM DMA.
  AmbeParms* p = (AmbeParms*)heap_caps_calloc(1, sizeof(AmbeParms), MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  if (p) return p;
  p = (AmbeParms*)heap_caps_calloc(1, sizeof(AmbeParms), MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  if (p) return p;
#endif
  return (AmbeParms*)calloc(1, sizeof(AmbeParms));
}

bool dmrAmbeInit() {
  if (ambeParms) return true;
  if (!ambe2450_prepare()) return false;
  ambeParms = allocAmbeParms();
  if (!ambeParms) {
    dmrAmbeFree();
    return false;
  }
  mbe_initMbeParms(&ambeParms->cur, &ambeParms->prev, &ambeParms->prevEnh);
  return true;
}

void dmrAmbeFree() {
  mbe_releaseFftPlan();                                 // (iç bellekteki FFT planı)
  if (ambeParms) {
    free(ambeParms);
    ambeParms = nullptr;                                // (PSRAM'deki kosinüs tabloları kalır, yeniden hesaplanmaz)
  }
}

void dmrAmbeReset() {
  if (ambeParms) mbe_initMbeParms(&ambeParms->cur, &ambeParms->prev, &ambeParms->prevEnh);
}

int dmrAmbeDecodeAir(const uint8_t air[9], int16_t pcm[160]) {
  if (!air || !pcm) return 0;
  if (!ambeParms) {
    memset(pcm, 0, 160 * sizeof(int16_t));
    return 0;
  }
  // Havadaki sıradan C0..C3 bloklarına (mbelib ambe_fr düzeni: her satırda en anlamlı bit sonda)
  char ambe_fr[4][24];
  memset(ambe_fr, 0, sizeof(ambe_fr));
  for (int i = 0; i < 36; i++) {
    ambe_fr[rW[i]][rX[i]] = (char)((air[(2 * i) >> 3] >> (7 - ((2 * i) & 7))) & 1);
    ambe_fr[rY[i]][rZ[i]] = (char)((air[(2 * i + 1) >> 3] >> (7 - ((2 * i + 1) & 7))) & 1);
  }
  char ambe_d[49];
  memset(ambe_d, 0, sizeof(ambe_d));
  int errs = 0, errs2 = 0;
  char err_str[64] = {0};
  mbe_processAmbe3600x2450Frame(pcm, &errs, &errs2, err_str, ambe_fr, ambe_d,
                                &ambeParms->cur, &ambeParms->prev, &ambeParms->prevEnh, 3);
  return errs2;
}
