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

#ifndef SDA_MEDIA_H
#define SDA_MEDIA_H

#define SDA_MEDIA_UNDEF 0
#define SDA_MEDIA_PLAYBACK 1
#define SDA_MEDIA_PAUSED 2
#define SDA_MEDIA_STOPPED 3
#define SDA_MEDIA_FINISHED 4

#define SDA_MEDIA_TYPE_MEDIA 0
#define SDA_MEDIA_TYPE_NOTIF 1

#define SDA_MEDIA_COUNT 5

#include "../SDA_OS.h"

typedef struct {
  uint32_t mediaId;
  uint8_t status;
  uint8_t mediaType; // TODO: Enum?
  uint8_t valid;
  uint8_t pauseOnOutputChange;
} sdaMedia;


uint32_t  sda_media_play(uint8_t* fname);
uint32_t  sda_media_play_type(uint8_t *fname, uint8_t type);
uint8_t   sda_media_stop(uint32_t fid);
uint8_t   sda_media_seek(uint32_t seek_s, uint32_t fid);
uint32_t  sda_media_getPos(uint32_t fid);
uint8_t   sda_media_pause(uint8_t pause_on, uint32_t fid);
uint32_t  sda_media_get();
uint8_t   sda_media_getStatus(uint32_t fid);
uint8_t   sda_media_setStatus(uint32_t fid, uint8_t status);
uint8_t   sda_media_getType(uint32_t fid);

// internal callbacks
void sda_media_finished_cb(uint32_t mediaId);
void sda_media_abort_cb(uint32_t mediaId);

#endif