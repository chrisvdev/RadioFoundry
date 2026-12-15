#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# Copyright (c) 2026 The RadioFoundry Authors
# Copyright (c) 2026 ChrisVDev

import importlib.util
import pathlib
import subprocess
import sys
import tempfile
import unittest

SCRIPT = pathlib.Path(__file__).resolve().parents[2] / "tools/custom_release_notes.py"
BOARD_SCRIPT = SCRIPT.with_name("custom_release_board.py")
spec = importlib.util.spec_from_file_location("custom_release_board", BOARD_SCRIPT)
board_module = importlib.util.module_from_spec(spec)
spec.loader.exec_module(board_module)


class ReleaseBoardTest(unittest.TestCase):
    def test_exactly_one_valid_board(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = pathlib.Path(tmp)
            with self.assertRaisesRegex(ValueError, "found 0"):
                board_module.release_board(root)
            board = root / "boards" / "example"
            board.mkdir(parents=True)
            (board / "custom-release").touch()
            with self.assertRaisesRegex(ValueError, "Invalid"):
                board_module.release_board(root)
            (board / "board.mk").touch()
            self.assertEqual(board_module.release_board(root), "example")
            other = root / "boards" / "other"
            other.mkdir()
            (other / "custom-release").touch()
            (other / "board.mk").touch()
            with self.assertRaisesRegex(ValueError, "found 2"):
                board_module.release_board(root)


class ReleaseNotesTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = pathlib.Path(self.tmp.name)
        self.git("init", "-q")
        self.git("config", "user.email", "test@example.invalid")
        self.git("config", "user.name", "Test")
        (self.root / "other").write_text("initial\n")
        self.git("add", "other")
        self.git("commit", "-qm", "initial")
        self.before = self.git("rev-parse", "HEAD").strip()

    def tearDown(self):
        self.tmp.cleanup()

    def git(self, *args):
        return subprocess.check_output(["git", *args], cwd=self.root, text=True)

    def commit_notes(self, text):
        (self.root / "CUSTOM_RELEASE_NOTES.md").write_text(text)
        self.git("add", "CUSTOM_RELEASE_NOTES.md")
        self.git("commit", "-qm", "notes")
        return self.git("rev-parse", "HEAD").strip()

    def validate(self, before, commit):
        return subprocess.run([sys.executable, str(SCRIPT), before, commit], cwd=self.root,
                              text=True, capture_output=True)

    def test_new_notes_and_multiple_commits_and_rerun(self):
        self.commit_notes("<!-- SPDX-License-" "Identifier: MIT -->\n\n## Changes\n\n- Fix reception.\n")
        (self.root / "other").write_text("changed\n")
        self.git("add", "other")
        self.git("commit", "-qm", "another change")
        head = self.git("rev-parse", "HEAD").strip()
        for _ in range(2):
            result = self.validate(self.before, head)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertEqual(result.stdout, "## Changes\n\n- Fix reception.\n")

    def test_unchanged_and_empty_notes_fail(self):
        head = self.commit_notes("<!-- SPDX-License-" "Identifier: MIT -->\n\n")
        self.assertNotEqual(self.validate(self.before, head).returncode, 0)
        (self.root / "other").write_text("changed\n")
        self.git("add", "other")
        self.git("commit", "-qm", "no notes")
        self.assertNotEqual(self.validate(head, self.git("rev-parse", "HEAD").strip()).returncode, 0)

    def test_missing_before_and_wrong_checkout_fail(self):
        head = self.commit_notes("## Changes\n\n- Fix reception.\n")
        for before in ("0" * 40, "f" * 40):
            self.assertNotEqual(self.validate(before, head).returncode, 0)
        self.assertNotEqual(self.validate(self.before, self.before).returncode, 0)

    def test_removed_notes_fail(self):
        head = self.commit_notes("## Changes\n\n- Fix reception.\n")
        self.git("rm", "-q", "CUSTOM_RELEASE_NOTES.md")
        self.git("commit", "-qm", "remove notes")
        self.assertNotEqual(self.validate(head, self.git("rev-parse", "HEAD").strip()).returncode, 0)


if __name__ == "__main__":
    unittest.main()
