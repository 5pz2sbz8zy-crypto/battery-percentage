/* SPDX-License-Identifier: GPL-3.0-only */
#include "rv_api.h"
#include "rv_ui.h"
#include "rv_sites.h"
#include "rv_menus.h"
#include "osos-2.0.5.h"

static rv_extension_handle self;
static struct rv_timer *timer;
static char text[4] = "--";
static unsigned samples[12], count, pos, sum;
static int previous = -2;
static int show_percentage = 1;
enum { KEY_SHOW_PERCENTAGE = 1 };

static const struct rv_setting settings[] = {
    RV_SETTING_BOOL(KEY_SHOW_PERCENTAGE, "Battery %", 1),
};
static const struct rv_menu_entry entries[] = {
    RV_MENU_ENTRY(RV_MENU_SETTINGS, RV_SETTINGS_LEGAL,
        RV_ROW_SETTING("Battery %", KEY_SHOW_PERCENTAGE),
        .host = "appearance", .host_screen = "appearance", .host_after = "now-playing-cover",
        .pane = RV_PANE(.caption_setting = KEY_SHOW_PERCENTAGE,
                        .bitmap = RV_BITMAP("battery-icon"))),
};

/* Draw only after the known status bar background has been copied. */
static uint32_t field(uint32_t view, unsigned offset)
{
    return *(const uint32_t *)(uintptr_t)(view + offset);
}
static const uint8_t digits[11][7] = {
 {14,17,19,21,25,17,14}, {4,12,4,4,4,4,14},
 {14,17,1,2,4,8,31}, {30,1,1,14,1,1,30},
 {2,6,10,18,31,2,2}, {31,16,16,30,1,1,30},
 {14,16,16,30,17,17,14}, {31,1,2,4,8,8,8},
 {14,17,17,14,17,17,14}, {14,17,17,15,1,1,14},
 {25,26,2,4,8,11,19}
};
static void paint(void *context, int x, int y)
{
    unsigned n = 0;
    while (n < 3 && text[n] >= '0' && text[n] <= '9') ++n;
    if (!n) return;
    uint8_t *gc = context;
    uint8_t *bitmap = *(uint8_t **)(gc + GraphicsContext_bitmap);
    if (!bitmap) return;
    int32_t ox = *(const int32_t *)(gc + GraphicsContext_origin_x);
    int32_t oy = *(const int32_t *)(gc + GraphicsContext_origin_y);
    rv_color color = rv_gfx_stock_text(0xff000000u);
    uint8_t ink[4] = { (uint8_t)(color >> 16), (uint8_t)(color >> 8),
                       (uint8_t)color, 255 };
    x -= (int)(n+1)*7-1;
    for (unsigned i=0;i<=n;++i) {
        unsigned digit = i==n ? 10 : (unsigned)(text[i]-'0');
        for (int row=0;row<9;++row) for (int col=0;col<5;++col) {
            if (!(digits[digit][row*7/9] & (16u>>col))) continue;
            int32_t rect[4]={y+row,x+col,y+row+1,x+col+2};
            /* Same surface/origin/clip contract as core graphics.h. */
            rect[0] += oy; rect[2] += oy;
            rect[1] += ox; rect[3] += ox;
            Surface_FillRect(bitmap + 4, rect, ink, GraphicsDrawMode_Copy,
                             gc + GraphicsContext_clip_top);
        }
        x+=7;
    }
}
/* Keep the stock title inside the space preceding the widest (100%) label.
 * Only touch the documented title of the split white status bar. */
