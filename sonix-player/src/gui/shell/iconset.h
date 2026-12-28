#ifndef ICONSET_H
#define ICONSET_H

#include <stdbool.h>
#include <stdint.h>

#include "lvgl/lvgl.h"

// An icon and the bitmap the other design draws it with, of the same size and
// format. The table is written by tools/svg_to_lvgl.py into icons_breeze.c.
typedef struct {
	lv_image_dsc_t *icon;
	const uint8_t *data;
} iconset_entry_t;

extern iconset_entry_t iconset_breeze[];
extern const int iconset_breeze_count;

// Draws every icon_* in Breeze's version, or in the player's own. The pages go
// on naming the same descriptors, whose size does not change, so all they need
// is a repaint; the caller sees to it.
void icons_use_breeze(bool breeze);

#endif // ICONSET_H
