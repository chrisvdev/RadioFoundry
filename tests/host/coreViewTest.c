// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Copyright (c) 2026 ChrisVDev
#include <stdio.h>
#include <string.h>
#include "debuglink/dl_frame.h"
#include "../../core/debuglink/debuglink_view.c"

static const board_squelch_t profile = { .noise_open_l1 = 84, .noise_step = 3 };
static const band_t bands[] = {
	{ .lo_hz = 100000000, .hi_hz = 199999999 },
	{ .lo_hz = 200000000, .hi_hz = 299999999 },
	{ .lo_hz = 400000000, .hi_hz = 499999999 },
};
static const char *const names[] = { "Low", "Medium", "High", "Turbo" };
static void rx2_status(rx2_status_t *s)
{
	*s = (rx2_status_t){ .up = true, .tuned = true, .active = true, .heard = true, .dmr = true,
			     .sense = true, .rssi_dbm = -127, .src = UINT32_MAX };
}
static const hal_rx2_t rx2 = { .status = rx2_status };
const board_t board = { .squelch = &profile, .bands = bands, .band_count = 3,
	.power_names = names, .power_count = 4, .rx2 = &rx2 };

void tx_limit_get(tx_limit_info_t *info, uint32_t *hz, uint8_t cap)
{
	(void)hz; (void)cap;
	*info = (tx_limit_info_t){ 0 };
}
uint16_t codeplug_zone_count(void) { return 255; }
uint32_t codeplug_channel_errors(void) { return UINT32_MAX; }
void radio_req_stats(uint32_t *handled, uint32_t *dropped) { *handled = *dropped = UINT32_MAX; }
uint32_t radio_view_serial(void) { return UINT32_MAX; }
bool radio_view_wakes(const radio_view_t *v) { return v->state != RS_IDLE; }
static settings_t settings;
settings_t *settings_begin(void) { return &settings; }
void settings_end(uint32_t now_ms) { (void)now_ms; }
void settings_get_stats(settings_stats_t *s) { memset(s, 0, sizeof *s); }
void storage_get_stats(storage_stats_t *s) { memset(s, 0, sizeof *s); }
codeplug_source_t codeplug_source(void) { return CODEPLUG_OPENFW; }
uint32_t codeplug_serial(void) { return 0; }
void codeplug_evidence(uint16_t *good, uint16_t *bad) { *good = *bad = 0; }
bool codeplug_foreign(void) { return false; }
codeplug_accept_t codeplug_acceptance(void) { return CODEPLUG_ACCEPT_NO; }
void zone_edit_stats(uint32_t *applied, uint8_t *last) { *applied = *last = 0; }
bool storage_job_busy(void) { return false; }
storage_region_t storage_region(void) { return STORAGE_REGION_OURS; }
uint32_t hal_millis(void) { return 0; }
#if CONFIG_REF_TRIM
int16_t radio_ref_trim(void) { return 0; }
#endif
uint8_t lang_find(int32_t value) { (void)value; return 0; }
const char *lang_code(uint8_t i) { (void)i; return "en"; }
#if CONFIG_SATELLITE_TLE
bool radio_get_satellite_view(radio_satellite_view_t *v) { memset(v, 0, sizeof *v); return false; }
#endif

static int failures;
#define CHECK(c) do { if (!(c)) { printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); failures++; } } while (0)

static void check_view(radio_view_t *v, const char *expected)
{
	char text[DL_REPLY_MAX];
	dl_text_t t;
	dl_text_init(&t, text, DL_REPLY_MAX - 6u - 16u);
	dl_text(&t, "section=core\n");
	core_section(v, &t);
	text[t.len] = '\0';
	CHECK(!t.full);
	CHECK(strstr(text, "serial=") != NULL);
	CHECK(strstr(text, "rx2.active=1\n") != NULL);
	dl_text_init(&t, text, DL_REPLY_MAX - 6u - 16u);
	channel_section(v, &t);
	text[t.len] = '\0';
	CHECK(!t.full);
	CHECK(strstr(text, "rx2.sense=1\n") != NULL);
	CHECK(strstr(text, "rx2.rssi_dbm=-127\n") != NULL);
	CHECK(strstr(text, expected) != NULL);
}

