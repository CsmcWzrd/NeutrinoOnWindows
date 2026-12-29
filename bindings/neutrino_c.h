#ifndef NEUTRINO_C_H
#define NEUTRINO_C_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* Additive CMotive bridge. All calls, including close, belong to the UI thread.
   One live session per process. Opaque IDs are never native pointers. */
int64_t neutrino_open(void);
int neutrino_close(int64_t session);
int64_t neutrino_window(int64_t session,int width,int height,const char *title);
/* kinds: 1 label, 2 button, 3 textbox, 4 multiline, 5 checkbox, 6 progress square,
   7 radio, 8 toggle, 9 slider, 10 spinner, 11 password, 12 multiline label,
   13 progress bar, 14 listbox, 15 combo box, 16 scroll window, 17 rich-text code editor, 18 link label, 19 separator (Windows and Linux).
   The parent argument accepts a live window or same-session scroll-window ID.
   Nested child x/y are content-relative; the native C++ API is unchanged. */
int64_t neutrino_control(int64_t session,int64_t window,int kind,int x,int y,int width,int height,const char *text);
int neutrino_show(int64_t session,int64_t window);
int neutrino_run(int64_t session);
int neutrino_set_text(int64_t session,int64_t control,const char *text);
int neutrino_set_visible(int64_t session,int64_t control,int value);
int neutrino_set_enabled(int64_t session,int64_t control,int value);
int neutrino_set_layout(int64_t session,int64_t control,int x,int y,int width,int height);
int neutrino_set_checked(int64_t session,int64_t control,int value);
/* Slider/spinner values; progress controls accept integer percent 0..100. */
int neutrino_set_value(int64_t session,int64_t control,int value);
/* Native snapshot valid until the next get_text on this thread. */
const char *neutrino_get_text(int64_t session,int64_t control);
/* Nonblocking: process at most 128 Win32 messages, paint, return live window count. */
int neutrino_pump(int64_t session);
/* Events: 0 empty, 1 click, 2 focus, 3 blur, 4 text, 5 selection,
   6 key (Windows virtual key,modifier state), 7 scroll (x,y). Queue capacity 1024; drop newest.
   Poll copies the oldest event to the session's last-event fields.
   Empty poll clears last-event fields. Negative data are valid.
   Check last_error for errors. No native callback pointers enter EXZ code. */
int neutrino_poll_event(int64_t session);
int64_t neutrino_event_control(int64_t session);
int64_t neutrino_event_arg1(int64_t session);
int64_t neutrino_event_arg2(int64_t session);
int64_t neutrino_event_dropped(int64_t session);
/* Append-only list data: up to 4096 items and 4 MiB aggregate UTF-8 bytes.
   get_item is a thread-local snapshot valid until the next get_item.
   selected_index returns -1 for no selection; inspect last_error for failure. */
int neutrino_append_item(int64_t session,int64_t control,const char *value);
const char *neutrino_get_item(int64_t session,int64_t control,int index);
int neutrino_selected_index(int64_t session,int64_t control);
int neutrino_set_content_size(int64_t session,int64_t control,int width,int height);
int neutrino_set_scroll(int64_t session,int64_t control,int x,int y);
/* RC6 state queries. Negative numeric values are valid: inspect last_error.
   Range setter supports slider/spinner bounds -10000..10000.
   Slider ranges must increase; spinner ranges may be a single value.
   Multi-select affects subsequent pointer selections; existing rows remain
   until the next selection operation. Combo boxes remain single-select. */
int neutrino_get_value(int64_t session,int64_t control);
int neutrino_get_checked(int64_t session,int64_t control);
int neutrino_is_visible(int64_t session,int64_t control);
int neutrino_is_enabled(int64_t session,int64_t control);
int neutrino_item_count(int64_t session,int64_t control);
int neutrino_scroll_x(int64_t session,int64_t control);
int neutrino_scroll_y(int64_t session,int64_t control);
int neutrino_set_range(int64_t session,int64_t control,int minimum,int maximum);
/* Orientation supports slider and separator. */
int neutrino_set_vertical(int64_t session,int64_t control,int vertical);
int neutrino_set_multi_select(int64_t session,int64_t control,int multiple);
int neutrino_selected_count(int64_t session,int64_t control);
const char *neutrino_last_error(void);
#ifdef __cplusplus
}
#endif
#endif
