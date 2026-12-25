#include <stdio.h>
#include <string.h>
#include "test23.h"
#include "shift.h"
#include "heating.h"
#include "world.h"
#include "map.h"
#include "save.h"
#include "stats.h"

static int v23_step;
static int v23_fail;
static char v23_fbuf[1600];

#define CHECK(c) do { ++v23_step; if (!(c)) { \
    v23_fail = 1; printf("V23 FAIL %d L%d\n", v23_step, __LINE__); } } while (0)
#define SE(a, b) (strcmp((a), (b)) == 0)

static void fresh(int start, int diff, int ch, unsigned long seed)
{
    world_reset();
    shift_set_challenge(ch);
    shift_set_start_night(start);
    shift_set_difficulty(diff);
    shift_set_seed(seed);
    shift_init();
}

static int file_has(const char *path, const char *needle)
{
    FILE *f;
    int n;

    f = fopen(path, "rb");
    if (f == 0)
        return 0;
    n = (int)fread(v23_fbuf, 1, sizeof(v23_fbuf) - 1, f);
    fclose(f);
    v23_fbuf[n] = 0;
    return strstr(v23_fbuf, needle) != 0;
}

/* Copy a v6 save as a v5 file: no COLLEAGUE or COL lines. */
static int write_v5(const char *src, const char *dst)
{
    FILE *in, *out;
    char line[256];

    in = fopen(src, "rb");
    if (in == 0)
        return 0;
    out = fopen(dst, "wb");
    if (out == 0) {
        fclose(in);
        return 0;
    }
    while (fgets(line, sizeof(line), in) != 0) {
        if (strncmp(line, "COLLEAGUE", 9) == 0 ||
            strncmp(line, "COL ", 4) == 0)
            continue;
        if (strncmp(line, "HUOLTO-SAVE 6", 13) == 0)
            line[12] = '5';
        fputs(line, out);
    }
    fclose(in);
    fclose(out);
    return 1;
}

static int state_equal(const ShiftState *a, const ShiftState *b)
{
    int i;

#define SD(x, tag) do { if (x) { printf("SD %s\n", tag); return 0; } } while (0)
    SD(a->night != b->night, "night");
    SD(a->elapsed_min != b->elapsed_min, "elapsed");
    SD(a->next_pump_stop != b->next_pump_stop, "pump");
    SD(a->budget_left != b->budget_left, "bleft");
    SD(a->budget_spent != b->budget_spent, "bspent");
    SD(a->spent_total != b->spent_total, "spent");
    SD(a->handled_total != b->handled_total, "handled");
    SD(a->difficulty != b->difficulty, "diff");
    SD(a->best_night_handled != b->best_night_handled, "best");
    SD(a->start_night != b->start_night, "start");
    SD(a->seed != b->seed, "seed");
    SD(a->challenge != b->challenge, "ch");
    SD(a->night_report_count != b->night_report_count, "nrep");
    SD(a->colleague_used != b->colleague_used, "colused");
    for (i = 0; i < SHIFT_TASK_COUNT; ++i) {
        SD(a->defs[i] != b->defs[i], "defs");
        SD(a->log_opt[i] != b->log_opt[i], "log");
        SD(a->report_acked[i] != b->report_acked[i], "acked");
        SD(a->report_min[i] != b->report_min[i], "rmin");
        SD(a->order_state[i] != b->order_state[i], "ost");
        SD(a->order_arrive[i] != b->order_arrive[i], "oar");
        SD(a->order_finish[i] != b->order_finish[i], "ofi");
        SD(a->order_price[i] != b->order_price[i], "opr");
        SD(a->pro_event_pending[i] != b->pro_event_pending[i], "pev");
        SD(a->carried[i] != b->carried[i], "car");
        SD(a->worsened[i] != b->worsened[i], "wor");
        SD(a->consequence[i] != b->consequence[i], "cons");
        SD(a->col_state[i] != b->col_state[i], "cst");
        SD(a->col_finish[i] != b->col_finish[i], "cfi");
        SD(a->col_fee[i] != b->col_fee[i], "cfe");
        SD(a->col_event[i] != b->col_event[i], "cev");
    }
    for (i = 0; i < SHIFT_NIGHTS; ++i) {
        SD(a->reports[i].night != b->reports[i].night, "rn");
        SD(a->reports[i].handled != b->reports[i].handled, "rh");
        SD(a->reports[i].tasks != b->reports[i].tasks, "rt");
        SD(a->reports[i].spent != b->reports[i].spent, "rs");
        SD(a->reports[i].consequence_count !=
           b->reports[i].consequence_count, "rc");
        SD(a->reports[i].consequence_fee !=
           b->reports[i].consequence_fee, "rf");
    }
#undef SD
    return 1;
}

