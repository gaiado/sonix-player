#include "theme.h"

#include "src/gui/fonts/fonts.h"
#include "src/gui/shell/iconset.h"
#include "src/system/core/config.h"
#include "src/system/device/bootlogo.h"

#include <stdio.h>
#include <stdlib.h>

lv_style_t theme_style_screen;
lv_style_t theme_style_panel;
lv_style_t theme_style_card;
lv_style_t theme_style_card_pressed;
lv_style_t theme_style_text;
lv_style_t theme_style_text_dim;
lv_style_t theme_style_icon;
lv_style_t theme_style_switch;		 // the quiet neutral fill
lv_style_t theme_style_accent_bg;	 // anything that must follow the accent
lv_style_t theme_style_accent_ink;	 // the label or icon on an accent button
lv_style_t theme_style_slider_track; // a slider's unfilled part
lv_style_t theme_style_marked;		 // the tick or chevron of what is chosen or on
lv_style_t theme_style_negative_bg;
lv_style_t theme_style_negative_bg_pressed;

lv_style_t theme_style_header;	   // behind a page's title
lv_style_t theme_style_page;	   // the box a page keeps its rows in
lv_style_t theme_style_page_inset; // the same box when it starts with something else
lv_style_t theme_style_under_header;
lv_style_t theme_style_line_row; // the height of a one-line row
lv_style_t theme_style_row_inset;
lv_style_t theme_style_heading; // a heading between groups of rows
lv_style_t theme_style_list_heading;
lv_style_t theme_style_canvas_heading;
lv_style_t theme_style_note;	   // a line of text between rows
lv_style_t theme_style_loose_note; // the same, flush with the cards in Adwaita
lv_style_t theme_style_key;

// Put on by theme_button_set().
static lv_style_t button_quiet;
static lv_style_t button_on;
static lv_style_t button_cancel;
static lv_style_t button_pressed;

// The parts of a switch, put on by theme_add_switch().
static lv_style_t toggle_back;
static lv_style_t toggle_track;
static lv_style_t toggle_on;
static lv_style_t toggle_knob;
static lv_style_t toggle_disabled; // on the track and the knob

static lv_style_t none; // sets nothing; see relearn_props()

// Put on by theme_add_field().
static lv_style_t field_frame;
static lv_style_t field_focused;

static lv_style_t popup_frame;	   // put on by theme_add_popup()
static lv_style_t tile_label;	   // put on by theme_add_tile_label()
static lv_style_t tile_label_tall; // the same, in LV_STATE_USER_1

// GNOME Adwaita (libadwaita) colours, dark variant: window #242424, cards
// #303030 (white at 8%% over the window), accent blue #3584e4. Secondary text
// is white at 55%%, flattened against the card colour.
static theme_palette_t palette_dark = {
	.screen_bg = LV_COLOR_MAKE(36, 36, 36),
	.surface = LV_COLOR_MAKE(48, 48, 48),
	.surface_pressed = LV_COLOR_MAKE(64, 64, 64),
	.panel = LV_COLOR_MAKE(30, 30, 30),
	.cover_bg = LV_COLOR_MAKE(30, 30, 30),
	.text_primary = LV_COLOR_MAKE(255, 255, 255),
	.text_secondary = LV_COLOR_MAKE(160, 160, 160),
	.accent = LV_COLOR_MAKE(53, 132, 228),
	.dark = true,
};

// Adwaita light: window #fafafa, cards white, pressed = black at 8%%, text
// black at 80%%. The accent is the same #3584e4 in both variants.
static theme_palette_t palette_light = {
	// The window is pushed further from white than stock Adwaita's #fafafa:
	// on this panel white cards on a #fafafa window are indistinguishable, so
	// the window is a light grey and the pressed state a step deeper.
	.screen_bg = LV_COLOR_MAKE(236, 237, 240),
	.surface = LV_COLOR_MAKE(255, 255, 255),
	.surface_pressed = LV_COLOR_MAKE(221, 223, 228),
	.panel = LV_COLOR_MAKE(255, 255, 255),
	.cover_bg = LV_COLOR_MAKE(224, 226, 230),
	.text_primary = LV_COLOR_MAKE(50, 50, 50),
	.text_secondary = LV_COLOR_MAKE(115, 115, 115),
	.accent = LV_COLOR_MAKE(53, 132, 228),
	.dark = false,
};

// The screen keeps five bits of red and blue and six of green, and cuts the
// rest. #202326 comes out of it a plain grey and #dadee2 a lilac, so the two
// that have to look blue are written a little off, where the cut keeps the hue.
//
// KDE Plasma 6 Breeze Dark (BreezeDark.colors). The page is the Window colour
// #202326 and the cards are the View colour #141618, the way Kirigami's form
// cards sit on a page; the status bar and the player's controls take the
// Header colour #292c30. Secondary text is the Inactive foreground #a1a9b1.
// surface_pressed is the Button colour #292c30: the switch's off track and the
// pills that are not chosen, which have to stand off the View-coloured cards.
static theme_palette_t palette_breeze_dark = {
	.screen_bg = LV_COLOR_MAKE(32, 36, 40),
	.surface = LV_COLOR_MAKE(20, 22, 24),
	.surface_pressed = LV_COLOR_MAKE(41, 44, 48),
	.panel = LV_COLOR_MAKE(41, 44, 48),
	.cover_bg = LV_COLOR_MAKE(26, 29, 32),
	.text_primary = LV_COLOR_MAKE(252, 252, 252),
	.text_secondary = LV_COLOR_MAKE(161, 169, 177),
	.accent = LV_COLOR_MAKE(61, 174, 233),
	.dark = true,
};

// Breeze Light (BreezeLight.colors): Window #eff0f1, View white, Header
// #dee0e2, text #232629 and Inactive #707d8a. The Button colour #fcfcfc is
// lost on a white card, so the switch track and the quiet pills take the
// Header colour a step deeper, and Inactive is 3.7:1 on the page, so the
// secondary text is a step darker than it too.
static theme_palette_t palette_breeze_light = {
	.screen_bg = LV_COLOR_MAKE(239, 240, 241),
	.surface = LV_COLOR_MAKE(255, 255, 255),
	.surface_pressed = LV_COLOR_MAKE(214, 219, 222),
	.panel = LV_COLOR_MAKE(222, 224, 226),
	.cover_bg = LV_COLOR_MAKE(222, 224, 226),
	.text_primary = LV_COLOR_MAKE(35, 38, 41),
	.text_secondary = LV_COLOR_MAKE(95, 106, 117),
	.accent = LV_COLOR_MAKE(61, 174, 233),
	.dark = false,
};

