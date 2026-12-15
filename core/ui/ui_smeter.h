// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
#ifndef UI_SMETER_H
#define UI_SMETER_H

#include <stdbool.h>
#include <stdint.h>
#include "config.h"

enum {
	UI_SMETER_TEXT_S, UI_SMETER_TEXT_DBM, UI_SMETER_TEXT_BOTH, UI_SMETER_TEXT_NONE, UI_SMETER_TEXT_COUNT
};

typedef struct {
	int32_t dbm;
	bool valid;
} ui_smeter_value_t;

#if CONFIG_SMETER_ADJUST
typedef struct {
	int32_t level_q8;
	uint32_t time_ms;
	uint32_t freq_hz;
	uint32_t identity;
	bool valid;
} ui_smeter_filter_t;

int8_t ui_smeter_offset(uint32_t hz, int8_t vhf, int8_t uhf);
ui_smeter_value_t ui_smeter_step(ui_smeter_filter_t *f, int16_t dbm, uint32_t hz, uint32_t identity,
				int8_t offset, bool smooth, uint32_t now);
#endif

#endif