static void check_night7(void)
{
    const NightReport *rep;
    int i, obj, n, mean;
    const char *res;
    char tbuf[8];

    fresh(7, SHIFT_DIFF_NORMAL, SHIFT_CH_NONE, 0);
    CHECK(shift_night() == 7);
    CHECK(shift_is_last_night() == 1);
    CHECK(shift_task_count() == 7);
    CHECK(shift_budget_left() == 1000 && shift_budget_available() == 1000);
    CHECK(shift_handled_total() == 0);
    CHECK(shift_counts_in_stats() == 0);
    CHECK(shift_challenge() == SHIFT_CH_NONE);
    CHECK(shift_challenge_passed() == -1);
    CHECK(shift_challenge_goal_text()[0] == 0);
    CHECK(shift_report_minute(0) == 10 && shift_report_minute(1) == 30 &&
          shift_report_minute(2) == 50 && shift_report_minute(3) == 70 &&
          shift_report_minute(4) == 90 && shift_report_minute(5) == 0 &&
          shift_report_minute(6) == 40);
    CHECK(strstr(shift_task_title(0), "PATTERI ON YLHAALTA KYLMAA") != 0);
    CHECK(strstr(shift_task_title(1), "PORRASHUONEEN LAMPPU ON PIMEA") != 0);
    CHECK(strstr(shift_task_title(2), "LAMMIN VESI VIIVYTTAA") != 0);
    CHECK(strstr(shift_task_title(3), "SAHKOT POIS PAALTA") != 0);
    CHECK(strstr(shift_task_title(4), "KELLARIN VALO ON VAARAN VARINEN")
          != 0);
    CHECK(strstr(shift_task_title(5), "PATTERI ON KYLMA (ASUNTO 12)")
          != 0);
    CHECK(strstr(shift_task_title(6), "PATTERIT OVAT HAALEITA (ASUNTO 1)")
          != 0);
    CHECK(SE(shift_report_tone(4), "PUHELIAS"));
    CHECK(SE(shift_pro_name(0), "LVI-ASENTAJA"));
    CHECK(shift_pro_base_price(0) == 110 &&
          shift_pro_work_minutes(0) == 45);
    CHECK(SE(shift_pro_name(1), "SAHKOMIES"));
    CHECK(shift_pro_base_price(1) == 90 &&
          shift_pro_work_minutes(1) == 30);
    CHECK(shift_pro_base_price(2) == 110 &&
          shift_pro_work_minutes(2) == 45);
    CHECK(SE(shift_pro_name(3), "SAHKOMIES"));
    CHECK(shift_pro_base_price(3) == 120 &&
          shift_pro_work_minutes(3) == 45);
    CHECK(shift_pro_base_price(4) == 90 && shift_pro_work_minutes(4) == 30);
    CHECK(shift_pro_base_price(5) == 150 && shift_pro_work_minutes(5) == 60);
    CHECK(shift_pro_base_price(6) == 160 && shift_pro_work_minutes(6) == 45);
    for (i = 0; i < 7; ++i)
        CHECK(shift_colleague_eligible(i) == 1);
    CHECK(shift_report_minute(0) > 0 && !shift_task_arrived(0));

    /* New faults from night 7 are active at the start. */
    CHECK(heating_apt_radiator_air() == 3);
    mean = heating_network_radiator_temp();
    CHECK(heating_apartment_radiator_temp(3) == 22 + (mean - 22) / 2);
    CHECK(heating_apartment_radiator_temp(1) == mean);
    CHECK(world_stair_lamp_burnt() == 1);
    CHECK(heating_dhw_pump_stopped() == 1);
    CHECK(world_apt_fuse_blown() == 1);
    CHECK(heating_strainer_clogged() == 1);
    CHECK(heating_radiator_valve_open() == 0);
    CHECK(heating_has_alarm() == 1);
    CHECK(SE(shift_log_option_text(4, 0), "TARKISTUS: EI VIKAA, VALO PALAA."));
    CHECK(shift_log_option_good(4, 0) == 1 && shift_log_option_good(4, 1) == 1);
    CHECK(shift_log_option_minutes(4, 0) == 1 &&
          shift_log_option_minutes(4, 1) == 3);

    shift_advance_minutes(130);
    CHECK(shift_minutes_elapsed() == 130);
    for (i = 0; i < 7; ++i)
        shift_ack_report(i);
    CHECK(shift_pending_report() == -1);
    CHECK(shift_active_count() == 7);

    /* Task 1: bleed the radiator of apartment 3. */
    map_set_room(ROOM_APT3);
    obj = world_object_at(1, 7);
    CHECK(obj >= 0);
    CHECK(SE(world_object_action_label(obj), "ILMAA PATTERI"));
    res = world_do_action(obj);
    CHECK(SE(res, "PATTERI ILMATTU. PATTERI LAMPENEE."));
    CHECK(heating_apt_radiator_air() == 0);
    CHECK(heating_apartment_radiator_temp(3) ==
          heating_network_radiator_temp());
    CHECK(shift_minutes_elapsed() == 134);
    CHECK(shift_task_status(0) == SHIFT_TASK_DONE);

    /* Task 2: change the stairwell lamp, 12 EUR spare part. */
    map_set_room(ROOM_STAIR_B1);
    obj = world_object_at(16, 1);
    CHECK(obj >= 0);
    CHECK(SE(world_object_line(obj, 0),
             "VALAISIN ON PIMEA. LAMPPU ON PALANUT."));
    CHECK(SE(world_object_action_label(obj), "VAIHDA LAMPPU"));
    res = world_do_action(obj);
    CHECK(SE(res, "LAMPPU VAIHDETTU. VALO SYTTYI."));
    CHECK(world_stair_lamp_burnt() == 0);
    CHECK(shift_minutes_elapsed() == 139);
    CHECK(shift_budget_left() == 988 && shift_budget_spent() == 12);
    CHECK(shift_task_status(1) == SHIFT_TASK_DONE);
    CHECK(SE(world_object_line(obj, 0), "VALAISIN PALAA."));

    /* Task 3: restart the domestic hot water circulation pump. */
    map_set_room(ROOM_HEAT);
    obj = world_object_at(16, 2);
    CHECK(obj >= 0);
    CHECK(SE(world_object_line(obj, 0), "PUMPPU SEISOO. LAMMIN VESI JAHTYY."));
    CHECK(SE(world_object_action_label(obj), "KAYNNISTA KAYTTOVESIPUMPPU"));
    res = world_do_action(obj);
    CHECK(SE(res, "KAYTTOVESIKIERON PUMPPU KAYNNISTYI."));
    CHECK(heating_dhw_pump_stopped() == 0);
    CHECK(shift_minutes_elapsed() == 144);
    CHECK(shift_task_status(2) == SHIFT_TASK_DONE);
    CHECK(SE(world_object_line(obj, 0), "KAYNNISSA. LAMMIN VESI KIERTAA."));

    /* Task 4: reset the blown apartment fuse 9. */
    map_set_room(ROOM_ELECTRIC);
    obj = world_object_at(12, 2);
    CHECK(obj >= 0);
    CHECK(SE(world_object_line(obj, 0), "ASUNNON 9 SULAKE ON PALANUT."));
    CHECK(SE(world_object_action_label(obj), "PALAUTA SULAKE"));
    res = world_do_action(obj);
    CHECK(SE(res, "SULAKE PALAUTETTU. SAHKOT TOIMIVAT."));
    CHECK(world_apt_fuse_blown() == 0);
    CHECK(shift_minutes_elapsed() == 149);
    CHECK(shift_task_status(3) == SHIFT_TASK_DONE);

    /* Task 5: false alarm, closed by the check log. */
    shift_log_task(4, 0);
    CHECK(shift_minutes_elapsed() == 150);
    CHECK(shift_task_status(4) == SHIFT_TASK_DONE);

    /* Task 6: open the radiator valve of apartment 12. */
    map_set_room(ROOM_APT12);
    obj = world_object_at(2, 1);
    CHECK(obj >= 0);
    CHECK(SE(world_object_action_label(obj), "AVAA PATTERIVENTTIILI"));
    res = world_do_action(obj);
    CHECK(SE(res, "VENTTIILI AVATTU. PATTERI ALKAA LAMMETA."));
    CHECK(heating_radiator_valve_open() == 1);
    CHECK(shift_minutes_elapsed() == 155);
    CHECK(shift_task_status(5) == SHIFT_TASK_DONE);

    /* Task 7: clean the clogged strainer. */
    map_set_room(ROOM_HEAT);
    obj = world_object_at(16, 1);
    CHECK(obj >= 0);
    CHECK(SE(world_object_action_label(obj), "PUHDISTA SIHTI"));
    res = world_do_action(obj);
    CHECK(SE(res, "SIHTI PUHDISTETTU. VIRTAUS PALAUTUI."));
    CHECK(heating_strainer_clogged() == 0);
    CHECK(shift_minutes_elapsed() == 165);
    CHECK(shift_task_status(6) == SHIFT_TASK_DONE);

    shift_log_task(0, 0);
    shift_log_task(1, 0);
    shift_log_task(2, 0);
    shift_log_task(3, 0);
    shift_log_task(6, 0);
    CHECK(shift_minutes_elapsed() == 170);
    for (i = 0; i < 7; ++i)
        CHECK(shift_task_status(i) == SHIFT_TASK_DONE);
    CHECK(heating_has_alarm() == 0);
    CHECK(shift_note_count() >= 1);
    CHECK(SE(shift_grade_text(), "YOVUORO HOIDETTU HYVIN."));

    shift_finish_night();
    CHECK(shift_handled_total() == 7);
    CHECK(shift_best_night_handled() == 7);
    CHECK(shift_spent_total() == 12);
    CHECK(shift_budget_spent() == 12 && shift_budget_left() == 988);
    CHECK(shift_report_count() == 1);
    rep = shift_night_report(0);
    CHECK(rep != 0);
    if (rep != 0) {
        CHECK(rep->night == 7 && rep->handled == 7 && rep->tasks == 7 &&
              rep->spent == 12 && rep->consequence_count == 0 &&
              rep->consequence_fee == 0);
        CHECK(SE(shift_report_grade_text(rep), "HYVA YO"));
        CHECK(SE(shift_report_note_text(rep), "KAIKKI TEHTAVAT HOIDETTU."));
    }
    CHECK(SE(shift_report_grade_text(0), ""));
    CHECK(strstr(shift_report_note_text(0), "") != 0);
    CHECK(SE(shift_report_note_text(0), ""));
    n = shift_feedback_count();
    CHECK(n >= 1 && n <= 4);
    for (i = 0; i < n; ++i) {
        CHECK(shift_feedback_speaker(i)[0] != 0);
        CHECK(shift_feedback_line(i, 0)[0] != 0);
        CHECK(shift_feedback_line(i, 1)[0] != 0);
    }
    CHECK(shift_feedback_speaker(n)[0] == 0);
    CHECK(shift_feedback_line(0, 2)[0] == 0);
    CHECK(SE(shift_satisfaction_text(), "KIITTELEVIA"));
    CHECK(SE(shift_condition_text(), "HYVA"));
    CHECK(SE(shift_campaign_satisfaction_text(), "KIITTELEVIA"));
    CHECK(SE(shift_campaign_condition_text(), "HYVA"));
    CHECK(SE(shift_campaign_grade_text(), "KAMPANJA HOIDETTU ERINOMAISESTI."));
    for (i = 0; i < 7; ++i)
        CHECK(shift_task_consequence(i) == SHIFT_CONS_NONE);

    /* Finishing twice and asking for a next night change nothing. */
    shift_finish_night();
    CHECK(shift_handled_total() == 7);
    CHECK(shift_report_count() == 1);
    CHECK(shift_spent_total() == 12);
    CHECK(shift_next_night() == 0);
    CHECK(shift_night() == 7 && shift_is_last_night() == 1);

    /* Night 7 clock text for the final view. */
    shift_night_text(tbuf);
    CHECK(SE(tbuf, "YO 7/7"));
}