// Which design the presets are taken from; see theme_design_t.
static theme_design_t design = THEME_DESIGN_ADWAITA;
static bool is_breeze(void) { return design == THEME_DESIGN_BREEZE; }

// Whether the dark preset is the chosen one, kept apart from `active` because
// with the dynamic tint on `active` points at a derived copy rather than at
// either preset.
static bool dark_selected = true;

// The dynamic tint: the neutral colours -- backgrounds, cards, the status bar
// -- borrow the accent's hue, the way Material You colours a system from one
// seed. Off by default, remembered in the config.
static bool dynamic_tint;

// The tinted copy of whichever preset is chosen. Rebuilt on every theme,
// accent or tint change; `active` points here while the tint is on.
static theme_palette_t tinted;

static theme_palette_t *active = &palette_dark;

// The accent presets, Adwaita's named accents, ordered as requested: blue
// (the default), then warm to cool -- orange, yellow, green, purple, pink.
static const lv_color_t ADWAITA_ACCENTS[THEME_ACCENT_COUNT] = {
	LV_COLOR_MAKE(53, 132, 228), // blue (#3584e4, the default)
	LV_COLOR_MAKE(255, 120, 0),	 // orange (#ff7800)
	LV_COLOR_MAKE(229, 165, 10), // yellow (#e5a50a)
	LV_COLOR_MAKE(46, 194, 126), // green (#2ec27e)
	LV_COLOR_MAKE(145, 65, 172), // purple (#9141ac)
	LV_COLOR_MAKE(213, 97, 153), // pink (#d56199)
};

// The same six from Plasma's accent colour list (System Settings > Colours &
// Themes), in the same order; blue is Breeze's own highlight.
static const lv_color_t BREEZE_ACCENTS[THEME_ACCENT_COUNT] = {
	LV_COLOR_MAKE(61, 174, 233),  // blue (#3daee9, the default)
	LV_COLOR_MAKE(233, 100, 58),  // orange (#e9643a)
	LV_COLOR_MAKE(232, 203, 45),  // yellow (#e8cb2d)
	LV_COLOR_MAKE(61, 212, 37),	  // green (#3dd425)
	LV_COLOR_MAKE(184, 117, 220), // purple (#b875dc)
	LV_COLOR_MAKE(233, 58, 154),  // pink (#e93a9a)
};
static int accent_index;

lv_color_t theme_accent_preset(int index) {
	if (index < 0 || index >= THEME_ACCENT_COUNT) {
		index = 0;
	}
	return is_breeze() ? BREEZE_ACCENTS[index] : ADWAITA_ACCENTS[index];
}

// Gives every preset the chosen accent in the shade of the design in force.
static void set_palette_accents(void) {
	lv_color_t accent = theme_accent_preset(accent_index);
	palette_dark.accent = accent;
	palette_light.accent = accent;
	palette_breeze_dark.accent = accent;
	palette_breeze_light.accent = accent;
}

int theme_get_accent(void) { return accent_index; }

// Callers asking to be called back after a theme or accent change. The list
// grows on demand and has no fixed limit: a dropped registration shows up only
// as a page that keeps the colours it was built with, which is invisible until
// somebody changes the accent. A failed allocation is logged for the same
// reason.
static theme_refresh_cb_t *refresh_cbs;
static int refresh_cb_count;
static int refresh_cb_capacity;

// How much of the accent's own saturation a neutral borrows. Dark surfaces
// take more before the hue stops reading as a shade and starts reading as a
// colour; the light ones are nearly white, where the same amount would turn
// the page pastel.
#define TINT_STRENGTH_DARK 0.30f
#define TINT_STRENGTH_LIGHT 0.15f

// Gives a neutral the accent's hue while keeping exactly how light it is: the
// brightest channel of the result is the brightest channel of the input. The
// colour is never pulled towards the accent's own brightness, which is what
// would turn a dark background light under a pale accent; the two channels
// below the brightest do come down, so a tinted surface is fractionally darker
// than the plain one, and that is what the two strengths above are set from.
static lv_color_t tint_with(lv_color_t c, lv_color_t accent, float strength) {
	uint8_t amax = accent.red > accent.green ? accent.red : accent.green;
	if (accent.blue > amax) {
		amax = accent.blue;
	}
	uint8_t amin = accent.red < accent.green ? accent.red : accent.green;
	if (accent.blue < amin) {
		amin = accent.blue;
	}
	uint8_t cmax = c.red > c.green ? c.red : c.green;
	if (c.blue > cmax) {
		cmax = c.blue;
	}
	if (amax == amin || cmax == 0) {
		return c; // a grey accent has no hue to lend, and black takes none
	}

	// The accent's shape: 1 on its brightest channel, 0 on its darkest. Applied
	// to the neutral's own brightness it reproduces that hue at the neutral's
	// level, at a fraction of the accent's saturation.
	float span = (float)(amax - amin);
	float sat = span / (float)amax * strength;
	float shape[3] = {
		((float)accent.red - (float)amin) / span,
		((float)accent.green - (float)amin) / span,
		((float)accent.blue - (float)amin) / span,
	};

	uint8_t out[3];
	for (int i = 0; i < 3; i++) {
		out[i] = (uint8_t)((float)cmax * (1.0f - sat * (1.0f - shape[i])) + 0.5f);
	}
	return lv_color_make(out[0], out[1], out[2]);
}

