/* SPDX-FileCopyrightText: 2026 Waveshare
 * SPDX-License-Identifier: Apache-2.0 */
#include "example_support.h"
#include "bsp/touch.h"

#define MAX_CONTACTS 2
#define TARGET_SIZE 41
#define UPDATE_PERIOD_MS 20

typedef struct {
    lv_obj_t *target;
    lv_obj_t *coordinates;
    uint16_t x;
    uint16_t y;
} touch_marker_t;

static touch_marker_t markers[MAX_CONTACTS];
static lv_obj_t *contact_count;
static uint8_t displayed_count;

static lv_obj_t *centered_label(lv_obj_t *screen, const char *text, int x, int y, int width,
                                const lv_font_t *font)
{
    lv_obj_t *label = example_label(screen, text, x, y, width, font);
    lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
    return label;
}

static lv_obj_t *target_part(lv_obj_t *parent, int32_t width, int32_t height)
{
    lv_obj_t *part = lv_obj_create(parent);
    lv_obj_remove_style_all(part);
    lv_obj_set_size(part, width, height);
    lv_obj_remove_flag(part, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    return part;
}

static lv_obj_t *create_target(lv_obj_t *screen)
{
    lv_obj_t *target = target_part(screen, TARGET_SIZE, TARGET_SIZE);
    lv_obj_add_flag(target, LV_OBJ_FLAG_HIDDEN);

    lv_obj_t *ring = target_part(target, 27, 27);
    lv_obj_center(ring);
    lv_obj_set_style_radius(ring, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_border_color(ring, lv_color_black(), 0);
    lv_obj_set_style_border_width(ring, 2, 0);

    lv_obj_t *guides[] = {target_part(target, TARGET_SIZE, 3), target_part(target, 3, TARGET_SIZE)};
    for (unsigned i = 0; i < sizeof(guides) / sizeof(guides[0]); ++i) {
        lv_obj_center(guides[i]);
        lv_obj_set_style_bg_color(guides[i], lv_color_black(), 0);
        lv_obj_set_style_bg_opa(guides[i], LV_OPA_COVER, 0);
    }
    return target;
}

static void update_contacts(lv_timer_t *timer)
{
    (void)timer;
    esp_lcd_touch_point_data_t points[MAX_CONTACTS];
    const uint8_t count = bsp_touch_get_contacts(points, MAX_CONTACTS);
    const esp_lcd_touch_point_data_t *by_id[MAX_CONTACTS] = {0};

    for (uint8_t i = 0; i < count; ++i) {
        if (points[i].track_id < MAX_CONTACTS) {
            by_id[points[i].track_id] = &points[i];
        }
    }
    if (count != displayed_count) {
        displayed_count = count;
        lv_label_set_text_fmt(contact_count, "%u/%u", (unsigned)count, (unsigned)MAX_CONTACTS);
    }

    for (uint8_t id = 0; id < MAX_CONTACTS; ++id) {
        touch_marker_t *marker = &markers[id];
        const esp_lcd_touch_point_data_t *point = by_id[id];
        const bool hidden = lv_obj_has_flag(marker->target, LV_OBJ_FLAG_HIDDEN);
        if (!point) {
            if (!hidden) {
                lv_obj_add_flag(marker->target, LV_OBJ_FLAG_HIDDEN);
                lv_label_set_text_fmt(marker->coordinates, "ID %u   --", (unsigned)id);
            }
            continue;
        }
        if (!hidden && marker->x == point->x && marker->y == point->y) {
            continue;
        }

        marker->x = point->x;
        marker->y = point->y;
        lv_obj_set_pos(marker->target, (int32_t)marker->x - TARGET_SIZE / 2,
                       (int32_t)marker->y - TARGET_SIZE / 2);
        lv_obj_remove_flag(marker->target, LV_OBJ_FLAG_HIDDEN);
        lv_label_set_text_fmt(marker->coordinates, "ID %u   %u, %u", (unsigned)id,
                              (unsigned)marker->x, (unsigned)marker->y);
    }
}

void example_main(void)
{
    lv_obj_t *screen = example_screen_begin(NULL);
    centered_label(screen, "ESP32-S3-Touch-RLCD-4.2B", 20, 8, 360, &lv_font_montserrat_20);
    centered_label(screen, "Touch Test", 20, 35, 360, &lv_font_montserrat_16);
    contact_count = centered_label(screen, "0/2", 170, 58, 60, &lv_font_montserrat_16);

    for (uint8_t id = 0; id < MAX_CONTACTS; ++id) {
        markers[id].coordinates = centered_label(screen, "", 20 + id * 180, 85, 180,
                                                  &lv_font_montserrat_14);
        lv_label_set_text_fmt(markers[id].coordinates, "ID %u   --", (unsigned)id);
    }
    for (uint8_t id = 0; id < MAX_CONTACTS; ++id) {
        markers[id].target = create_target(screen);
    }

    ESP_ERROR_CHECK(lv_timer_create(update_contacts, UPDATE_PERIOD_MS, NULL) ? ESP_OK : ESP_ERR_NO_MEM);
    bsp_display_unlock();
}
