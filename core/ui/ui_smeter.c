// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
#include "ui_smeter.h"

#if CONFIG_SMETER_ADJUST
int8_t ui_smeter_offset(uint32_t hz, int8_t vhf, int8_t uhf)
{
	if (hz >= 30000000u && hz < 300000000u)
		return vhf;
	if (hz >= 300000000u && hz < 3000000000u)
		return uhf;
	return 0;
}

ui_smeter_value_t ui_smeter_step(ui_smeter_filter_t *f, int16_t dbm, uint32_t hz, uint32_t identity,
				int8_t offset, bool smooth, uint32_t now)
{
	ui_smeter_value_t out = { 0, false };
	if (dbm == 0) {
		f->valid = false;
		return out;
	}
	int32_t target = ((int32_t)dbm + offset) * 256;
	if (!f->valid || f->freq_hz != hz || f->identity != identity || !smooth || target >= f->level_q8) {
		f->level_q8 = target;
		f->time_ms = now;
	} else {
		uint32_t elapsed = now - f->time_ms;
		if (elapsed >= 5000u) {
			f->level_q8 = target;
			f->time_ms = now;
		} else {
			while (elapsed >= 50u) {
				int32_t difference = f->level_q8 - target;
				int32_t drop = difference / 11;
				f->level_q8 -= drop > 0 ? drop : difference;
				f->time_ms += 50u;
				elapsed -= 50u;
			}
		}
	}
	f->valid = true;
	f->freq_hz = hz;
	f->identity = identity;
	out.dbm = f->level_q8 >= 0 ? (f->level_q8 + 128) / 256 : -((-f->level_q8 + 128) / 256);
	out.valid = true;
	return out;
}
#endif