// Points `active` at the chosen preset, or at a tinted copy of it.
static void rebuild_active(void) {
	theme_palette_t *base;
	if (is_breeze()) {
		base = dark_selected ? &palette_breeze_dark : &palette_breeze_light;
	} else {
		base = dark_selected ? &palette_dark : &palette_light;
	}

	if (!dynamic_tint) {
		active = base;
		return;
	}

	float strength = base->dark ? TINT_STRENGTH_DARK : TINT_STRENGTH_LIGHT;
	tinted = *base;
	tinted.screen_bg = tint_with(base->screen_bg, base->accent, strength);
	tinted.surface = tint_with(base->surface, base->accent, strength);
	tinted.surface_pressed = tint_with(base->surface_pressed, base->accent, strength);
	tinted.panel = tint_with(base->panel, base->accent, strength);
	tinted.cover_bg = tint_with(base->cover_bg, base->accent, strength);
	// Text keeps the plain colours: the monochrome icons are recoloured with
	// text_primary, and they are meant to come through the tint untouched.
	active = &tinted;
}

// ---------------------------------------------------------------------------
// Breeze's measures, at this panel's scale
// ---------------------------------------------------------------------------

#define BREEZE_RADIUS 8

// The frame of a control, of a pressed row and of the chosen button.
#define BREEZE_FRAME_WIDTH 2

// How much of the text colour goes into a quiet frame, into the frame of a knob
// -- more, because it crosses its own track -- and into the line between two
// rows. The quiet frame is stronger than the separator of Breeze's schemes: it
// is all that shows where a switch that is off ends, so it keeps 3:1 with the
// card.
#define BREEZE_FRAME_MIX_DARK LV_OPA_30
#define BREEZE_FRAME_MIX_LIGHT LV_OPA_40
#define BREEZE_KNOB_MIX LV_OPA_40
#define BREEZE_LINE_MIX 40

// How much of the accent a pressed row takes over its own colour.
#define BREEZE_PRESS_MIX LV_OPA_30

// Kirigami's animation speeds (Kirigami.Units): shortDuration for a row lighting
// up under the finger, longDuration for it settling back once the finger
// lifts. A press has to answer at once; the release can take its time.
#define BREEZE_PRESS_MS 100
#define BREEZE_RELEASE_MS 200

// How far past its sides a row is drawn: the page padding (gui_config_t), which
// takes it to the edge of the screen.
#define BREEZE_ROW_BLEED 15

// Where the text of a row starts, and with it a heading's and a note's.
#define BREEZE_TEXT_INSET 20

// Under the header: half a row gap before a row, which is drawn over it, and
// more before anything else.
#define BREEZE_PAGE_TOP 4
#define BREEZE_PAGE_TOP_INSET 14

// One-line rows: with the gap between two of them drawn over, they stand 80
// pixels apart in Breeze. A name of two lines makes its row taller there.
#define LINE_ROW_HEIGHT 100
#define BREEZE_LINE_ROW_HEIGHT 72

// The corner of a list row in Adwaita.
#define ROW_CORNER 12

// ---------------------------------------------------------------------------
// Breeze's colours, mixed from the active palette
// ---------------------------------------------------------------------------

// The fill of a chosen control: half way to the background, as the alternate
// selection colour of Breeze's schemes, so the text on it keeps its own colour.
static lv_color_t breeze_fill(lv_color_t accent, bool dark) { return lv_color_mix(accent, dark ? lv_color_black() : lv_color_white(), LV_OPA_50); }

static lv_color_t breeze_frame(void) { return lv_color_mix(active->text_primary, active->surface_pressed, active->dark ? BREEZE_FRAME_MIX_DARK : BREEZE_FRAME_MIX_LIGHT); }

static lv_color_t breeze_line(lv_color_t over) { return lv_color_mix(active->text_primary, over, BREEZE_LINE_MIX); }

// A knob: the button's colour in the dark, white in the light. `dark` is what is
// behind it, which over a sleeve is dark in the light theme too.
static lv_color_t breeze_knob(bool dark) {
	if (!dark) {
		return lv_color_white();
	}
	return active->dark ? active->surface_pressed : palette_breeze_dark.surface_pressed;
}

// A frame drawn just inside the edge. An outline, not a border: a border would
// push the contents in by its width.
static void set_inner_frame(lv_style_t *style, lv_color_t color, lv_opa_t opa) {
	lv_style_set_outline_width(style, BREEZE_FRAME_WIDTH);
	lv_style_set_outline_pad(style, -BREEZE_FRAME_WIDTH);
	lv_style_set_outline_color(style, color);
	lv_style_set_outline_opa(style, opa);
}

static void remove_frame(lv_style_t *style) {
	lv_style_remove_prop(style, LV_STYLE_OUTLINE_WIDTH);
	lv_style_remove_prop(style, LV_STYLE_OUTLINE_PAD);
	lv_style_remove_prop(style, LV_STYLE_OUTLINE_COLOR);
	lv_style_remove_prop(style, LV_STYLE_OUTLINE_OPA);
}

// ---------------------------------------------------------------------------
// The pressed look
// ---------------------------------------------------------------------------

// The properties that fade. Only colours and opacities: nothing that moves
// or resizes the row, so a press never shifts a list.
static const lv_style_prop_t breeze_fade_props[] = {
	LV_STYLE_BG_COLOR,
	LV_STYLE_OUTLINE_OPA,
	LV_STYLE_PROP_INV,
};
static lv_style_transition_dsc_t breeze_press_fade;
static lv_style_transition_dsc_t breeze_release_fade;

// Adwaita: the row turns surface_pressed at once, with no frame. Breeze: the
// row fades into a wash of the accent with an accent frame, and fades back out
// on release. The frame sits on the card style at zero opacity, so on release
// only its opacity has to fade.
static void apply_press_feedback(void) {
	lv_style_t *card = &theme_style_card;
	lv_style_t *pressed = &theme_style_card_pressed;
	if (!is_breeze()) {
		lv_style_set_bg_color(pressed, active->surface_pressed);
		remove_frame(card);
		remove_frame(pressed);
		lv_style_remove_prop(card, LV_STYLE_TRANSITION);
		lv_style_remove_prop(pressed, LV_STYLE_TRANSITION);
		return;
	}
	lv_style_set_bg_color(pressed, lv_color_mix(active->accent, active->surface, BREEZE_PRESS_MIX));
	set_inner_frame(card, active->accent, LV_OPA_TRANSP);
	set_inner_frame(pressed, active->accent, LV_OPA_COVER);
	lv_style_set_transition(card, &breeze_release_fade);
	lv_style_set_transition(pressed, &breeze_press_fade);
}

