#include "iconset.h"

// lv_image_cache_drop() moved here in LVGL 9.2; lvgl.h no longer pulls it in.
#include "lvgl/src/misc/cache/instance/lv_image_cache.h"

static bool breeze_shown = false;

void icons_use_breeze(bool breeze) {
	if (breeze == breeze_shown) {
		return;
	}
	breeze_shown = breeze;

	// Each entry holds the bitmap that is not on screen, so changing over is
	// the same exchange in both directions.
	for (int i = 0; i < iconset_breeze_count; i++) {
		iconset_entry_t *entry = &iconset_breeze[i];
		const uint8_t *shown = entry->icon->data;
		entry->icon->data = entry->data;
		entry->data = shown;
		lv_image_cache_drop(entry->icon);
	}
}
