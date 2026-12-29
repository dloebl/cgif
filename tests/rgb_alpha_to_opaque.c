#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>

#include "cgif.h"

#define WIDTH  2
#define HEIGHT 1

typedef struct {
  uint8_t aData[1024];
  size_t  numBytes;
} Output;

static int writeFn(void* pContext, const uint8_t* pData, const size_t numBytes) {
  Output* pOut = (Output*)pContext;
  if(numBytes > sizeof(pOut->aData) - pOut->numBytes) {
    return -1;
  }
  memcpy(pOut->aData + pOut->numBytes, pData, numBytes);
  pOut->numBytes += numBytes;
  return 0;
}

/* count the frames in the GIF: there is one Graphic Control Extension per frame */
static int countFrames(const Output* pOut) {
  const uint8_t aGraphicExt[] = { 0x21, 0xF9, 0x04 };
  int numFrames = 0;
  for(size_t i = 0; i + sizeof(aGraphicExt) <= pOut->numBytes; ++i) {
    if(memcmp(pOut->aData + i, aGraphicExt, sizeof(aGraphicExt)) == 0) {
      ++numFrames;
    }
  }
  return numFrames;
}

/* A pixel turns from transparent to opaque, while its RGB values stay the same.
   The second frame differs from the first one and must not be dropped. */
int main(void) {
  CGIFrgb*            pGIF;
  CGIFrgb_Config      gConfig = {0};
  CGIFrgb_FrameConfig fConfig = {0};
  Output              output  = {0};
  cgif_result         r;
  uint8_t aFrame1[] = { 0xFF, 0x00, 0x00, 0x00,  0x00, 0xFF, 0x00, 0xFF }; // transparent, green
  uint8_t aFrame2[] = { 0xFF, 0x00, 0x00, 0xFF,  0x00, 0xFF, 0x00, 0xFF }; // red, green

  gConfig.pWriteFn = writeFn;
  gConfig.pContext = &output;
  gConfig.width    = WIDTH;
  gConfig.height   = HEIGHT;
  pGIF = cgif_rgb_newgif(&gConfig);
  if(pGIF == NULL) {
    fputs("failed to create new GIF via cgif_rgb_newgif()\n", stderr);
    return 1;
  }
  fConfig.fmtChan    = CGIF_CHAN_FMT_RGBA;
  fConfig.delay      = 50;
  fConfig.pImageData = aFrame1;
  cgif_rgb_addframe(pGIF, &fConfig);
  fConfig.pImageData = aFrame2;
  cgif_rgb_addframe(pGIF, &fConfig);
  r = cgif_rgb_close(pGIF);
  if(r != CGIF_OK) {
    fprintf(stderr, "failed to create GIF. error code: %d\n", r);
    return 2;
  }
  if(countFrames(&output) != 2) {
    fprintf(stderr, "expected 2 frames, got: %d\n", countFrames(&output));
    return 3;
  }
  return 0;
}
