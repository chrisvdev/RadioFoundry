#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 The RadioFoundry Authors

"""Find the single board selected for this fork's custom firmware release."""

import pathlib
import sys


def release_board(root):
    markers = sorted((root / "boards").glob("*/custom-release"))
    if len(markers) != 1:
        raise ValueError(f"Expected exactly one custom-release board marker, found {len(markers)}")
    board = markers[0].parent
    if not markers[0].is_file() or not (board / "board.mk").is_file():
        raise ValueError(f"Invalid custom-release board: {board.name}")
    return board.name


if __name__ == "__main__":
    try:
        print(release_board(pathlib.Path(__file__).resolve().parents[1]))
    except ValueError as exc:
        print(f"custom release: {exc}", file=sys.stderr)
        sys.exit(1)
