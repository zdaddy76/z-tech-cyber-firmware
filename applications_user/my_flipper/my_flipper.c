#include <furi.h>
#include <gui/gui.h>
#include <gui/view_port.h>
#include <input/input.h>
#include <storage/storage.h>

#define COUNTER_PATH APP_DATA_PATH("launches.txt")

typedef struct {
    FuriMessageQueue* input_queue;
    uint32_t launches;
} MyFlipperState;

static uint32_t load_launches(void) {
    Storage* storage = furi_record_open(RECORD_STORAGE);
    File* file = storage_file_alloc(storage);
    uint32_t launches = 0;

    if(storage_file_open(file, COUNTER_PATH, FSAM_READ, FSOM_OPEN_EXISTING)) {
        storage_file_read(file, &launches, sizeof(launches));
    }
    storage_file_close(file);
    storage_file_free(file);
    furi_record_close(RECORD_STORAGE);
    return launches;
}

static void save_launches(uint32_t launches) {
    Storage* storage = furi_record_open(RECORD_STORAGE);
    storage_common_mkdir(storage, APP_DATA_PATH(""));
    File* file = storage_file_alloc(storage);

    if(storage_file_open(file, COUNTER_PATH, FSAM_WRITE, FSOM_CREATE_ALWAYS)) {
        storage_file_write(file, &launches, sizeof(launches));
    }
    storage_file_close(file);
    storage_file_free(file);
    furi_record_close(RECORD_STORAGE);
}

static void draw_callback(Canvas* canvas, void* context) {
    MyFlipperState* state = context;
    char launches_text[32];
    snprintf(launches_text, sizeof(launches_text), "Launches: %lu", state->launches);

    canvas_clear(canvas);
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 3, 13, "Z TECH CYBER");
    canvas_set_font(canvas, FontSecondary);
    canvas_draw_str(canvas, 3, 30, "Cyber toolkit online");
    canvas_draw_str(canvas, 3, 44, launches_text);
    canvas_draw_str(canvas, 3, 61, "Back: exit");
}

static void input_callback(InputEvent* event, void* context) {
    MyFlipperState* state = context;
    furi_message_queue_put(state->input_queue, event, 0);
}

int32_t my_flipper_app(void* p) {
    UNUSED(p);
    MyFlipperState state = {
        .input_queue = furi_message_queue_alloc(8, sizeof(InputEvent)),
        .launches = load_launches() + 1,
    };
    save_launches(state.launches);

    ViewPort* view_port = view_port_alloc();
    view_port_draw_callback_set(view_port, draw_callback, &state);
    view_port_input_callback_set(view_port, input_callback, &state);

    Gui* gui = furi_record_open(RECORD_GUI);
    gui_add_view_port(gui, view_port, GuiLayerFullscreen);

    InputEvent event;
    bool running = true;
    while(running) {
        if(furi_message_queue_get(state.input_queue, &event, FuriWaitForever) == FuriStatusOk) {
            if((event.type == InputTypeShort || event.type == InputTypeLong) &&
               event.key == InputKeyBack) {
                running = false;
            }
        }
    }

    gui_remove_view_port(gui, view_port);
    furi_record_close(RECORD_GUI);
    view_port_free(view_port);
    furi_message_queue_free(state.input_queue);
    return 0;
}
