#pragma once
#include <stddef.h>
#include <stdint.h>

namespace cam {
extern bool ok;
extern bool httpdOk;
extern bool psram;
extern int initErr;
extern uint32_t fbOkCount;
extern uint32_t fbFailCount;
extern size_t lastLen;
bool begin();
void stopStream();
bool setOrientation(bool vflip, bool hmirror);
bool captureCopy(uint8_t** outBuf, size_t* outLen, bool colorbar = false);
}  // namespace cam
