<!-- SPDX-License-Identifier: MIT -->
<!-- Copyright (c) 2026 The RadioFoundry Authors -->
<!-- Copyright (c) 2026 ChrisVDev -->

# ChrisVDev's Custom

[Español](README.md) · **English** · [Original RadioFoundry README](README.upstream.md)

This repository is a personal fork of [RadioFoundry](https://radiofoundry.org/). Its main purpose is to build
custom firmware for [my radio](docs/spec/hardware-dm32.md) and add, change, or fix features and settings based on my experience and
preferences. **This is not an official RadioFoundry release.**

I plan to integrate updates from the original project occasionally. When I consider a change mature, I intend to
propose it to RadioFoundry; its maintainers will decide whether to accept it.

## Scope and status

For now, I own only that radio. This fork's automated images are built for that model, and my radio
tests are limited to it. If I acquire another radio supported by RadioFoundry, I will consider adding it to the builds
and tests. You can also build this code for other supported boards at your own risk: I have not validated these
changes on them.

This version includes an adjusted fixed FM squelch scale for that radio and an **experimental** adaptive squelch,
which is off by default. Levels run from 0 to 9; 0 holds squelch open, 1 is the most sensitive, and higher numbers
are less sensitive. Fixed and adaptive squelch have separate levels because their sensitivities do not match. Adaptive squelch may
open on noise, miss weak signals, or fail to close. The fixed and adaptive settings have worked well in the owner's
tests on one radio. Preserving the adaptive reference after transmission has passed host tests but **has not yet
been tested on the radio**.

To try it, turn on **Settings > Talk & listen > Adaptive squelch**. The status bar shows **SA** when the adaptive
mode controls reception and there is room. You can assign keys to toggle it and to relearn the noise. The
[FM guide](docs/user/08-fm.md#experimental-adaptive-squelch) explains its limits, use of the fixed level while
learning, and diagnostics.

After upgrading from an earlier version of this fork, review and reassign the adaptive squelch keys. Their IDs changed
to match RadioFoundry and cannot be migrated automatically without ambiguity.

## Download and install

1. Open this fork's [pre-releases](https://github.com/chrisvdev/RadioFoundry/releases) and choose the newest one.
   Each release includes the firmware `.bin`, a `.json` manifest, `SHA256SUMS`, and `THIRD_PARTY_NOTICES.tar.gz`.
2. Download all four files to one directory and run `sha256sum --check SHA256SUMS`. Do not install the image if any
   check fails.
3. In the [RadioFoundry web installer](https://radiofoundry.org/flash/index.html), select **Use my own firmware
   build** and choose the downloaded `.bin`. Without that option, the installer offers official releases, not this fork.
4. Follow the installer and save a backup before continuing. See [Installing](docs/user/02-installing.md) and the
   [radio reference](docs/user/23-radios.md) for the cable, steps, and alternatives.

**The published BIN does not include the AMBE codec.** Depending on the installation route, the installer can keep
the existing codec or recover it from a backup or supported stock file you provide. Factory update mode can erase it:
follow the installer and have a backup or supported stock file available. Without the codec, DMR voice is unavailable.
Do not share the codec or stock firmware files in this repository. The web installer's factory update steps for this
model have not yet been tested on a radio.

## Build and contribute

The [build guide](docs/dev/building.md) explains the tools and options. The radio's board ID is in its
[hardware reference](docs/spec/hardware-dm32.md); the project
builds an image without the codec and can also build one with it if the owner provides a supported stock file
locally. Do not publish the image with the codec.

To propose changes upstream, start a clean branch from `upstream/main` and review the diff before opening a PR.
This fork keeps its customization separate; its experimental changes are not proposals accepted by RadioFoundry.

Before each push to the custom branch, update [CUSTOM_RELEASE_NOTES.md](CUSTOM_RELEASE_NOTES.md) with a reviewed
English summary of that push and its test status. The release workflow refuses to publish if the notes are empty,
unchanged, or cannot be verified against the previous branch tip. A rerun of the same push uses the same notes.

## Credits and license

Based on RadioFoundry, mostly MIT licensed; see the [original README](README.upstream.md#clean-room-and-licensing)
for the licensed exceptions. [LICENSE](LICENSE), [AUTHORS](AUTHORS), [CONTRIBUTORS](CONTRIBUTORS), and
third-party notices are retained. Each release includes the notices applicable to the image. The CVD logo is derived
from the [ChrisVDev favicon](https://chrisvdev.com/favicon.png), supplied by its owner under the MIT license. See
[FORKING.md](FORKING.md) when redistributing the code or firmware.
