#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 The RadioFoundry Authors
# Copyright (c) 2026 ChrisVDev

"""Validate and print the reviewed notes for a custom-branch push."""

import argparse
import subprocess
import sys

NOTES = "CUSTOM_RELEASE_NOTES.md"


def git(*args):
    return subprocess.run(["git", *args], stdout=subprocess.PIPE, stderr=subprocess.PIPE, check=True).stdout


def notes_for_push(before, commit):
    if not before or set(before) == {"0"}:
        raise ValueError("The previous branch tip is unavailable")
    if git("rev-parse", "HEAD").decode().strip() != commit:
        raise ValueError("The checkout does not match the push commit")
    git("cat-file", "-e", f"{before}^{{commit}}")
    git("merge-base", "--is-ancestor", before, commit)
    diff = subprocess.run(["git", "diff", "--quiet", before, commit, "--", NOTES], check=False)
    if diff.returncode == 0:
        raise ValueError("Release notes did not change in this push")
    if diff.returncode != 1:
        raise ValueError("Could not compare release notes")
    text = git("show", f"{commit}:{NOTES}").decode("utf-8")
    content = "\n".join(line for line in text.splitlines() if not line.strip().startswith("<!--")).strip()
    if not content:
        raise ValueError("Release notes are empty")
    return content


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("before")
    parser.add_argument("commit")
    args = parser.parse_args()
    try:
        print(notes_for_push(args.before, args.commit))
    except (ValueError, UnicodeError, subprocess.CalledProcessError) as exc:
        print(f"Release notes validation failed: {exc}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