static void check_feedback(void)
{
    const NightReport *rep;
    int i, n, found;

    /* Night 4 left untouched: consequence complaint comes first. */
    fresh(4, SHIFT_DIFF_NORMAL, SHIFT_CH_NONE, 0);
    shift_advance_minutes(200);
    for (i = 0; i < 7; ++i)
        shift_ack_report(i);
    shift_finish_night();
    CHECK(shift_handled_total() == 0);
    CHECK(shift_report_count() == 1);
    rep = shift_night_report(0);
    CHECK(rep != 0);
    if (rep != 0) {
        CHECK(rep->night == 4 && rep->handled == 0 && rep->tasks == 7 &&
              rep->spent == 150 && rep->consequence_count == 1 &&
              rep->consequence_fee == 150);
        CHECK(SE(shift_report_grade_text(rep), "LISALASKUJA"));
        CHECK(SE(shift_report_note_text(rep), "LISALASKUJA 1, YHTEENSA 150 EUR."));
    }
    CHECK(SE(shift_satisfaction_text(), "VALITTAVIA"));
    CHECK(SE(shift_condition_text(), "HEIKENTYNYT"));
    n = shift_feedback_count();
    CHECK(n >= 1 && n <= 4);
    CHECK(SE(shift_feedback_speaker(0), "ASUNTO 12 (HYSTERINEN)"));
    CHECK(SE(shift_feedback_line(0, 0), "KUKAAN EI KAYNYT!"));
    CHECK(SE(shift_feedback_line(0, 1), "VESIVAHINKO, LISALASKU 150 EUR."));

    /* Night 5 left untouched: three extra bills, 320 EUR. */
    fresh(5, SHIFT_DIFF_NORMAL, SHIFT_CH_NONE, 0);
    shift_finish_night();
    CHECK(shift_report_count() == 1);
    rep = shift_night_report(0);
    CHECK(rep != 0);
    if (rep != 0) {
        CHECK(rep->night == 5 && rep->handled == 0 && rep->tasks == 7 &&
              rep->spent == 320 && rep->consequence_count == 3 &&
              rep->consequence_fee == 320);
        CHECK(SE(shift_report_grade_text(rep), "LISALASKUJA"));
        CHECK(SE(shift_report_note_text(rep), "LISALASKUJA 3, YHTEENSA 320 EUR."));
    }
    CHECK(SE(shift_satisfaction_text(), "VALITTAVIA"));
    CHECK(SE(shift_condition_text(), "HEIKENTYNYT"));
    CHECK(shift_task_consequence(0) == SHIFT_CONS_VENT);
    CHECK(shift_task_consequence(1) == SHIFT_CONS_VENT);
    CHECK(shift_task_consequence(4) == SHIFT_CONS_APT);
    found = 0;
    n = shift_feedback_count();
    for (i = 0; i < n; ++i) {
        if (SE(shift_feedback_line(i, 0), "KUKAAN EI KAYNYT!") &&
            SE(shift_feedback_line(i, 1),
               "VESIVAHINKO, LISALASKU 200 EUR."))
            found = 1;
    }
    CHECK(found == 1);

    /* Night 1 untouched: no consequences, weak night, low grades. */
    fresh(1, SHIFT_DIFF_NORMAL, SHIFT_CH_NONE, 0);
    shift_finish_night();
    rep = shift_night_report(0);
    CHECK(rep != 0);
    if (rep != 0) {
        CHECK(rep->night == 1 && rep->handled == 0 && rep->tasks == 6 &&
              rep->spent == 0 && rep->consequence_count == 0 &&
              rep->consequence_fee == 0);
        CHECK(SE(shift_report_grade_text(rep), "HEIKKO YO"));
        CHECK(SE(shift_report_note_text(rep), "EI YHTAAN TEHTAVAA HOIDETTU."));
    }
    CHECK(SE(shift_satisfaction_text(), "VALITTAVIA"));
    CHECK(SE(shift_condition_text(), "HEIKENTYNYT"));
    CHECK(SE(shift_campaign_satisfaction_text(), "VALITTAVIA"));
    CHECK(SE(shift_campaign_condition_text(), "HEIKENTYNYT"));
    CHECK(SE(shift_campaign_grade_text(),
             "KAMPANJA JAETTI LIIAN MONELTA OSIN KESKEN."));
    n = shift_feedback_count();
    CHECK(n >= 1 && n <= 4);
    for (i = 0; i < n; ++i) {
        CHECK(shift_feedback_speaker(i)[0] != 0);
        CHECK(shift_feedback_line(i, 0)[0] != 0);
    }
    /* The last index cannot be read past the list. */
    CHECK(shift_feedback_speaker(4)[0] == 0);
    CHECK(shift_feedback_line(4, 0)[0] == 0);
}