// ---------------------------------------------------------------------------
// Corners
// ---------------------------------------------------------------------------

// One style per corner radius Adwaita uses, so that changing the design rounds
// every object that carries it.
#define CORNER_MAX 12
static struct {
	int32_t radius;
	lv_style_t style;
} corners[CORNER_MAX];
static int corner_count;

static void apply_corner(int i) { lv_style_set_radius(&corners[i].style, is_breeze() ? BREEZE_RADIUS : corners[i].radius); }

void theme_add_corner(lv_obj_t *obj, int32_t radius) {
	int i = 0;
	while (i < corner_count && corners[i].radius != radius) {
		i++;
	}
	if (i == CORNER_MAX) {
		lv_obj_set_style_radius(obj, radius, 0); // keeps Adwaita's in both designs
		return;
	}
	if (i == corner_count) {
		corners[i].radius = radius;
		lv_style_init(&corners[i].style);
		apply_corner(i);
		corner_count++;
	}
	lv_obj_add_style(obj, &corners[i].style, 0);
}

void theme_add_field(lv_obj_t *field, bool alone) {
	theme_add_corner(field, 12);
	lv_obj_add_style(field, &field_frame, 0);
	lv_obj_add_style(field, &field_focused, alone ? 0 : LV_STATE_FOCUSED);
}

void theme_add_popup(lv_obj_t *obj, int32_t radius) {
	theme_add_corner(obj, radius);
	lv_obj_add_style(obj, &popup_frame, 0);
}

// ---------------------------------------------------------------------------
// Rows
// ---------------------------------------------------------------------------

// A pair of styles per gap between rows.
#define ROW_GAP_MAX 8
static struct {
	int32_t gap;
	lv_style_t style;
	lv_style_t pressed; // theme_style_card_pressed pins the size back
} rows[ROW_GAP_MAX];
static int row_gap_count;

static void apply_row(int i) {
	lv_style_t *style = &rows[i].style;
	lv_style_t *pressed = &rows[i].pressed;
	if (!is_breeze()) {
		lv_style_reset(style);
		lv_style_reset(pressed);
		lv_style_set_radius(style, ROW_CORNER);
		lv_style_set_border_width(style, 0);
		return;
	}
	lv_style_set_radius(style, 0);
	lv_style_set_border_width(style, 1);
	lv_style_set_border_side(style, LV_BORDER_SIDE_BOTTOM);
	lv_style_set_border_color(style, breeze_line(active->surface));
	lv_style_set_border_opa(style, LV_OPA_COVER);
	// With the row, not after its children: those are cut at its real size.
	lv_style_set_border_post(style, false);
	lv_style_set_transform_width(style, BREEZE_ROW_BLEED);
	lv_style_set_transform_height(style, rows[i].gap / 2);
	lv_style_set_transform_width(pressed, BREEZE_ROW_BLEED);
	lv_style_set_transform_height(pressed, rows[i].gap / 2);
}

static void row_box_ext_cb(lv_event_t *e) { lv_event_set_ext_draw_size(e, BREEZE_ROW_BLEED); }

void theme_add_row(lv_obj_t *obj, int32_t gap) {
	int i = 0;
	while (i < row_gap_count && rows[i].gap != gap) {
		i++;
	}
	if (i == ROW_GAP_MAX) {
		i = 0; // a pixel or two off beats a row with no shape
	} else if (i == row_gap_count) {
		rows[i].gap = gap;
		lv_style_init(&rows[i].style);
		lv_style_init(&rows[i].pressed);
		apply_row(i);
		row_gap_count++;
	}
	lv_obj_add_style(obj, &rows[i].style, 0);
	lv_obj_add_style(obj, &rows[i].pressed, LV_STATE_PRESSED);

	// The box a virtual list keeps its rows in is as wide as they are and would
	// cut them at its sides: it lets them out as far as it says it draws itself.
	// The list around it does the clipping.
	lv_obj_t *parent = lv_obj_get_parent(obj);
	if (parent && lv_obj_get_parent(parent) && !lv_obj_is_scrollable(parent) && !lv_obj_is_overflow_visible(parent)) {
		lv_obj_set_overflow_visible(parent, true);
		lv_obj_add_event_cb(parent, row_box_ext_cb, LV_EVENT_REFR_EXT_DRAW_SIZE, NULL);
		lv_obj_refresh_ext_draw_size(parent);
	}
}

void theme_row_alone(lv_obj_t *obj) {
	for (int i = 0; i < row_gap_count; i++) {
		lv_obj_remove_style(obj, &rows[i].style, 0);
		lv_obj_remove_style(obj, &rows[i].pressed, LV_STATE_PRESSED);
	}
	theme_add_corner(obj, ROW_CORNER);
}

// ---------------------------------------------------------------------------
// The page: what stands where, and how far apart
// ---------------------------------------------------------------------------

