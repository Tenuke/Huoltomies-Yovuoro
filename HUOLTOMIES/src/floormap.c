#include <stdio.h>
#include "floormap.h"
#include "map.h"
#include "shift.h"
#include "video.h"
#include "font.h"
#include "ui.h"

#define C_BLACK   0
#define C_BLUE    1
#define C_GRAY    7
#define C_DGRAY   8
#define C_LCYAN   11
#define C_YELLOW  14
#define C_WHITE   15

typedef struct {
    int room;
    int x;
    int y;
    int w;
    int h;
} MapBox;

/* Schematic floor plan. Floors are stacked as in the building: 3rd
   floor at the top, then 2nd, 1st, basement and the yard. Each floor
   has stairwell A with two apartments, stairwell B with two
   apartments. The basement corridor connects the technical rooms. */
static const MapBox boxes[] = {
    /* 3. krs */
    { ROOM_APT5,    40,  52,  88, 46 },
    { ROOM_STAIR_A3, 134, 52, 76, 46 },
    { ROOM_APT6,    216, 52,  88, 46 },
    { ROOM_APT11,   336, 52,  88, 46 },
    { ROOM_STAIR_B3, 430, 52, 76, 46 },
    { ROOM_APT12,   512, 52,  88, 46 },
    /* 2. krs */
    { ROOM_APT3,    40, 132,  88, 46 },
    { ROOM_STAIR_A2, 134, 132, 76, 46 },
    { ROOM_APT4,    216, 132, 88, 46 },
    { ROOM_APT9,    336, 132, 88, 46 },
    { ROOM_STAIR_B2, 430, 132, 76, 46 },
    { ROOM_APT10,   512, 132, 88, 46 },
    /* 1. krs */
    { ROOM_APT1,     40, 212, 88, 46 },
    { ROOM_STAIR_A1, 134, 212, 76, 46 },
    { ROOM_APT2,    216, 212, 88, 46 },
    { ROOM_APT7,    336, 212, 88, 46 },
    { ROOM_STAIR_B1, 430, 212, 76, 46 },
    { ROOM_APT8,    512, 212, 88, 46 },
    /* Kellari */
    { ROOM_HEAT,      45, 292, 118, 46 },
    { ROOM_VENT,     169, 292, 120, 46 },
    { ROOM_KELLARI,  295, 292,  92, 46 },
    { ROOM_ELECTRIC, 393, 292, 110, 46 },
    { ROOM_STORAGE,  509, 292,  86, 46 },
    /* Ulkona */
    { ROOM_PIHA,     250, 372, 140, 46 }
};

#define BOX_COUNT (int)(sizeof(boxes) / sizeof(boxes[0]))

static const char * const short_names[ROOM_COUNT] = {
    "PIHA",
    "PORRAS A", "PORRAS A", "PORRAS A",
    "PORRAS B", "PORRAS B", "PORRAS B",
    "ASUNTO 1", "ASUNTO 2", "ASUNTO 3", "ASUNTO 4", "ASUNTO 5",
    "ASUNTO 6", "ASUNTO 7", "ASUNTO 8", "ASUNTO 9", "ASUNTO 10",
    "ASUNTO 11", "ASUNTO 12",
    "KELLARI",
    "LAMMONJAKOHUONE",
    "IV-KONEHUONE",
    "SAHKOPAAKESKUS",
    "VARASTO"
};

static int is_stairwell(int room)
{
    return room >= ROOM_STAIR_A1 && room <= ROOM_STAIR_B3;
}

static void centered_in_box(const MapBox *b, int y, const char *text,
                            unsigned char color)
{
    font_draw_text(b->x + (b->w - font_text_width(text, 1)) / 2, y, text,
                   color, 1);
}

static unsigned char task_color(int task, int status)
{
    if (status == SHIFT_TASK_ORDERED)
        return C_LCYAN;
    if (status == SHIFT_TASK_LOGGED)
        return C_YELLOW;
    return (unsigned char)shift_urgency_color(shift_task_urgency(task));
}