static void check_colleague(void)
{
    const NightReport *rep;
    char buf[8];
    int ok;

    /* Normal difficulty: one call per night, only simple tasks. */
    fresh(4, SHIFT_DIFF_NORMAL, SHIFT_CH_NONE, 0);
    CHECK(shift_colleague_limit() == 1);
    CHECK(shift_colleague_used() == 0);
    shift_advance_minutes(200);
    for (ok = 0; ok < 7; ++ok)
        shift_ack_report(ok);
    CHECK(shift_colleague_eligible(0) == 0);
    CHECK(SE(shift_colleague_deny_text(0),
             "TYOKAVERI EI HOIDA TATA VIKAA. TILAA AMMATTILAINEN."));
    CHECK(shift_colleague_do(0) == 0);
    CHECK(shift_colleague_eligible(1) == 0);
    CHECK(SE(shift_colleague_deny_text(1),
             "TYOKAVERI EI HOIDA TATA VIKAA. TILAA AMMATTILAINEN."));
    CHECK(shift_colleague_eligible(4) == 1);
    CHECK(shift_colleague_eligible(5) == 1);
    CHECK(shift_colleague_price(4) == 90);
    CHECK(SE(shift_colleague_deny_text(4), ""));
    CHECK(shift_colleague_do(4) == 1);
    CHECK(shift_colleague_used() == 1);
    CHECK(shift_budget_left() == 910 && shift_budget_spent() == 90);
    CHECK(shift_colleague_state(4) == SHIFT_COL_ACTIVE);
    CHECK(shift_colleague_finish_minute(4) == 255);
    shift_colleague_finish_text(4, buf);
    CHECK(SE(buf, "02:15"));
    CHECK(SE(shift_colleague_deny_text(4), "TYOKAVERI ON JO MATKALLA."));
    CHECK(shift_colleague_can(5) == 0);
    CHECK(SE(shift_colleague_deny_text(5),
             "TYOKAVERIN SOITOT LOPPUVAT TALTA YOLTA."));
    CHECK(shift_colleague_do(5) == 0);
    CHECK(shift_budget_left() == 910);
    shift_advance_minutes(55);
    CHECK(shift_minutes_elapsed() == 255);
    CHECK(shift_colleague_state(4) == SHIFT_COL_DONE);
    CHECK(shift_colleague_finish_minute(4) == -1);
    CHECK(shift_pending_col_event() == 4);
    CHECK(shift_task_status(4) == SHIFT_TASK_PRO);
    CHECK(SE(shift_colleague_deny_text(4), "TYOKAVERI ON JO HOITANUT TAMAN."));
    shift_ack_col_event(4);
    CHECK(shift_pending_col_event() == -1);
    shift_ack_col_event(4);
    CHECK(shift_pending_col_event() == -1);

    /* Finishing the night: the colleague task counts as handled. */
    shift_finish_night();
    CHECK(shift_handled_total() == 1);
    CHECK(shift_spent_total() == 240);
    CHECK(shift_report_count() == 1);
    rep = shift_night_report(0);
    CHECK(rep != 0);
    if (rep != 0)
        CHECK(rep->night == 4 && rep->handled == 1 && rep->tasks == 7 &&
              rep->spent == 240 && rep->consequence_count == 1 &&
              rep->consequence_fee == 150);
    CHECK(shift_campaign_tasks() == 28);
    CHECK(shift_next_night() == 1);
    CHECK(shift_night() == 5);
    CHECK(shift_colleague_used() == 0);
    CHECK(shift_colleague_state(4) == SHIFT_COL_NONE);
    CHECK(shift_task_status(4) == SHIFT_TASK_OPEN);

    /* Calm difficulty allows two calls per night. */
    fresh(4, SHIFT_DIFF_CALM, SHIFT_CH_NONE, 0);
    CHECK(shift_colleague_limit() == 2);
    shift_advance_minutes(200);
    for (ok = 0; ok < 7; ++ok)
        shift_ack_report(ok);
    CHECK(shift_colleague_do(4) == 1);
    CHECK(shift_colleague_do(5) == 1);
    CHECK(shift_colleague_used() == 2);
    CHECK(shift_budget_left() == 1020 && shift_budget_spent() == 180);
    CHECK(shift_colleague_finish_minute(5) == 260);
    CHECK(shift_colleague_can(6) == 0);
    CHECK(shift_colleague_do(6) == 0);
    shift_advance_minutes(60);
    CHECK(shift_colleague_state(4) == SHIFT_COL_DONE);
    CHECK(shift_pending_col_event() == 4);
    shift_ack_col_event(4);
    CHECK(shift_colleague_state(5) == SHIFT_COL_DONE);
    CHECK(shift_pending_col_event() == 5);
    shift_ack_col_event(5);
    CHECK(shift_pending_col_event() == -1);
    CHECK(shift_task_status(5) == SHIFT_TASK_PRO);

    /* Busy difficulty: one call. */
    fresh(1, SHIFT_DIFF_BUSY, SHIFT_CH_NONE, 0);
    CHECK(shift_colleague_limit() == 1);

    /* The colleague cannot be called before the report has arrived. */
    fresh(4, SHIFT_DIFF_NORMAL, SHIFT_CH_NONE, 0);
    CHECK(shift_task_arrived(4) == 0);
    CHECK(shift_colleague_eligible(4) == 1);
    CHECK(shift_colleague_do(4) == 0);
    CHECK(SE(shift_colleague_deny_text(4), "ILMOITUS EI OLE VIELA TULLUT."));
}

