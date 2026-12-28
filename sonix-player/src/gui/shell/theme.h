#ifndef THEME_H
#define THEME_H

#include <stdbool.h>

#include "lvgl/lvgl.h"

// The handful of colours the whole UI is built from. Each design (see
// theme_design_t) has a dark and a light preset in theme.c; everything on
// screen pulls from the active one.
typedef struct {
	lv_color_t screen_bg;	   // page background
	lv_color_t surface;		   // list rows, cards
	lv_color_t surface_pressed; // the same, while a finger is on it
	lv_color_t panel;		   // status bar and the player's control block
	lv_color_t cover_bg;	   // behind the artwork, when a track has none
	lv_color_t text_primary;
	lv_color_t text_secondary;
	lv_color_t accent;		   // the blue used for active things
	bool dark;
} theme_palette_t;

// Shared styles. Widgets add these instead of setting colours themselves,
// which is what makes switching themes a one-liner: update the style, LVGL
// repaints everything using it.
extern lv_style_t theme_style_screen;
extern lv_style_t theme_style_panel;
extern lv_style_t theme_style_card;
extern lv_style_t theme_style_card_pressed;
extern lv_style_t theme_style_text;
extern lv_style_t theme_style_text_dim;
extern lv_style_t theme_style_icon;	  // image_recolor for monochrome icons
extern lv_style_t theme_style_switch; // the quiet neutral fill

// A plain accent-coloured fill. Anything that has to follow the accent colour
// without the page repainting it adds this instead of setting the colour by
// hand; a button takes theme_button_set() instead. A hand-set colour is a
// snapshot -- it keeps whichever accent was live when the page was built, and
// does not follow a later change.
extern lv_style_t theme_style_accent_bg;

// The unfilled part of a slider's track: the secondary text colour at low
// opacity, which reads as a quiet groove on both palettes.
extern lv_style_t theme_style_slider_track;

// What is written or drawn on an accent-filled button: a label's colour and an
// icon's recolour, white in Adwaita and the text colour in Breeze.
extern lv_style_t theme_style_accent_ink;

// The tick beside the chosen entry of a list and the chevron of what is on: an
// icon's recolour, green in Adwaita and the accent in Breeze.
extern lv_style_t theme_style_marked;

// The fill of a round button that deletes, and the same while pressed.
extern lv_style_t theme_style_negative_bg;
extern lv_style_t theme_style_negative_bg_pressed;

// The strip behind a page's title and corner buttons: nothing in Adwaita, the
// status bar's colour with a line under it in Breeze.
extern lv_style_t theme_style_header;

// The height of a one-line settings row. Breeze's are lower: they touch, and
// have no gap to make up for.
extern lv_style_t theme_style_line_row;

// The box a page keeps its rows in: how far under the header they start.
extern lv_style_t theme_style_page;
extern lv_style_t theme_style_page_inset; // when it starts with anything but a row

// The padding of a heading and of a line of text between rows.
extern lv_style_t theme_style_heading;
extern lv_style_t theme_style_note;
extern lv_style_t theme_style_loose_note; // flush with the cards in Adwaita

// The heading over a list of networks or devices: lighter than a page's own
// headings in Adwaita, the same in Breeze.
extern lv_style_t theme_style_list_heading;

// The side padding of a row with an icon first: a little less than a settings
// row's in Adwaita, the same in Breeze.
extern lv_style_t theme_style_row_inset;

// A heading placed by hand four pixels in, on a canvas of rows: Breeze moves it
// over the text of the rows.
extern lv_style_t theme_style_canvas_heading;

// What a page places by hand right under its title: a search field and all that
// follows it. Breeze keeps it off the header's line.
extern lv_style_t theme_style_under_header;

// A key of the on-screen keyboard, over the card style.
extern lv_style_t theme_style_key;

// Rounds the corners by `radius` in Adwaita (LV_RADIUS_CIRCLE for a pill), and
// by Breeze's one corner radius in Breeze. For cards, rows, fields and
// buttons; what is round in both designs sets its radius by hand. Once per
// object, when it is built.
void theme_add_corner(lv_obj_t *obj, int32_t radius);

// Shapes a list row or a page's card, `gap` pixels from its neighbours and a
// page padding away from the sides. Adwaita: a rounded card standing apart.
// Breeze: the rows of a list touch, run from edge to edge of the screen, and
// are told apart by a line. Only what is drawn grows, never the object, so the
// layout is the same in both. The row must not set a border by hand.
void theme_add_row(lv_obj_t *obj, int32_t gap);

// Undoes theme_add_row() on a row that shares its line with another one: an
// ordinary card in both designs.
void theme_row_alone(lv_obj_t *obj);

// The caption of a grid tile. In LV_STATE_USER_1 it takes two lines whatever
// its text, in Breeze: gridpage sets that when a caption of the page wraps.
void theme_add_tile_label(lv_obj_t *label);