static void apply_page(void) {
	bool breeze = is_breeze();

	lv_style_set_pad_top(&theme_style_page_inset, breeze ? BREEZE_PAGE_TOP_INSET : 0);
	lv_style_set_translate_y(&theme_style_under_header, breeze ? 8 : 0);

	lv_style_set_height(&theme_style_line_row, breeze ? LV_SIZE_CONTENT : LINE_ROW_HEIGHT);
	lv_style_set_min_height(&theme_style_line_row, breeze ? BREEZE_LINE_ROW_HEIGHT : 0);
	lv_style_set_pad_hor(&theme_style_row_inset, breeze ? BREEZE_TEXT_INSET : 16);

	lv_style_set_pad_hor(&theme_style_heading, breeze ? BREEZE_TEXT_INSET : 6);
	lv_style_set_text_font(&theme_style_list_heading, breeze ? &font_ui_20_bold : &font_ui_22);
	lv_style_set_text_font(&theme_style_canvas_heading, breeze ? &font_ui_20_bold : &font_ui_22);
	lv_style_set_pad_hor(&theme_style_list_heading, breeze ? BREEZE_TEXT_INSET : 4);
	lv_style_set_pad_top(&theme_style_list_heading, breeze ? 14 : 6);
	lv_style_set_pad_hor(&theme_style_canvas_heading, breeze ? BREEZE_TEXT_INSET - 4 : 0);

	// What only Breeze sets.
	lv_style_reset(&theme_style_header);
	lv_style_reset(&theme_style_page);
	lv_style_reset(&theme_style_note);
	lv_style_reset(&theme_style_loose_note);
	lv_style_set_pad_hor(&theme_style_note, breeze ? BREEZE_TEXT_INSET : 4);
	if (breeze) {
		lv_style_set_bg_color(&theme_style_header, active->panel);
		lv_style_set_bg_opa(&theme_style_header, LV_OPA_COVER);
		lv_style_set_border_width(&theme_style_header, 1);
		lv_style_set_border_side(&theme_style_header, LV_BORDER_SIDE_BOTTOM);
		lv_style_set_border_color(&theme_style_header, breeze_line(active->panel));
		lv_style_set_pad_top(&theme_style_page, BREEZE_PAGE_TOP);
		lv_style_set_pad_ver(&theme_style_note, 8);
		lv_style_set_pad_hor(&theme_style_loose_note, BREEZE_TEXT_INSET);
		lv_style_set_pad_ver(&theme_style_loose_note, 8);
	}
}

// Room for two lines on every caption of a page once one needs it, so the
// pictures of a row stay level. Also called when the text size changes.
static void size_tile_label(void) {
	bool breeze = is_breeze();
	lv_style_set_min_height(&tile_label_tall, breeze ? 2 * lv_font_get_line_height(&font_ui_24) : 0);
	// Closer to the picture, or the second line leaves the tiles of a 720 panel.
	lv_style_set_margin_top(&tile_label_tall, breeze ? -8 : 0);
	lv_obj_report_style_change(&tile_label_tall);
}

void theme_add_tile_label(lv_obj_t *label) {
	lv_obj_add_style(label, &tile_label, 0);
	lv_obj_add_style(label, &tile_label_tall, LV_STATE_USER_1);
}

// ---------------------------------------------------------------------------
// Buttons
// ---------------------------------------------------------------------------

lv_color_t theme_button_fill(bool on) {
	if (!on) {
		return active->surface_pressed;
	}
	return is_breeze() ? breeze_fill(active->accent, active->dark) : active->accent;
}

lv_color_t theme_button_ink(bool on) { return on && !is_breeze() ? lv_color_white() : active->text_primary; }

void theme_button_clear(lv_obj_t *btn) {
	lv_obj_remove_style(btn, &button_quiet, 0);
	lv_obj_remove_style(btn, &button_on, 0);
	lv_obj_remove_style(btn, &button_cancel, 0);
	lv_obj_remove_style(btn, &button_pressed, LV_STATE_PRESSED);
}

void theme_button_set(lv_obj_t *btn, bool on) {
	if (!btn) {
		return;
	}
	theme_button_clear(btn);
	lv_obj_add_style(btn, on ? &button_on : &button_quiet, 0);
	lv_obj_add_style(btn, &button_pressed, LV_STATE_PRESSED);
}

void theme_button_set_cancel(lv_obj_t *btn) {
	theme_button_clear(btn);
	lv_obj_add_style(btn, &button_cancel, 0);
}

static void apply_button(lv_style_t *style, bool on) {
	lv_style_set_bg_color(style, theme_button_fill(on));
	lv_style_set_text_color(style, theme_button_ink(on));
	if (is_breeze()) {
		set_inner_frame(style, on ? active->accent : breeze_frame(), LV_OPA_COVER);
	} else {
		remove_frame(style);
	}
}

// ---------------------------------------------------------------------------
// Colours with a meaning
// ---------------------------------------------------------------------------

// Adwaita's own, or Breeze's Negative and Positive foregrounds.
lv_color_t theme_negative(void) { return is_breeze() ? lv_color_make(218, 68, 83) : lv_color_make(224, 27, 36); }

lv_color_t theme_positive(void) { return is_breeze() ? lv_color_make(39, 174, 96) : lv_color_make(46, 194, 126); }

static void apply_meanings(void) {
	bool breeze = is_breeze();

	// Breeze marks what is chosen with the highlight, as its menus do.
	lv_style_set_image_recolor(&theme_style_marked, breeze ? active->accent : theme_positive());

	lv_style_set_bg_color(&theme_style_negative_bg, theme_negative());
	lv_style_set_bg_color(&theme_style_negative_bg_pressed, breeze ? lv_color_mix(theme_negative(), lv_color_black(), LV_OPA_80) : lv_color_make(192, 28, 40));

	lv_style_set_bg_color(&button_cancel, breeze ? breeze_fill(theme_negative(), active->dark) : lv_color_make(210, 66, 58));
	lv_style_set_text_color(&button_cancel, theme_button_ink(true));
	if (breeze) {
		set_inner_frame(&button_cancel, theme_negative(), LV_OPA_COVER);
		set_inner_frame(&field_frame, breeze_frame(), LV_OPA_COVER);
		set_inner_frame(&field_focused, active->accent, LV_OPA_COVER);
	} else {
		remove_frame(&button_cancel);
		remove_frame(&field_frame);
		remove_frame(&field_focused);
	}
}

// ---------------------------------------------------------------------------
// The switch
// ---------------------------------------------------------------------------

// In Breeze the knob is taller than its track. The widget keeps its size and
// draws no background of its own; the track is its inner part, held in from the
// edges, so the knob stays inside the widget.
#define BREEZE_TRACK_INSET 6

void theme_add_switch(lv_obj_t *sw) {
	lv_obj_add_style(sw, &toggle_back, LV_PART_MAIN);
	lv_obj_add_style(sw, &toggle_track, LV_PART_INDICATOR);
	lv_obj_add_style(sw, &toggle_on, LV_PART_INDICATOR | LV_STATE_CHECKED);
	lv_obj_add_style(sw, &toggle_knob, LV_PART_KNOB);
	lv_obj_add_style(sw, &toggle_disabled, LV_PART_INDICATOR | LV_STATE_DISABLED);
	lv_obj_add_style(sw, &toggle_disabled, LV_PART_KNOB | LV_STATE_DISABLED);
}

