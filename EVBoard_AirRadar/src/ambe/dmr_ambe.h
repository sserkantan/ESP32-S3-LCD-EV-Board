// EVBoard AirRadar: DMR AMBE+2 ses çözücüsü (OpenDMR / mbelib-neo, GPL-2.0)
#pragma once
#include <stdint.h>

// Tabloları ve durumu ayırır; bellek yoksa false (o zaman çözücü kullanılmaz).
bool dmrAmbeInit();
// Durumu ve FFT planını bırakır (bellek geri döner); yeniden kullanmadan önce dmrAmbeInit.
// Yalnızca çözmenin yapıldığı görevden çağrılır.
void dmrAmbeFree();
// Yeni konuşma: önceki konuşmadan kalan ses parametreleri silinir.
void dmrAmbeReset();
// 9 baytlık (72 bit) bir AMBE+2 çerçevesini, DMR'ın havadaki (serpiştirilmiş) bit sırasıyla alır;
// 160 örnek (20 ms, 8 kHz, 16 bit) ses yazar. C0+C1 bloklarında düzeltilen bit sayısını döner (0-6).
int dmrAmbeDecodeAir(const uint8_t air[9], int16_t pcm[160]);