static void check_challenges(void)
{
    const NightReport *rep;
    int i, obj, res_ok;
    const char *res;

    CHECK(SE(shift_challenge_name(SHIFT_CH_POOR), "KOYHA YO"));
    CHECK(SE(shift_challenge_name(SHIFT_CH_CLEAN), "PUHDAS POYTA"));
    CHECK(SE(shift_challenge_name(SHIFT_CH_FULL), "KOKO KAMPANJA"));
    CHECK(SE(shift_challenge_name(SHIFT_CH_NONE), ""));
    CHECK(SE(shift_challenge_code(SHIFT_CH_POOR), "KOYHA_YO"));
    CHECK(SE(shift_challenge_code(SHIFT_CH_CLEAN), "PUHDAS_POYTA"));
    CHECK(SE(shift_challenge_code(SHIFT_CH_FULL), "KOKO_KAMPANJA"));
    CHECK(shift_challenge_line(SHIFT_CH_POOR)[0] != 0);
    CHECK(shift_challenge_line(SHIFT_CH_CLEAN)[0] != 0);
    CHECK(shift_challenge_line(SHIFT_CH_FULL)[0] != 0);

    /* KOYHA YO: night 4, 400 EUR, 6 of 7 tasks. Pass with 6 logs. */
    fresh(4, SHIFT_DIFF_CALM, SHIFT_CH_POOR, 12345);
    CHECK(shift_challenge() == SHIFT_CH_POOR);
    CHECK(shift_night() == 4 && shift_start_night() == 4);
    CHECK(shift_difficulty() == SHIFT_DIFF_NORMAL);
    CHECK(shift_seed() == 0);
    CHECK(shift_budget_left() == 400 && shift_budget_available() == 400);
    CHECK(shift_budget_start() == 1000);
    CHECK(shift_is_last_night() == 1);
    CHECK(shift_challenge_end_night() == 4);
    CHECK(shift_campaign_tasks() == 7 && shift_nights_played() == 1);
    CHECK(shift_counts_in_stats() == 1);
    CHECK(strstr(shift_challenge_goal_text(), "6/7") != 0);
    CHECK(shift_challenge_passed() == 0);
    shift_advance_minutes(200);
    for (i = 0; i < 7; ++i)
        shift_ack_report(i);
    for (i = 1; i < 7; ++i)
        shift_log_task(i, 1);
    CHECK(shift_minutes_elapsed() == 218);
    shift_finish_night();
    CHECK(shift_handled_total() == 6);
    CHECK(shift_spent_total() == 150);
    CHECK(shift_budget_left() == 250);
    CHECK(shift_challenge_passed() == 1);
    rep = shift_night_report(0);
    CHECK(rep != 0);
    if (rep != 0)
        CHECK(rep->night == 4 && rep->handled == 6 && rep->tasks == 7 &&
              rep->spent == 150 && rep->consequence_count == 1 &&
              rep->consequence_fee == 150);
    CHECK(shift_is_last_night() == 1);
    CHECK(shift_next_night() == 0);

    /* KOYHA YO failed: nothing done. */
    fresh(4, SHIFT_DIFF_NORMAL, SHIFT_CH_POOR, 0);
    shift_finish_night();
    CHECK(shift_handled_total() == 0);
    CHECK(shift_challenge_passed() == 0);
    CHECK(shift_budget_left() == 250);

    /* PUHDAS POYTA: night 5, no extra bills. Pass without consequences. */
    fresh(5, SHIFT_DIFF_BUSY, SHIFT_CH_CLEAN, 99);
    CHECK(shift_challenge() == SHIFT_CH_CLEAN);
    CHECK(shift_night() == 5 && shift_start_night() == 5);
    CHECK(shift_difficulty() == SHIFT_DIFF_NORMAL);
    CHECK(shift_seed() == 0);
    CHECK(shift_budget_left() == 1000);
    CHECK(shift_is_last_night() == 1);
    CHECK(shift_challenge_end_night() == 5);
    CHECK(shift_campaign_tasks() == 7 && shift_nights_played() == 1);
    CHECK(shift_counts_in_stats() == 1);
    CHECK(strstr(shift_challenge_goal_text(), "LISALASKUA") != 0);
    shift_advance_minutes(200);
    for (i = 0; i < 7; ++i)
        shift_ack_report(i);
    CHECK(shift_active_count() == 7);

    /* Fix the IV fuse (task 1), reset the apartment fuse? No: close the
       apartment main valve (task 5) and order the contactor (task 2). */
    map_set_room(ROOM_VENT);
    obj = world_object_at(8, 3);
    CHECK(obj >= 0);
    res = world_do_action(obj);
    CHECK(SE(res, "SULAKE VAIHDETTU. ILMAVAIHTO KAYNNISTYI."));
    CHECK(shift_minutes_elapsed() == 205);
    map_set_room(ROOM_APT4);
    obj = world_object_at(18, 1);
    CHECK(obj >= 0);
    res = world_do_action(obj);
    CHECK(SE(res, "PAANEVENTTIILI SULJETTU. VUOTO LAKKASI."));
    CHECK(shift_minutes_elapsed() == 210);
    shift_log_task(0, 0);
    shift_log_task(4, 0);
    CHECK(shift_minutes_elapsed() == 212);
    shift_log_task(1, 1);
    CHECK(shift_minutes_elapsed() == 215);
    CHECK(shift_task_status(1) == SHIFT_TASK_LOGGED);
    CHECK(shift_pro_price_now(1) == 240);
    CHECK(shift_order_do(1) == 1);
    CHECK(shift_budget_left() == 760);
    shift_advance_minutes(135);
    CHECK(shift_minutes_elapsed() == 350);
    CHECK(shift_order_state(1) == SHIFT_ORDER_DONE);
    CHECK(shift_task_status(1) == SHIFT_TASK_PRO);
    shift_ack_pro_event(1);
    CHECK(shift_pending_pro_event() == -1);
    shift_finish_night();
    CHECK(shift_handled_total() == 3);
    CHECK(shift_spent_total() == 240);
    CHECK(shift_challenge_passed() == 1);
    rep = shift_night_report(0);
    CHECK(rep != 0);
    if (rep != 0)
        CHECK(rep->night == 5 && rep->handled == 3 && rep->tasks == 7 &&
              rep->spent == 240 && rep->consequence_count == 0 &&
              rep->consequence_fee == 0);
    CHECK(SE(shift_satisfaction_text(), "VALITTAVIA"));
    CHECK(SE(shift_condition_text(), "HEIKENTYNYT"));

    /* PUHDAS POYTA failed: three severe faults left untreated. */
    fresh(5, SHIFT_DIFF_NORMAL, SHIFT_CH_CLEAN, 0);
    shift_finish_night();
    CHECK(shift_handled_total() == 0);
    CHECK(shift_spent_total() == 320);
    CHECK(shift_budget_left() == 680);
    CHECK(shift_challenge_passed() == 0);
    rep = shift_night_report(0);
    CHECK(rep != 0);
    if (rep != 0)
        CHECK(rep->consequence_count == 3 && rep->consequence_fee == 320 &&
              SE(shift_report_grade_text(rep), "LISALASKUJA"));

    /* KOKO KAMPANJA: seven nights, 43/46 tasks, max 3500 EUR. */
    fresh(1, SHIFT_DIFF_CALM, SHIFT_CH_FULL, 777);
    CHECK(shift_challenge() == SHIFT_CH_FULL);
    CHECK(shift_night() == 1 && shift_start_night() == 1);
    CHECK(shift_difficulty() == SHIFT_DIFF_NORMAL);
    CHECK(shift_seed() == 0);
    CHECK(shift_budget_left() == 1000);
    CHECK(shift_is_last_night() == 0);
    CHECK(shift_challenge_end_night() == 7);
    CHECK(shift_campaign_tasks() == 46 && shift_nights_played() == 7);
    CHECK(shift_counts_in_stats() == 1);
    CHECK(shift_challenge_passed() == 0);
    CHECK(strstr(shift_challenge_goal_text(), "43/46") != 0);
    CHECK(strstr(shift_challenge_goal_text(), "3500") != 0);

    /* Statistics: normal campaign counts, practice does not. */
    fresh(1, SHIFT_DIFF_NORMAL, SHIFT_CH_NONE, 0);
    CHECK(shift_counts_in_stats() == 1);
    CHECK(shift_challenge_passed() == -1);
    fresh(3, SHIFT_DIFF_NORMAL, SHIFT_CH_NONE, 0);
    CHECK(shift_counts_in_stats() == 0);
    res_ok = shift_challenge_goal_text()[0] == 0;
    CHECK(res_ok);
}