static void apply_switch(void) {
	lv_style_reset(&toggle_back);
	lv_style_reset(&toggle_track);
	lv_style_reset(&toggle_on);
	lv_style_reset(&toggle_knob);
	lv_style_reset(&toggle_disabled);

	lv_style_set_bg_color(&toggle_on, theme_button_fill(true));
	lv_style_set_bg_opa(&toggle_on, LV_OPA_COVER);
	if (!is_breeze()) {
		lv_style_set_bg_color(&toggle_back, active->surface_pressed);
		lv_style_set_bg_opa(&toggle_back, LV_OPA_COVER);
		return;
	}

	lv_style_set_bg_opa(&toggle_back, LV_OPA_TRANSP);
	lv_style_set_pad_all(&toggle_back, BREEZE_TRACK_INSET);

	lv_style_set_bg_color(&toggle_track, active->surface_pressed);
	lv_style_set_bg_opa(&toggle_track, LV_OPA_COVER);
	lv_style_set_border_width(&toggle_track, BREEZE_FRAME_WIDTH);
	lv_style_set_border_color(&toggle_track, breeze_frame());
	lv_style_set_border_opa(&toggle_track, LV_OPA_COVER);
	lv_style_set_border_color(&toggle_on, active->accent);

	lv_style_set_bg_color(&toggle_knob, breeze_knob(active->dark));
	lv_style_set_border_width(&toggle_knob, BREEZE_FRAME_WIDTH);
	lv_style_set_border_color(&toggle_knob, breeze_frame());
	lv_style_set_border_opa(&toggle_knob, LV_OPA_COVER);
	lv_style_set_pad_all(&toggle_knob, 0);

	// Faded, not greyed: LVGL's own grey makes a dark switch stand out more
	// when it cannot be used than when it can.
	lv_style_set_recolor_opa(&toggle_disabled, LV_OPA_TRANSP);
	lv_style_set_bg_opa(&toggle_disabled, LV_OPA_40);
	lv_style_set_border_opa(&toggle_disabled, LV_OPA_40);
}

// Everything whose shape, and not only its colour, depends on the design.
static void apply_design(void) {
	bool breeze = is_breeze();

	apply_press_feedback();
	for (int i = 0; i < corner_count; i++) {
		apply_corner(i);
	}
	for (int i = 0; i < row_gap_count; i++) {
		apply_row(i);
	}
	apply_page();
	apply_switch();
	apply_meanings();

	apply_button(&button_quiet, false);
	apply_button(&button_on, true);
	lv_style_reset(&button_pressed);
	if (breeze) {
		lv_style_set_outline_color(&button_pressed, active->accent);
	}
	lv_style_set_text_color(&theme_style_accent_ink, theme_button_ink(true));
	lv_style_set_image_recolor(&theme_style_accent_ink, theme_button_ink(true));

	lv_style_set_outline_width(&popup_frame, breeze ? 1 : 0);
	lv_style_set_outline_color(&popup_frame, breeze_frame());

	// Regular weight on tiles in Breeze, as everywhere else.
	lv_style_set_text_font(&tile_label, breeze ? &font_ui_24 : &font_ui_24_bold);
	size_tile_label();

	// The keys of a dark keyboard are as dark as the cards, and hard to tell
	// from the tray; Breeze gives them the colour of its buttons.
	lv_style_reset(&theme_style_key);
	if (breeze && active->dark) {
		lv_style_set_bg_color(&theme_style_key, active->surface_pressed);
	}
}

// Pushes the active palette into the shared styles.
static void apply_palette(void) {
	lv_style_set_bg_color(&theme_style_screen, active->screen_bg);

	lv_style_set_bg_color(&theme_style_panel, active->panel);

	lv_style_set_bg_color(&theme_style_card, active->surface);
	lv_style_set_text_color(&theme_style_card, active->text_primary);

	lv_style_set_text_color(&theme_style_text, active->text_primary);
	lv_style_set_text_color(&theme_style_text_dim, active->text_secondary);

	lv_style_set_image_recolor(&theme_style_icon, active->text_primary);

	lv_style_set_bg_color(&theme_style_switch, active->surface_pressed);

	lv_style_set_bg_color(&theme_style_accent_bg, active->accent);
	lv_style_set_bg_color(&theme_style_slider_track, active->text_secondary);

	apply_design();
}

