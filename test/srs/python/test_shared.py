#!/usr/bin/env python3
"""
 * Date   : 2026 - 12 - 29
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 * File Introduction:
 * - Unit tests for srs/shared.py, covering Color color codes, string
 *   wrappers, and Outstd formatted output.
"""

import contextlib
import io
import os
import re
import sys
import unittest
from typing import Callable

__ANSI_RE__: re.Pattern[str] = re.compile(r"\x1b\[[0-9;]*m")

REPO_ROOT: str = os.path.abspath(
    os.path.join(os.path.dirname(__file__), "..", "..", "..")
)
if REPO_ROOT not in sys.path:
    sys.path.insert(0, REPO_ROOT)

from srs.shared import Color, Outstd


class TestColor(unittest.TestCase):
    """Tests for the Color class."""

    def test_01_highlight_normal_font_ansi(self) -> None:
        """Verify all color codes with highlight on and normal font."""
        c = Color(highlight=True, compatible=False, bold_font=False)
        self.assertEqual(c.reset, "\x1b[1;0m")
        self.assertEqual(c.dark, "\x1b[1;30m")
        self.assertEqual(c.red, "\x1b[1;31m")
        self.assertEqual(c.green, "\x1b[1;32m")
        self.assertEqual(c.yellow, "\x1b[1;33m")
        self.assertEqual(c.blue, "\x1b[1;34m")
        self.assertEqual(c.purple, "\x1b[1;35m")
        self.assertEqual(c.cyan, "\x1b[1;36m")
        self.assertEqual(c.white, "\x1b[1;37m")

    def test_02_highlight_bold_font(self) -> None:
        """Verify the bold font SGR parameter selection."""
        c = Color(highlight=True, compatible=False, bold_font=True)
        self.assertEqual(c.reset, "\x1b[0;0m")
        self.assertEqual(c.red, "\x1b[0;31m")
        self.assertEqual(c.white, "\x1b[0;37m")

    def test_03_compatible_uses_same_escape_byte(self) -> None:
        """Verify compatible mode still emits the ESC byte."""
        c = Color(highlight=True, compatible=True, bold_font=False)
        self.assertEqual(c.red, "\x1b[1;31m")
        self.assertEqual(ord(c.red[0]), 0x1B)

    def test_04_color_string_methods(self) -> None:
        """Verify each string wrapper adds its color code and reset."""
        c = Color(highlight=True, compatible=False, bold_font=False)
        expected = {
            "d_string": "\x1b[1;30m",
            "r_string": "\x1b[1;31m",
            "g_string": "\x1b[1;32m",
            "y_string": "\x1b[1;33m",
            "b_string": "\x1b[1;34m",
            "p_string": "\x1b[1;35m",
            "c_string": "\x1b[1;36m",
            "w_string": "\x1b[1;37m",
        }
        for method, prefix in expected.items():
            with self.subTest(method=method):
                result = getattr(c, method)("hello")
                self.assertEqual(result, prefix + "hello" + c.reset)

    def test_05_disabled_highlight_emits_plain_text(self) -> None:
        """Verify disabled highlight produces empty codes and plain text."""
        c = Color(highlight=False, compatible=False, bold_font=False)
        self.assertEqual(c.reset, "")
        self.assertEqual(c.dark, "")
        self.assertEqual(c.red, "")
        self.assertEqual(c.green, "")
        self.assertEqual(c.yellow, "")
        self.assertEqual(c.blue, "")
        self.assertEqual(c.purple, "")
        self.assertEqual(c.cyan, "")
        self.assertEqual(c.white, "")
        self.assertEqual(c.d_string("hello"), "hello")
        self.assertEqual(c.r_string("hello"), "hello")
        self.assertEqual(c.g_string("hello"), "hello")
        self.assertEqual(c.y_string("hello"), "hello")
        self.assertEqual(c.b_string("hello"), "hello")
        self.assertEqual(c.p_string("hello"), "hello")
        self.assertEqual(c.c_string("hello"), "hello")
        self.assertEqual(c.w_string("hello"), "hello")


class TestOutstd(unittest.TestCase):
    """Tests for the Outstd formatted output methods."""

    @staticmethod
    def _capture(func: Callable[[str], None], arg: str) -> str:
        """Run a print-based helper and return the captured stdout."""
        buffer = io.StringIO()
        with contextlib.redirect_stdout(buffer):
            func(arg)
        return buffer.getvalue()

    @staticmethod
    def _plain(text: str) -> str:
        """Remove ANSI SGR sequences from text."""
        return __ANSI_RE__.sub("", text)

    def test_warning(self) -> None:
        """Verify warning output contains the prefix and message."""
        out = self._plain(self._capture(Outstd.warning, "msg"))
        self.assertEqual(out, "WARNING: msg\n")

    def test_fatal(self) -> None:
        """Verify fatal output contains the bracketed prefix and message."""
        out = self._plain(self._capture(Outstd.fatal, "msg"))
        self.assertEqual(out, "[FATAL]: msg\n")

    def test_error(self) -> None:
        """Verify error output contains the bracketed prefix and message."""
        out = self._plain(self._capture(Outstd.error, "msg"))
        self.assertEqual(out, "[ERROR]: msg\n")

    def test_info(self) -> None:
        """Verify info output contains the bracketed prefix and message."""
        out = self._plain(self._capture(Outstd.info, "msg"))
        self.assertEqual(out, "[INFO ]: msg\n")

    def test_done(self) -> None:
        """Verify done output contains the bracketed prefix and message."""
        out = self._plain(self._capture(Outstd.done, "msg"))
        self.assertEqual(out, "[DONE ]: msg\n")


if __name__ == "__main__":
    unittest.main()