static void check_stats(void)
{
    Stats st;

    CHECK(SE(stats_challenge_label("KOYHA_YO"), "KOYHA YO"));
    CHECK(SE(stats_challenge_label("PUHDAS_POYTA"), "PUHDAS POYTA"));
    CHECK(SE(stats_challenge_label("KOKO_KAMPANJA"), "KOKO KAMPANJA"));
    CHECK(SE(stats_challenge_label(""), ""));
    CHECK(SE(stats_challenge_label("TUNTEMATON"), ""));

    stats_set_file("H23STA.REC");
    remove("H23STA.REC");
    stats_set_date("2026-12-24");
    stats_record(6, 6, 150, SHIFT_DIFF_NORMAL, 1, "KOYHA_YO");
    stats_record(43, 7, 2600, SHIFT_DIFF_NORMAL, 7, "KOKO_KAMPANJA");
    CHECK(stats_load(&st) == 1);
    CHECK(st.campaigns == 2 && st.count == 2);
    CHECK(SE(st.history[0].challenge, "KOYHA_YO"));
    CHECK(st.history[0].handled == 6 && st.history[0].best_night == 6 &&
          st.history[0].spent == 150 &&
          st.history[0].difficulty == SHIFT_DIFF_NORMAL &&
          st.history[0].nights == 1);
    CHECK(SE(st.history[0].date, "2026-12-24"));
    CHECK(SE(st.history[1].challenge, "KOKO_KAMPANJA"));
    CHECK(st.history[1].handled == 43 && st.history[1].spent == 2600 &&
          st.history[1].nights == 7);
    CHECK(st.best_handled == 43 && st.best_night == 7 &&
          st.lowest_spent == 150);
    remove("H23STA.REC");
    CHECK(stats_load(&st) == 0);
    CHECK(st.campaigns == 0 && st.count == 0);
}

