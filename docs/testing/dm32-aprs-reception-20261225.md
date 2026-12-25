<!-- SPDX-License-Identifier: MIT -->
<!-- Copyright (c) 2026 The RadioFoundry Authors -->

# DM-32UV APRS receive investigation

Two DM-32UV radios running custom firmware `f5bf9178` were compared with a base receiver running Direwolf. The
investigation did not find the cause of the reception difference. The radios and the base receiver used separate
rooftop antennas.

## Setup and correction

- Both radios reported APRS AFSK receive built and enabled, FM at 144.390 MHz, 25 kHz bandwidth, and no receive tone.
- The first radio's stored channel initially reported 144390 Hz instead of 144390000 Hz. Correcting the channel
  frequency started its APRS receive path. The APRS frequency was already 144390000 Hz.
- Both radios had the same firmware version. The first radio decoded the nearby second radio, but did not show a
  remote station during the observed comparisons.
- The first radio's automatic APRS beacons were off. The second radio's automatic beacons were disabled for a separate
  receive comparison and then restored to their original enabled setting.
- The owner reported hearing remote APRS tones clearly on the first radio. Audible clarity does not establish the
  level or quality of the samples delivered to the demodulator.

## Observations

Times are local, UTC-03:00. The raw debug-link counter samples are in
[dm32-aprs-reception-20261225.txt](dm32-aprs-reception-20261225.txt). Direwolf counts came from its connected
application's receive monitor; they exclude the application's outgoing TNC commands.

| Interval | Conditions | First radio | Direwolf |
|---|---|---|---|
| 16:23:29-16:57:54 | Separate antennas | 4 new frames, one retained station | 25 frames, 10 source stations |
| 17:03:09-17:26:19 | Antennas exchanged | 4 new frames, one retained station | 18 frames, 7 source stations |
| 17:47:29-17:57:22 | Fixed squelch held open at 0 | 1 new frame, one retained station | 3 frames, 3 source stations |

The four frame-counter increases in each of the first two intervals and the one in the squelch-open interval
coincided approximately with packets from the nearby second radio. The debug-link samples contain counters, not frame
contents, so they cannot prove those packets were identical.

The two antennas and receivers have different characteristics, and the intervals saw different traffic. These counts
are not a packet loss measurement. The samples showed the receive path active throughout, no receive source blocks
lost, and no start failures where reported. FCS errors rose during each interval, but the demodulator sums errors from
two paths and noise can produce false candidates. An error count is not a count of lost packets.

With the second radio connected and its automatic beacons disabled, a four-minute comparison recorded zero frames on
that radio and one remote frame in Direwolf. This short interval is not enough to measure its receive performance.
Opening the first radio's squelch did not produce an evident improvement in the ten-minute sample. The squelch was
restored to level 1 afterward.

## Next steps

- Compare per-path demodulator counters and audio level or saturation statistics without saving audio, if a
  diagnostic build is available. Obtain the owner's approval before flashing or changing a radio.
- Exercise the host demodulator with synthetic variation in level, noise, tone balance, preamble, and timing. The
  existing synthetic tests do not establish which impairment is present on these radios.
- Compare additional simultaneous remote packets against an independent receiver. Keep the antenna and receiver
  differences in mind.

No firmware changes were made during this investigation. No audio or packet contents were recorded in these samples.