void theme_init(void) {
	lv_style_init(&theme_style_screen);
	lv_style_set_bg_opa(&theme_style_screen, LV_OPA_COVER);

	lv_style_init(&theme_style_panel);
	lv_style_set_bg_opa(&theme_style_panel, LV_OPA_COVER);

	lv_style_init(&theme_style_card);
	lv_style_set_bg_opa(&theme_style_card, LV_OPA_COVER);

	lv_style_init(&theme_style_card_pressed);
	lv_style_set_bg_opa(&theme_style_card_pressed, LV_OPA_COVER);
	// The default theme grows a pressed button by a few pixels; on a list of
	// cards that reads as the row jumping out of the list, so pin it flat.
	lv_style_set_transform_width(&theme_style_card_pressed, 0);
	lv_style_set_transform_height(&theme_style_card_pressed, 0);

	lv_style_init(&theme_style_text);
	lv_style_init(&theme_style_text_dim);

	lv_style_init(&theme_style_icon);
	lv_style_set_image_recolor_opa(&theme_style_icon, LV_OPA_COVER);

	lv_style_init(&theme_style_switch);
	lv_style_set_bg_opa(&theme_style_switch, LV_OPA_COVER);

	lv_style_init(&theme_style_accent_bg);
	lv_style_set_bg_opa(&theme_style_accent_bg, LV_OPA_COVER);
	lv_style_init(&theme_style_accent_ink);

	lv_style_init(&theme_style_slider_track);
	lv_style_set_bg_opa(&theme_style_slider_track, LV_OPA_40);
	lv_style_set_radius(&theme_style_slider_track, LV_RADIUS_CIRCLE);

	lv_style_init(&button_quiet);
	lv_style_set_bg_opa(&button_quiet, LV_OPA_COVER);
	lv_style_init(&button_on);
	lv_style_set_bg_opa(&button_on, LV_OPA_COVER);
	lv_style_init(&button_cancel);
	lv_style_set_bg_opa(&button_cancel, LV_OPA_COVER);

	lv_style_init(&theme_style_marked);
	lv_style_set_image_recolor_opa(&theme_style_marked, LV_OPA_COVER);
	lv_style_init(&theme_style_negative_bg);
	lv_style_init(&theme_style_negative_bg_pressed);

	lv_style_init(&popup_frame);
	lv_style_set_outline_opa(&popup_frame, LV_OPA_COVER);

	// These get everything they hold from apply_design().
	lv_style_t *const by_design[] = {&theme_style_header, &theme_style_page, &theme_style_page_inset, &theme_style_under_header, &theme_style_line_row, &theme_style_row_inset, &theme_style_heading, &theme_style_list_heading, &theme_style_canvas_heading, &theme_style_note, &theme_style_loose_note, &theme_style_key, &button_pressed, &field_frame, &field_focused, &toggle_back, &toggle_track, &toggle_on, &toggle_knob, &toggle_disabled, &tile_label, &tile_label_tall};
	for (size_t i = 0; i < sizeof(by_design) / sizeof(by_design[0]); i++) {
		lv_style_init(by_design[i]);
	}
	lv_style_init(&none);
	fonts_register_change(size_tile_label);

	lv_style_transition_dsc_init(&breeze_press_fade, breeze_fade_props, lv_anim_path_ease_out, BREEZE_PRESS_MS, 0, NULL);
	lv_style_transition_dsc_init(&breeze_release_fade, breeze_fade_props, lv_anim_path_ease_out, BREEZE_RELEASE_MS, 0, NULL);

	// Whatever was chosen last time. Dark is the default for a first boot.
	dark_selected = config_get_bool("ui", "dark_theme", true);

	int saved_design = (int)config_get_int("ui", "design", THEME_DESIGN_ADWAITA);
	design = saved_design >= 0 && saved_design < THEME_DESIGN_COUNT ? (theme_design_t)saved_design : THEME_DESIGN_ADWAITA;
	icons_use_breeze(is_breeze());

	// The accent as it was left; every palette carries the same one.
	accent_index = (int)config_get_int("ui", "accent", 0);
	if (accent_index < 0 || accent_index >= THEME_ACCENT_COUNT) {
		accent_index = 0;
	}
	set_palette_accents();

	dynamic_tint = config_get_bool("ui", "dynamic_tint", false);

	rebuild_active();
	apply_palette();

	// The marker on the flash may be missing or older than these settings.
	bootlogo_follow(active->dark, accent_index);
}

bool theme_paint_breeze_slider(lv_obj_t *slider, lv_color_t accent, bool dark) {
	if (!is_breeze()) {
		return false;
	}
	lv_color_t knob = breeze_knob(dark);
	lv_color_t ink = dark ? lv_color_white() : active->text_primary;
	lv_obj_set_style_bg_color(slider, breeze_fill(accent, dark), LV_PART_INDICATOR);
	lv_obj_set_style_border_width(slider, BREEZE_FRAME_WIDTH, LV_PART_INDICATOR);
	lv_obj_set_style_border_color(slider, accent, LV_PART_INDICATOR);
	lv_obj_set_style_bg_color(slider, knob, LV_PART_KNOB);
	lv_obj_set_style_border_color(slider, lv_color_mix(ink, knob, BREEZE_KNOB_MIX), LV_PART_KNOB);
	lv_obj_set_style_border_opa(slider, LV_OPA_COVER, LV_PART_KNOB);
	lv_obj_set_style_border_width(slider, BREEZE_FRAME_WIDTH, LV_PART_KNOB);
	return true;
}

bool theme_paint_breeze_play(lv_obj_t *btn, lv_obj_t *icon, lv_color_t accent, bool dark) {
	if (!is_breeze()) {
		lv_obj_remove_local_style_prop(btn, LV_STYLE_OUTLINE_WIDTH, 0);
		return false;
	}
	lv_obj_set_style_bg_color(btn, breeze_fill(accent, dark), 0);
	lv_obj_set_style_bg_opa(btn, LV_OPA_COVER, 0);
	lv_obj_set_style_outline_width(btn, BREEZE_FRAME_WIDTH, 0);
	lv_obj_set_style_outline_pad(btn, -BREEZE_FRAME_WIDTH, 0);
	lv_obj_set_style_outline_color(btn, accent, 0);
	lv_obj_set_style_outline_opa(btn, LV_OPA_COVER, 0);
	if (icon) {
		lv_obj_set_style_image_recolor(icon, dark ? lv_color_white() : active->text_primary, 0);
		lv_obj_set_style_image_recolor_opa(icon, LV_OPA_COVER, 0);
	}
	return true;
}

void theme_apply_slider_knob(lv_obj_t *slider) {
	if (!slider || theme_paint_breeze_slider(slider, active->accent, active->dark)) {
		return;
	}
	bool dark = active->dark;
	lv_obj_set_style_bg_color(slider, active->accent, LV_PART_INDICATOR);
	lv_obj_set_style_border_width(slider, 0, LV_PART_INDICATOR);
	lv_obj_set_style_bg_color(slider, lv_color_white(), LV_PART_KNOB);
	lv_obj_set_style_border_color(slider, dark ? lv_color_black() : lv_color_make(120, 120, 120), LV_PART_KNOB);
	lv_obj_set_style_border_opa(slider, dark ? LV_OPA_10 : LV_OPA_COVER, LV_PART_KNOB);
	lv_obj_set_style_border_width(slider, dark ? 1 : 2, LV_PART_KNOB);
}

