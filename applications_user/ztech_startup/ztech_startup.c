#include <furi.h>
#include <gui/gui.h>
#include <gui/view_port.h>
#include "ztech_logo.h"

static void ztech_draw(Canvas* canvas, void* context) {
    UNUSED(context);
    canvas_clear(canvas);
    canvas_draw_xbm(canvas, 0, 0, ZTECH_LOGO_WIDTH, ZTECH_LOGO_HEIGHT, ztech_logo_bits);
}

int32_t ztech_startup_app(void* p) {
    UNUSED(p);
    ViewPort* view_port = view_port_alloc();
    view_port_draw_callback_set(view_port, ztech_draw, NULL);
    Gui* gui = furi_record_open(RECORD_GUI);
    gui_add_view_port(gui, view_port, GuiLayerFullscreen);
    view_port_update(view_port);
    furi_delay_ms(1400);
    gui_remove_view_port(gui, view_port);
    furi_record_close(RECORD_GUI);
    view_port_free(view_port);
    return 0;
}
