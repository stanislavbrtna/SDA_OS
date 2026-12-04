#include "sda_jpg.h"
#include "tjpgd.h"

#if defined(STM32F407xx) || defined(STM32H743xx)
typedef struct {
  svp_file *file;
  int16_t x;
  int16_t y;
  int16_t scale;
} JpegDevice;
#endif

__attribute__((section(".strdata"), used))
static union {
  uint32_t align; //?? 32 bit align
  uint8_t bytes[4096];
} jpeg_work;

static void break_draw_cleanup();
uint8_t jpeg_dirty;

static size_t jpeg_in_func(JDEC *jd, uint8_t *buff, size_t nbyte) {
  JpegDevice *dev = (JpegDevice *)jd->device;

  if (nbyte > UINT32_MAX) {
    return 0;
  }

  if (buff != NULL) {
    uint32_t r = svp_fread_s(dev->file, buff, nbyte);
    // printf("%s: reading %u bytes (%u read ok)\n", __FUNCTION__, nbyte, r);
    return r;
  }

  uint32_t pos = svp_ftell(dev->file);

  svp_fseek(dev->file, pos + nbyte);
  // printf("%s: skipping %u bytes\n", __FUNCTION__, nbyte);
  return nbyte;
}

static int jpeg_out_func(JDEC *jd, void *bitmap, JRECT *rect) {
  JpegDevice *dev = (JpegDevice *)jd->device;
  const uint16_t *pixels = (const uint16_t *)bitmap;

  int16_t scale = dev->scale;

  int16_t w = rect->right - rect->left + 1U;
  int16_t h = rect->bottom - rect->top + 1U;

  int16_t x0 = dev->x + (int16_t)rect->left * scale;
  int16_t y0 = dev->y + (int16_t)rect->top * scale;

  // printf("start here: params: %d, %d, %d, %d\n", x0, y0, (x0 + w * scale), (y0 + h * scale));
  LCD_canvas_set(x0, y0, (x0 + w * scale), (y0 + h * scale));

  // printf("set size: jpg_scale: %u\n", );

  if (scale == 1) {
    for (uint32_t i = 0; i < w * h; ++i) {
      LCD_canvas_putcol(pixels[i]);
      // printf("pixel %u val %u imax :%u\n", i, pixels[i], w*h);
    }
  } else {
    for (uint32_t row = 0; row < h; ++row) {
      for (uint32_t repeat_y = 0; repeat_y < scale; ++repeat_y) {
        for (uint32_t col = 0; col < w; ++col) {
          uint16_t pixel = pixels[row * w + col];

          for (uint32_t repeat_x = 0; repeat_x < scale; ++repeat_x) {
            LCD_canvas_putcol(pixel);
          }
        }
      }
    }
  }

  if (svpSGlobal.breakP16Draw == 1) {
    break_draw_cleanup();
    return 0;
  }

  if (LCD_canvas_get_y_overflow_px() > h * scale) {
    break_draw_cleanup();
    return 0;
  }

  return 1;
}

static svp_file fp;

uint8_t sda_draw_jpg(int16_t x, int16_t y, int16_t scale, uint8_t *filename) {
  JDEC jd;
  JpegDevice dev = {.file = &fp, .x = x, .y = y, .scale = 1};

  if (!svp_fopen_read(&fp, filename)) {
    printf("%s: Error while opening file %s!\n", __FUNCTION__, filename);
    return 1;
  }

  jpeg_dirty = 1;

  // open header
  irq_redraw_block_enable();

  svp_fseek(dev.file, 0);

  JRESULT res = jd_prepare(&jd, jpeg_in_func, jpeg_work.bytes, sizeof(jpeg_work.bytes), &dev);

  if (res != JDR_OK) {
    printf("%s: decoder init failed for: %s (%u)!\n", __FUNCTION__, filename, res);
    if (res == JDR_FMT3) {
      printf("Most likely a progressive JPEG (not supported)\n");
    }

    break_draw_cleanup();
    return 1;
  }

  if (scale > 0) {
    dev.scale = scale;
  }

  LCD_setSubDrawArea(x, y, x + jd.width * dev.scale, y + jd.height * dev.scale);
  LCD_canvas_set(x, y, x + jd.width * dev.scale, y + jd.height * dev.scale);

  // TODO: scaling
  // scale: 0 = 1:1, 1 = 1/2, 2 = 1/4, 3 = 1/8.
  if (scale < 1) {
    scale = (scale * -1) + 1;
  } else {
    scale = 0;
  }

  res = jd_decomp(&jd, jpeg_out_func, scale);

  break_draw_cleanup();

  if (res != JDR_OK) {
    return res;
  }

  return 0;
}

static void break_draw_cleanup() {
  if (!jpeg_dirty)
    return;
  svp_fclose(&fp);
  irq_redraw_block_disable();
  jpeg_dirty = 0;
}

uint16_t sda_jpg_get_wh(uint8_t *filename, uint16_t *w, uint16_t *h) {
  JDEC jd;
  JpegDevice dev = {.file = &fp, .x = 0, .y = 0};

  if (!svp_fopen_read(&fp, filename)) {
    printf("%s: Error while opening file %s!\n", __FUNCTION__, filename);
    return 0;
  }

  svp_fseek(dev.file, 0);

  JRESULT res = jd_prepare(&jd, jpeg_in_func, jpeg_work.bytes, sizeof(jpeg_work.bytes), &dev);

  if (res != JDR_OK) {
    printf("%s: decoder init failed for: %s (%u)!\n", __FUNCTION__, filename, res);
    if (res == JDR_FMT3) {
      printf("Most likely a progressive JPEG (not supported)\n");
    }
    svp_fclose(&fp);
    return 0;
  }
  svp_fclose(&fp);

  *w = jd.width;
  *h = jd.height;
  return 1;
}