// Shapes a text field: a corner, and in Breeze a frame, in the accent when it is
// the one being written in. That is always so for the only field of a page
// (`alone`); of several, it is the one in LV_STATE_FOCUSED.
void theme_add_field(lv_obj_t *field, bool alone);

// Shapes what floats over a dimmed page: a corner, and in Breeze a frame.
void theme_add_popup(lv_obj_t *obj, int32_t radius);

// Dresses an lv_switch, all its parts and states but its size. settingsrow_switch()
// is what pages use.
void theme_add_switch(lv_obj_t *sw);

// Dresses a button as the chosen one (`on`) or a quiet one: the accent fill or
// the neutral one, and in Breeze the frame around it. A label on it takes its
// ink from the button unless it has a colour of its own; an icon needs
// theme_style_accent_ink. It follows the theme by itself, and may be called
// again whenever the state changes.
void theme_button_set(lv_obj_t *btn, bool on);
void theme_button_set_cancel(lv_obj_t *btn); // the red one that stops a job
void theme_button_clear(lv_obj_t *btn);		 // takes the dress of theme_button_set() off again

// The red of an error and the green of a success, for what is coloured each
// time it is shown.
lv_color_t theme_negative(void);
lv_color_t theme_positive(void);

// The colours of a button by hand: the fill, and the label or icon on it.
lv_color_t theme_button_fill(bool on);
lv_color_t theme_button_ink(bool on);

// Anything that can't be expressed as a style -- an icon recoloured at runtime,
// the blurred artwork behind the controls -- registers a callback here and gets
// called after every switch.
typedef void (*theme_refresh_cb_t)(void);
void theme_register_refresh(theme_refresh_cb_t cb);

// The filled part of a slider and its knob. Adwaita: the plain accent and a
// white knob, with a ring that tells it from what is behind it: in the dark
// theme a hairline of black is plenty; in the light one the cards are nearly
// white too, so a white knob needs a real grey outline not to vanish into
// them. Breeze: the framed accent fill of a chosen button, and a knob in the
// button colour with the button's frame. Call it when the slider is built and
// from the page's theme-refresh callback -- the colours depend on the theme in
// force.
void theme_apply_slider_knob(lv_obj_t *slider);

// The same two for the player, whose accent can come from the sleeve and whose
// background is dark over one whatever the theme. Breeze's look only: false,
// and nothing painted, in Adwaita, where the caller paints its own.
bool theme_paint_breeze_slider(lv_obj_t *slider, lv_color_t accent, bool dark);
bool theme_paint_breeze_play(lv_obj_t *btn, lv_obj_t *icon, lv_color_t accent, bool dark);

// Builds the shared styles. Call once, before any screen is created.
void theme_init(void);

// Call with the page about to be put on screen. A theme, accent or tint change
// walks only the page the user is looking at; this is what walks a page that
// was hidden when the palette moved, and does nothing when it was not.
void theme_notify_screen_shown(lv_obj_t *screen);

const theme_palette_t *theme(void);
bool theme_is_dark(void);

// Switches between the dark and light presets and repaints the UI.
void theme_toggle(void);

// The design system the presets come from (Appearance > Style), chosen apart
// from dark or light and from the accent, persists in the config.
//   ADWAITA: GNOME's libadwaita, the default. Neutral greys, a pressed row
//            steps to a deeper grey at once.
//   BREEZE:  KDE Plasma 6's Breeze. Its blue-grey palette and accents, cards
//            in the View colour on the Window colour, and a pressed row that
//            fades into the accent with an accent frame, at Kirigami's
//            animation speeds. Buttons and switches are framed, with one
//            small corner radius for everything that is not round. The icons
//            are KDE's (see iconset.h).
typedef enum {
	THEME_DESIGN_ADWAITA,
	THEME_DESIGN_BREEZE,
	THEME_DESIGN_COUNT,
} theme_design_t;
theme_design_t theme_get_design(void);
void theme_set_design(theme_design_t design);

// The accent colour, chosen from a fixed set of presets (Appearance > Accent
// colour): 0 blue (default), 1 orange, 2 yellow, 3 green, 4 purple, 5 pink.
// Each design has its own shade of each; the index applies to both dark and
// light palettes and persists in the config.
#define THEME_ACCENT_COUNT 6
lv_color_t theme_accent_preset(int index);
int theme_get_accent(void);
void theme_set_accent(int index);

// Picks a specific theme rather than flipping; no-op when already active.
void theme_set_dark(bool dark);

// The dynamic tint (Appearance > Dynamic tint): the neutral colours --
// backgrounds, cards, the status bar -- borrow the accent's hue, the way
// Material You colours a system from one seed. Each colour keeps its brightest
// channel, so a tinted surface stays at the level the preset put it at instead
// of drifting towards the accent's own; text and the monochrome icons are left
// alone entirely. Off by default, persists in the config.
bool theme_dynamic_tint(void);
void theme_set_dynamic_tint(bool on);

#endif // THEME_H
