/*
Copyright (c) 2026 Stanislav Brtna

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#include "sda_media.h"
sdaMedia sda_media[SDA_MEDIA_COUNT];

static uint32_t currentFid;

uint8_t getMediaI(uint32_t mediaId) {
  for (uint16_t i = 0; i < SDA_MEDIA_COUNT; i++) {
    if (sda_media[i].mediaId == mediaId && sda_media[i].valid)
      return i + 1;
  }

  return 0;
}

uint32_t createMedia(uint8_t type) {
  uint8_t emptySlot = 0;

  for (uint16_t i = 0; i < SDA_MEDIA_COUNT; i++) {
    if (sda_media[i].valid == 0) {
      emptySlot = i + 1;
    }
  }

  if (emptySlot == 0) {
    for (uint16_t i = 0; i < SDA_MEDIA_COUNT; i++) {
      if (sda_media[i].valid == 1 && sda_media[i].status == SDA_MEDIA_FINISHED) {
        emptySlot = i + 1;
      }
    }
  }

  if (emptySlot == 0) {
    for (uint16_t i = 0; i < SDA_MEDIA_COUNT; i++) {
      if (sda_media[i].valid == 1 && sda_media[i].status == SDA_MEDIA_STOPPED) {
        emptySlot = i + 1;
      }
    }
  }

  if (emptySlot) {
    emptySlot--;
    currentFid++;
    // Set media defaults
    sda_media[emptySlot].mediaId = currentFid;
    sda_media[emptySlot].valid = 1;
    sda_media[emptySlot].status = SDA_MEDIA_UNDEF;
    sda_media[emptySlot].mediaType = type;
    sda_media[emptySlot].pauseOnOutputChange = 0;
    return currentFid;
  }

  printf("%s: All media slots are occupied!\n", __FUNCTION__);
  for (uint16_t i = 0; i < SDA_MEDIA_COUNT; i++) {
    printf("slot: %u, state: %u, valid:%u\n", i, sda_media[i].status, sda_media[i].valid);
  }

  return 0;
}

void setMediaStatus(uint32_t mediaId, uint8_t status) {
  uint8_t mid = getMediaI(mediaId);
  if (mid == 0) {
    return;
  }
  mid--;

  sda_media[mid].status = status;
}

static uint8_t currentStatus;

uint32_t sda_media_play_type(uint8_t *fname, uint8_t type) {

#ifndef SDA_FEATURE_PCM_SOUND
  return 0;
#else
  uint32_t mid = createMedia(type);

  if (!mid) {
    sda_show_error_message("All media slots are occupied!");
    return 0;
  }

  sda_apply_media_volume(svpSGlobal.outputPCM, type);
  setMediaStatus(mid, SDA_MEDIA_PLAYBACK);
  sda_base_media_play(fname, mid);

  return mid;
#endif
}

uint8_t sda_media_stop(uint32_t fid) {
#ifndef SDA_FEATURE_PCM_SOUND
  return 0;
#else

  uint8_t i = getMediaI(fid);
  if (i == 0) {
    return 0;
  }
  i--;

  sda_media[i].status = SDA_MEDIA_STOPPED;

  sda_base_media_stop(fid);
  return 1;
#endif
}

uint32_t sda_media_play(uint8_t *fname) { return sda_media_play_type(fname, SDA_MEDIA_TYPE_MEDIA); }

uint8_t sda_media_seek(uint32_t seek_s, uint32_t fid) {
#ifndef SDA_FEATURE_PCM_SOUND
  return 0;
#else

  if (getMediaI(fid) == 0) {
    return 0;
  }

  sda_base_media_seek(seek_s, fid);

  return 1;
#endif
}

uint32_t sda_media_getPos(uint32_t fid) {
#ifndef SDA_FEATURE_PCM_SOUND
  return 0;
#else

  if (getMediaI(fid) == 0) {
    return 0;
  }

  return sda_base_media_getPos(fid);
#endif
}

uint8_t sda_media_getStatus(uint32_t fid) {
#ifndef SDA_FEATURE_PCM_SOUND
  return 0;
#else

  uint8_t i = getMediaI(fid);

  if (i == 0) {
    return 0;
  }
  i--;

  return sda_media[i].status;
#endif
}

uint8_t sda_media_getType(uint32_t fid) {
#ifndef SDA_FEATURE_PCM_SOUND
  return 0;
#else

  uint8_t i = getMediaI(fid);

  if (i == 0) {
    return 0;
  }
  i--;

  return sda_media[i].mediaType;
#endif
}

uint8_t sda_media_setStatus(uint32_t fid, uint8_t status) {
#ifndef SDA_FEATURE_PCM_SOUND
  return 0;
#else

  uint8_t i = getMediaI(fid);

  if (i == 0) {
    return 0;
  }
  i--;

  sda_media[i].status = status;

  return 1;
#endif
}

uint8_t sda_media_pause(uint8_t pause_on, uint32_t fid) {
#ifndef SDA_FEATURE_PCM_SOUND
  return 0;
#else
  if (getMediaI(fid) == 0) {
    return 0;
  }

  // status is changed in the base function
  sda_base_media_pause(pause_on, fid);
  return 1;
#endif
}

uint32_t sda_media_get() { return currentFid; }

void sda_media_finished_cb(uint32_t mediaId) {

  uint8_t i = getMediaI(mediaId);
  printf("%s: called: media id: %u, found: %u\n", __FUNCTION__, mediaId, i);
  if (i == 0) {
    return 0;
  }
  i--;

  sda_media[i].status = SDA_MEDIA_FINISHED;
}

void sda_media_abort_cb(uint32_t mediaId) {

  uint8_t i = getMediaI(mediaId);
  if (i == 0) {
    return 0;
  }
  i--;

  sda_media[i].valid = 0;
}