static void draw_box(const MapBox *b)
{
    int visited, current, border, fill, i, n, task, slot, st;
    char num[2];

    visited = map_room_visited(b->room);
    current = (map_room() == b->room);
    border = current ? C_YELLOW : (visited ? C_GRAY : C_DGRAY);
    fill = visited ? C_BLUE : C_BLACK;

    video_fill_rect(b->x, b->y, b->w, b->h, fill);
    if (current) {
        video_fill_rect(b->x, b->y, b->w, 2, border);
        video_fill_rect(b->x, b->y + b->h - 2, b->w, 2, border);
        video_fill_rect(b->x, b->y, 2, b->h, border);
        video_fill_rect(b->x + b->w - 2, b->y, 2, b->h, border);
    } else {
        video_fill_rect(b->x, b->y, b->w, 1, border);
        video_fill_rect(b->x, b->y + b->h - 1, b->w, 1, border);
        video_fill_rect(b->x, b->y, 1, b->h, border);
        video_fill_rect(b->x + b->w - 1, b->y, 1, b->h, border);
    }

    if (visited)
        centered_in_box(b, b->y + 5, short_names[b->room], C_WHITE);
    else
        centered_in_box(b, b->y + 5, "?", C_DGRAY);
    if (current)
        centered_in_box(b, b->y + 17, "OLET TASSA", C_YELLOW);
    else if (visited && is_stairwell(b->room))
        centered_in_box(b, b->y + 17, "PORTAAT", C_LCYAN);

    /* Open task numbers in the room. Fixed tasks are not shown. */
    n = shift_active_count();
    slot = 0;
    for (i = 0; i < n && slot < 4; ++i) {
        task = shift_active_task(i);
        if (task < 0 || shift_task_room(task) != b->room)
            continue;
        st = shift_task_status(task);
        if (st == SHIFT_TASK_DONE || st == SHIFT_TASK_HANDED ||
            st == SHIFT_TASK_PRO)
            continue;
        num[0] = (char)('1' + task);
        num[1] = 0;
        font_draw_text(b->x + 7 + slot * 12, b->y + 31, num,
                       task_color(task, st), 1);
        ++slot;
    }
}

void floormap_draw(void)
{
    static const char * const headers[5] = {
        "3. KRS", "2. KRS", "1. KRS", "KELLARIKERROS", "ULKONA"
    };
    static const int header_y[5] = { 30, 110, 190, 270, 350 };
    char buf[32];
    int i;

    video_clear(C_BLACK);
    font_draw_text((VGA_WIDTH - font_text_width("KARTTA", 2)) / 2, 6,
                   "KARTTA", C_YELLOW, 2);
    sprintf(buf, "KAYDYT HUONEET %d/%d", map_visited_count(), ROOM_COUNT);
    font_draw_text(VGA_WIDTH - 24 - font_text_width(buf, 1), 12, buf,
                   C_GRAY, 1);

    for (i = 0; i < 5; ++i) {
        font_draw_text(24, header_y[i] + 4, headers[i], C_LCYAN, 1);
        video_fill_rect(24, header_y[i] + 14, 592, 1, C_DGRAY);
    }
    for (i = 0; i < BOX_COUNT; ++i)
        draw_box(&boxes[i]);

    font_draw_text(24, 434,
                   "NUMERO = AVOIN TEHTAVA   KELTAINEN REUNA = OLET TASSA",
                   C_GRAY, 1);
    font_draw_text((VGA_WIDTH - font_text_width("P / ESC = SULJE", 1)) / 2,
                   454, "P / ESC = SULJE", C_GRAY, 1);
}

void floormap_show(void)
{
    int key;

    floormap_draw();
    for (;;) {
        key = ui_wait_key();
        if (key == KEY_ESC || key == KEY_ENTER)
            return;
        if ((key & 0xFF) == 'p' || (key & 0xFF) == 'P')
            return;
    }
}