static void check_save_v6(void)
{
    ShiftState before, after;
    HeatingState hs;
    SaveSlotInfo info;
    const NightReport *rep;
    char hline[96];
    int i, ok;

    /* Challenge is saved and shown in the slot info. */
    save_set_slot_base("H23S");
    save_slot_clear(1);
    save_slot_clear(2);
    save_slot_clear(3);
    save_select_slot(1);
    fresh(1, SHIFT_DIFF_CALM, SHIFT_CH_FULL, 0);
    shift_advance_minutes(10);
    CHECK(save_game() == 1);
    CHECK(file_has("H23S.SAV", "HUOLTO-SAVE 6"));
    CHECK(file_has("H23S.SAV", "CHALLENGE 3"));
    CHECK(file_has("H23S.SAV", "NREPORTS 0"));
    CHECK(file_has("H23S.SAV", "COLLEAGUE 0"));
    CHECK(file_has("H23S.SAV", "COL 0 0 -1 0 0"));
    CHECK(save_slot_info(1, &info) == 1);
    CHECK(info.valid == 1 && info.challenge == SHIFT_CH_FULL);
    CHECK(info.night == 1 && info.elapsed_min == 10);
    fresh(3, SHIFT_DIFF_BUSY, SHIFT_CH_NONE, 0);
    CHECK(shift_challenge() == SHIFT_CH_NONE);
    CHECK(save_slot_info(1, &info) == 1 && info.challenge == SHIFT_CH_FULL);
    CHECK(save_load() == 1);
    CHECK(shift_challenge() == SHIFT_CH_FULL);
    CHECK(shift_night() == 1 && shift_start_night() == 1);
    CHECK(shift_difficulty() == SHIFT_DIFF_NORMAL);
    CHECK(shift_seed() == 0);
    CHECK(shift_minutes_elapsed() == 10);
    CHECK(shift_counts_in_stats() == 1);
    CHECK(shift_challenge_passed() == 0);
    save_slot_clear(1);
    save_slot_clear(2);
    save_slot_clear(3);

    /* Colleague call and night report survive a save and load. */
    save_set_slot_base("HUOLTO");
    save_select_slot(1);
    save_set_file("H23.TST");
    save_clear();
    fresh(5, SHIFT_DIFF_NORMAL, SHIFT_CH_NONE, 0);
    shift_advance_minutes(200);
    for (i = 0; i < 7; ++i)
        shift_ack_report(i);
    CHECK(shift_colleague_do(2) == 1);
    CHECK(shift_colleague_finish_minute(2) == 260);
    shift_advance_minutes(60);
    CHECK(shift_minutes_elapsed() == 260);
    CHECK(shift_colleague_state(2) == SHIFT_COL_DONE);
    CHECK(shift_pending_col_event() == 2);
    shift_ack_col_event(2);
    shift_finish_night();
    CHECK(shift_handled_total() == 1);
    CHECK(shift_spent_total() == 410);
    CHECK(shift_report_count() == 1);
    shift_get_state(&before);
    CHECK(before.colleague_used == 1);
    CHECK(before.col_state[2] == SHIFT_COL_DONE);
    CHECK(before.col_finish[2] == 260);
    CHECK(before.col_fee[2] == 90);
    CHECK(before.night_report_count == 1);
    CHECK(before.reports[0].night == 5 && before.reports[0].handled == 1 &&
          before.reports[0].tasks == 7 && before.reports[0].spent == 410 &&
          before.reports[0].consequence_count == 3 &&
          before.reports[0].consequence_fee == 320);
    heating_get_state(&hs);
    sprintf(hline, "HEAT %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d",
            hs.pump_stopped, hs.pump_noise_fault, hs.pressure_fault,
            hs.valve_stuck, hs.supply_sensor_fault, hs.return_sensor_fault,
            hs.outdoor_sensor_mode, hs.dhw_sensor_mode,
            hs.radiator_valve_open, hs.radiator_leak,
            hs.pressure_sensor_fault, hs.flow_switch_fault,
            hs.supply_wire_fault, hs.motor_tripped, hs.strainer_clogged,
            hs.apt_valve_closed, hs.apartment_leak, hs.apt_radiator_air,
            hs.dhw_pump_stopped);
    CHECK(save_game() == 1);
    CHECK(file_has("H23.TST", "HUOLTO-SAVE 6"));
    CHECK(file_has("H23.TST", "CHALLENGE 0"));
    CHECK(file_has("H23.TST", "NREPORTS 1"));
    CHECK(file_has("H23.TST", "NREPORT 5 1 7 3 410 320"));
    CHECK(file_has("H23.TST", "COLLEAGUE 1"));
    CHECK(file_has("H23.TST", "COL 2 2 260 90 0"));
    CHECK(file_has("H23.TST", "WORLD 0 0 0 0 0 0"));
    CHECK(file_has("H23.TST", hline));

    /* Wreck the state, then load the save back. */
    fresh(1, SHIFT_DIFF_CALM, SHIFT_CH_POOR, 0);
    save_set_file("H23.TST");
    CHECK(shift_challenge() == SHIFT_CH_POOR);
    CHECK(save_load() == 1);
    shift_get_state(&after);
    CHECK(state_equal(&before, &after) == 1);
    CHECK(shift_challenge() == SHIFT_CH_NONE);
    CHECK(shift_night() == 5);
    CHECK(shift_colleague_used() == 1);
    CHECK(shift_colleague_state(2) == SHIFT_COL_DONE);
    CHECK(shift_pending_col_event() == -1);
    CHECK(shift_report_count() == 1);
    rep = shift_night_report(0);
    CHECK(rep != 0 && rep->night == 5 && rep->handled == 1);
    CHECK(SE(shift_report_note_text(rep),
             "LISALASKUJA 3, YHTEENSA 320 EUR."));
    ok = shift_next_night();
    CHECK(ok == 1 && shift_night() == 6);
    CHECK(shift_colleague_used() == 0);
    CHECK(shift_colleague_state(2) == SHIFT_COL_NONE);

    /* First 0.23.0 draft format (HUOLTO-SAVE 5): no COLLEAGUE lines. */
    CHECK(write_v5("H23.TST", "H23V5.TST") == 1);
    CHECK(file_has("H23V5.TST", "HUOLTO-SAVE 5"));
    CHECK(!file_has("H23V5.TST", "COLLEAGUE"));
    fresh(1, SHIFT_DIFF_CALM, SHIFT_CH_POOR, 0);
    save_set_file("H23V5.TST");
    CHECK(save_load() == 1);
    CHECK(shift_night() == 5);
    CHECK(shift_challenge() == SHIFT_CH_NONE);
    CHECK(shift_report_count() == 1);
    CHECK(shift_handled_total() == 1 && shift_spent_total() == 410);
    CHECK(shift_colleague_used() == 0);
    CHECK(shift_colleague_state(2) == SHIFT_COL_NONE);
    CHECK(shift_pending_col_event() == -1);
    remove("H23V5.TST");
    remove("H23V5.BAK");
    save_set_file("H23.TST");
    save_clear();
    remove("H23.TST");
    remove("H23.BAK");
    save_set_file("HUOLTO.TST");
    save_clear();
}