void theme_register_refresh(theme_refresh_cb_t cb) {
	if (!cb) {
		return;
	}

	if (refresh_cb_count == refresh_cb_capacity) {
		int wanted = refresh_cb_capacity ? refresh_cb_capacity * 2 : 16;
		theme_refresh_cb_t *grown = realloc(refresh_cbs, (size_t)wanted * sizeof(*grown));
		if (!grown) {
			// A device that cannot find a few dozen bytes has bigger problems,
			// but a registration must never be lost unnoticed.
			fprintf(stderr, "theme: out of memory for refresh callback number %d\n",
					refresh_cb_count + 1);
			return;
		}
		refresh_cbs = grown;
		refresh_cb_capacity = wanted;
	}

	refresh_cbs[refresh_cb_count++] = cb;
}

const theme_palette_t *theme(void) { return active; }

bool theme_is_dark(void) { return active->dark; }

void theme_set_dark(bool dark) {
	if (active->dark == dark) {
		return;
	}
	theme_toggle();
}

// Which palette the pages on screen were last walked for.
//
// lv_obj_report_style_change(NULL) walks every object of every screen and
// refreshes each one against its whole subtree. The pages here are built at
// startup and stay built, so that is the entire interface -- thousands of
// objects -- for a change that moves nothing but colours, and it takes far
// longer than a frame: the finger is still on the switch when it starts.
//
// A colour is read out of the style at draw time, so the page in front of the
// user is the only one that has to be walked at the moment of the change. The
// pages behind it are walked the first time they are shown again, which is
// where a redraw was going to happen anyway.
static unsigned palette_generation = 1;
static bool design_changed; // since the pages were built

static struct screen_generation {
	lv_obj_t *screen;
	unsigned generation;
} *screen_gens;
static int screen_gen_count;
static int screen_gen_capacity;

// True when `screen` still carries an older palette than the one in force, and
// records it as walked for this one. A screen this has never seen is taken as
// current, a colour being all it could have missed, until the design changes:
// it may have been built in the other one, whose sizes it still has.
//
// An allocation that fails costs a walk per page change rather than a page
// with the wrong colours, which is why the failure is silent here.
static bool screen_is_stale(lv_obj_t *screen) {
	for (int i = 0; i < screen_gen_count; i++) {
		if (screen_gens[i].screen != screen) {
			continue;
		}
		if (screen_gens[i].generation == palette_generation) {
			return false;
		}
		screen_gens[i].generation = palette_generation;
		return true;
	}

	if (screen_gen_count == screen_gen_capacity) {
		int wanted = screen_gen_capacity ? screen_gen_capacity * 2 : 32;
		struct screen_generation *grown = realloc(screen_gens, (size_t)wanted * sizeof(*grown));
		if (!grown) {
			return true;
		}
		screen_gens = grown;
		screen_gen_capacity = wanted;
	}

	screen_gens[screen_gen_count].screen = screen;
	screen_gens[screen_gen_count].generation = palette_generation;
	screen_gen_count++;
	return design_changed;
}

// Makes every object of a tree look again at which properties its styles hold.
// LVGL notes that when a style is put on, and from then on skips the properties
// it has not noted; a style that gains some when the design changes would go
// unseen. Taking a style off is what makes an object take note again.
static void relearn_props(lv_obj_t *obj) {
	lv_obj_add_style(obj, &none, LV_PART_ANY);
	lv_obj_remove_style(obj, &none, LV_PART_ANY);
	uint32_t count = lv_obj_get_child_count(obj);
	for (uint32_t i = 0; i < count; i++) {
		relearn_props(lv_obj_get_child(obj, (int32_t)i));
	}
}

// One tree, refreshed against the styles it carries. LV_STYLE_PROP_ANY takes
// the object's own properties and recurses into its children.
static void refresh_tree(lv_obj_t *obj) {
	if (obj) {
		lv_obj_enable_style_refresh(false); // once for the tree, below
		relearn_props(obj);
		lv_obj_enable_style_refresh(true);
		lv_obj_refresh_style(obj, LV_PART_ANY, LV_STYLE_PROP_ANY);
	}
}

void theme_notify_screen_shown(lv_obj_t *screen) {
	if (screen && screen_is_stale(screen)) {
		refresh_tree(screen);
	}
}

// Repaints after a palette change: the page on screen and the three layers the
// status bar, the player sheet and the popups live on, then the callbacks,
// which catch what cannot be expressed as a shared style -- an icon recoloured
// at runtime, the blurred artwork behind the controls. Those run for every
// page, on screen or not, and cost about as much as one frame in total.
static void refresh_all(void) {
	palette_generation++;

	lv_obj_t *screen = lv_screen_active();
	screen_is_stale(screen);
	refresh_tree(screen);
	refresh_tree(lv_layer_top());
	refresh_tree(lv_layer_sys());
	refresh_tree(lv_layer_bottom());

	for (int i = 0; i < refresh_cb_count; i++) {
		refresh_cbs[i]();
	}
}

void theme_toggle(void) {
	dark_selected = !dark_selected;
	rebuild_active();
	apply_palette();

	config_set_bool("ui", "dark_theme", active->dark);
	config_save();

	// The boot logo follows the theme and the accent; see bootlogo.h.
	bootlogo_follow(active->dark, accent_index);

	refresh_all();
}

void theme_set_accent(int index) {
	if (index < 0 || index >= THEME_ACCENT_COUNT) {
		index = 0;
	}
	accent_index = index;
	set_palette_accents();
	rebuild_active(); // the tint is drawn from the accent, so it moves with it
	apply_palette();

	config_set_int("ui", "accent", index);
	config_save();

	bootlogo_follow(active->dark, accent_index);

	refresh_all();
}

bool theme_dynamic_tint(void) { return dynamic_tint; }

void theme_set_dynamic_tint(bool on) {
	if (dynamic_tint == on) {
		return;
	}
	dynamic_tint = on;
	rebuild_active();
	apply_palette();

	config_set_bool("ui", "dynamic_tint", on);
	config_save();

	refresh_all();
}

theme_design_t theme_get_design(void) { return design; }

void theme_set_design(theme_design_t next) {
	if (next < 0 || next >= THEME_DESIGN_COUNT || next == design) {
		return;
	}
	design = next;
	design_changed = true;
	icons_use_breeze(is_breeze());
	set_palette_accents(); // the same accent, in the new design's shade
	rebuild_active();
	apply_palette();

	config_set_int("ui", "design", design);
	config_save();

	refresh_all();
}