static struct { uint32_t view; int original, limited; } title_sizes[16];
static unsigned title_slot;
static void fit_title(uint32_t parent, int right)
{
    void *title = View_FindViewById((void *)(uintptr_t)parent, RES_StatusBarWhite_Text);
    if (!title) return;
    uint32_t v = (uint32_t)(uintptr_t)title;
    if (field(v, View_parent) != parent) return;
    const int32_t *bounds = (const int32_t *)(uintptr_t)(v + View_bounds);
    int width = bounds[3] - bounds[1];
    int limit = right - 54 - 27 - 3 - bounds[1];
    if (limit < 24 || width < 24 || width > 160) return;
    unsigned i;
    for (i=0;i<16;++i) if (title_sizes[i].view == v) break;
    if (i<16 && width == title_sizes[i].limited) {
        if (!show_percentage) {
            int original = title_sizes[i].original;
            title_sizes[i].view = 0;
            View_SetWidth(title, original);
        }
        return;
    }
    if (!show_percentage || width <= limit) return;
    if (i==16) i = title_slot++ % 16;
    title_sizes[i].view = v;
    title_sizes[i].original = width;
    title_sizes[i].limited = limit;
    View_SetWidth(title, limit);
}
static uint32_t observe(uint32_t a, uint32_t b, uint32_t c, uint32_t d,
                        const void *next, uint32_t e, uint32_t f)
{
    uint32_t view=rv_hook_added(next);
    uint32_t result=rv_hook_next(next,a,b,c,d,e,f);
    if (!view || !a || !d) return result;
    uint32_t parent=field(view,View_parent);
    if (!parent) return result;
    uint32_t id=field(parent,View_id)&0x7fffffffu;
    if (id!=RES_StatusBarWhite_Template && id!=RES_StatusBar_Template &&
        id!=RES_NowPlaying_StatusBarWhite_Template &&
        id!=RES_NowPlaying_StatusBarWhite_Template_Default) return result;
    const int32_t *r=(const int32_t *)(uintptr_t)d;
    int width=r[3]-r[1], height=r[2]-r[0];
    if ((width!=160 && width!=320) || height!=20) return result;
    if (width == 160 && id == RES_StatusBarWhite_Template) fit_title(parent, r[3]);
    if (!show_percentage) return result;
    /* Keep room for playback and other stock indicators. */
    paint((void *)(uintptr_t)a,r[3]-54,r[0]+5);
    return result;
}
static const struct rv_hook hooks[] = { RV_HOOK_FILTER(RV_SITE_BitmapView_Blit_call, observe),
    RV_HOOK_FILTER(RV_SITE_BitmapView_TileBlit_call, observe) };
static void update(void *arg)
{
    (void)arg;
    int gauge = GameSystem_GetBatteryLevel();
    if (gauge < 0 || gauge > 22) return;
    if (count == 12) sum -= samples[pos];
    else count++;
    samples[pos] = (unsigned)gauge;
    sum += samples[pos];
    pos = (pos + 1) % 12;
    unsigned denominator = count * 22;
    int percent = (int)((sum * 100 + denominator / 2) / denominator);
    if (percent == previous) return;
    previous = percent;
    unsigned n = 0;
    if (percent < 0) { text[n++] = '-'; text[n++] = '-'; }
    else if (percent == 100) { text[n++] = '1'; text[n++] = '0'; text[n++] = '0'; }
    else {
        if (percent >= 10) text[n++] = '0' + percent / 10;
        text[n++] = '0' + percent % 10;
    }
    text[n] = 0;
    rv_ui_refresh(self, NULL);
}
static void changed(uint16_t key)
{
    if (key == RV_SETTING_KEY_ALL || key == KEY_SHOW_PERCENTAGE) {
        show_percentage = rv_setting_get_int(self, KEY_SHOW_PERCENTAGE) != 0;
        if (key == KEY_SHOW_PERCENTAGE) rv_setting_flush();
        rv_ui_refresh(self, NULL);
    }
    if (key == RV_SETTING_KEY_ALL && !timer)
        timer = rv_timer_start(self, 5000, 1, update, NULL);
}
static const struct rv_descriptor extension = {
    .size = sizeof extension, .setting_changed = changed,
    RV_HOOKS(hooks),
    RV_SETTINGS(settings),
    RV_ENTRIES(entries),
};
const struct rv_descriptor *rv_module_entry(rv_extension_handle handle)
{
    self = handle;
    return &extension;
}