static void check_heating_world(void)
{
    WorldState ws, bad;
    HeatingState hs;
    int mean;

    heating_init();
    CHECK(heating_has_alarm() == 0);
    heating_set_apt_radiator_air(3);
    CHECK(heating_has_alarm() == 1);
    CHECK(heating_apt_radiator_air() == 3);
    mean = heating_network_radiator_temp();
    CHECK(heating_apartment_radiator_temp(3) == 22 + (mean - 22) / 2);
    CHECK(heating_apartment_radiator_temp(1) == mean);
    CHECK(heating_bleed_radiator(3) == 1);
    CHECK(heating_apt_radiator_air() == 0);
    CHECK(heating_bleed_radiator(3) == 0);
    CHECK(heating_has_alarm() == 0);
    heating_set_apt_radiator_air(13);
    CHECK(heating_apt_radiator_air() == 0);
    heating_set_apt_radiator_air(-1);
    CHECK(heating_apt_radiator_air() == 0);
    heating_set_dhw_pump_stopped(1);
    CHECK(heating_has_alarm() == 1 && heating_dhw_pump_stopped() == 1);
    CHECK(heating_restart_dhw_pump() == 1);
    CHECK(heating_dhw_pump_stopped() == 0);
    CHECK(heating_restart_dhw_pump() == 0);
    CHECK(heating_has_alarm() == 0);

    /* New state fields go through the raw state and are validated. */
    heating_init();
    heating_set_apt_radiator_air(7);
    heating_set_dhw_pump_stopped(1);
    heating_get_state(&hs);
    CHECK(hs.apt_radiator_air == 7 && hs.dhw_pump_stopped == 1);
    heating_init();
    CHECK(heating_apt_radiator_air() == 0 && heating_dhw_pump_stopped() == 0);
    CHECK(heating_set_state(&hs) == 1);
    CHECK(heating_apt_radiator_air() == 7 && heating_dhw_pump_stopped() == 1);
    hs.apt_radiator_air = 13;
    CHECK(heating_set_state(&hs) == 0);
    heating_get_state(&hs);
    hs.apt_radiator_air = 2;
    hs.dhw_pump_stopped = 2;
    CHECK(heating_set_state(&hs) == 0);

    world_reset();
    world_set_stair_lamp_burnt(1);
    world_set_apt_fuse_blown(1);
    world_get_state(&ws);
    CHECK(ws.stair_lamp_burnt == 1 && ws.apt_fuse_blown == 1);
    bad = ws;
    bad.stair_lamp_burnt = 2;
    CHECK(world_set_state(&bad) == 0);
    bad = ws;
    bad.apt_fuse_blown = 2;
    CHECK(world_set_state(&bad) == 0);
    world_set_stair_lamp_burnt(0);
    world_set_apt_fuse_blown(0);
    world_get_state(&ws);
    CHECK(ws.stair_lamp_burnt == 0 && ws.apt_fuse_blown == 0);
    world_set_stair_lamp_burnt(1);
    world_set_apt_fuse_blown(1);
    world_set_state(&ws);
    world_get_state(&ws);
    CHECK(ws.stair_lamp_burnt == 0 && ws.apt_fuse_blown == 0);
}

int run_test_v23(void)
{
    v23_step = 0;
    v23_fail = 0;

    check_heating_world();
    check_night7();
    check_feedback();
    check_colleague();
    check_challenges();
    check_stats();
    check_save_v6();

    /* Leave the game in a clean state for the caller. */
    world_reset();
    shift_set_challenge(SHIFT_CH_NONE);
    shift_set_start_night(1);
    shift_set_difficulty(SHIFT_DIFF_NORMAL);
    shift_set_seed(0);
    shift_init();
    CHECK(v23_fail == 0);
    return !v23_fail;
}
