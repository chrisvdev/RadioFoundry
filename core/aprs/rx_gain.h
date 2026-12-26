// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The RadioFoundry Authors
// Experimental overload protection, independent of the demodulator and the hardware gain law.
#ifndef APRS_RX_GAIN_H
#define APRS_RX_GAIN_H

#include <stdint.h>
#include <stddef.h>
#include "config.h"

#if CONFIG_APRS_RX_AGC
typedef struct {
	uint32_t samples, quiet;
	uint16_t peak;
	uint8_t step;
} aprs_rx_gain_t;

static inline void aprs_rx_gain_feed(aprs_rx_gain_t *g, const int16_t *pcm, size_t n, uint32_t rate)
{
	for (size_t i = 0; i < n; i++) {
		uint16_t peak = (uint16_t)(pcm[i] < 0 ? -(int32_t)pcm[i] : pcm[i]);
		if (peak > g->peak) {
			g->peak = peak;
		}
		if (++g->samples < rate / 10u) {
			continue;
		}
		// A 100 ms envelope spans many AFSK symbols; never follow the individual mark and space tones.
		if (g->peak >= 30000u) {
			g->step = 2;
			g->quiet = 0;
		} else if (g->peak >= 28000u) {
			if (g->step < 2) {
				g->step++;
			}
			g->quiet = 0;
		} else if (g->peak <= 20000u) {
			if (++g->quiet >= 50u) {
				if (g->step != 0) {
					g->step--;
				}
				g->quiet = 0;
			}
		} else {
			g->quiet = 0;
		}
		g->samples = 0;
		g->peak = 0;
	}
}
#endif
#endif