int main(void)
{
	radio_view_t v = { 0 };
	v.ch.mode = RADIO_MODE_FM;
	v.ch.rx_hz = v.ch.tx_hz = 499999999;
	memset(v.zone_name, 'Z', sizeof v.zone_name - 1);
	memset(v.ch.name, 'C', sizeof v.ch.name - 1);
	v.zone_index = v.zone_pos = v.zone_size = UINT16_MAX;
	v.channel_number = UINT16_MAX;
	v.rssi_dbm = -127;
	v.noise = v.sql_close = UINT8_MAX;
	v.tx_elapsed_ms = v.last_rx_ms = v.last_tx_ms = UINT32_MAX;
	v.state = RS_IDLE;
	v.sql_diag_valid = true;
	v.squelch = 1;
	v.adaptive_squelch = 4;
	check_view(&v, "sql_open_below=84\n");
	v.adaptive_sql = RADIO_ADAPTIVE_SQL_WAITING;
	check_view(&v, "sql_open_below=84\n");
	check_view(&v, "sql_mode=waiting\n");
	v.adaptive_sql = RADIO_ADAPTIVE_SQL_LEARNING;
	check_view(&v, "sql_mode=learning\n");
	v.adaptive_sql = RADIO_ADAPTIVE_SQL_ACTIVE;
	v.adaptive_rssi_floor = -80;
	v.adaptive_noise_floor = 100;
	v.adaptive_bucket = 10;
	check_view(&v, "sql_open_below=adaptive\n");
	check_view(&v, "sql_mode=adaptive\n");
	char channel[DL_REPLY_MAX];
	dl_text_t t;
	dl_text_init(&t, channel, DL_REPLY_MAX - 6u - 16u);
	channel_section(&v, &t);
	channel[t.len] = '\0';
	CHECK(!t.full);
	CHECK(strstr(channel, "sql_floor_valid=1\nsql_floor_rssi=-80\nsql_floor_noise=100\nsql_bucket=10\n") != NULL);
	CHECK(strstr(channel, "sql_fixed_level=1\nsql_adaptive_level=4\n") != NULL);
	v.adaptive_squelch = 0;
	check_view(&v, "sql_floor_valid=0\n");
	v.adaptive_sql = 0;
	v.squelch = 9;
	check_view(&v, "sql_open_below=60\n");
	v.monitor = true;
	v.tone_ok = false;
	check_view(&v, "sql_open_below=60\n");
	v.squelch = 0;
	check_view(&v, "sql_open_below=always\n");
	v.state = RS_TX;
	check_view(&v, "sql_open_below=unavailable\n");
	v.state = RS_IDLE;
	v.ch.mode = RADIO_MODE_DMR;
	check_view(&v, "sql_open_below=unavailable\n");
	v.ch.mode = RADIO_MODE_FM;
	v.am = true;
	check_view(&v, "sql_open_below=unavailable\n");
	v.am = false;
	v.bcast = true;
	check_view(&v, "sql_open_below=unavailable\n");
	v.bcast = false;
	v.hotspot = true;
	check_view(&v, "sql_open_below=unavailable\n");
	v.hotspot = false;
	v.aprs_tx = true;
	check_view(&v, "sql_open_below=unavailable\n");
	v.aprs_tx = false;
	v.rx_sleeping = true;
	check_view(&v, "sql_open_below=unavailable\n");
	v.rx_sleeping = false;
	v.scan = 1;
	check_view(&v, "sql_open_below=unavailable\n");
	v.scan = 0;
	v.sql_diag_valid = false;
	check_view(&v, "sql_open_below=unavailable\n");
	for (unsigned mode = 0; mode < 4; mode++) {
		char text[DL_REPLY_MAX], expected[32];
		settings.sound_flags = (uint8_t)((mode << SETTINGS_SMETER_TEXT_SHIFT) | 0xf1);
		dl_text_init(&t, text, DL_REPLY_MAX - 6u - 16u);
		storage_section(&t);
		text[t.len] = '\0';
		snprintf(expected, sizeof expected, "settings.smeter_text=%u\n", mode);
		CHECK(!t.full);
		CHECK(strstr(text, expected) != NULL);
		CHECK(strstr(text, "zone.edit_last=") != NULL);
	}
	printf("coreViewTest: %d failures\n", failures);
	return failures != 0;
}
