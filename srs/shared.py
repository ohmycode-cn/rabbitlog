#!/usr/bin/env python3
"""
 * Date   : 2026 - 12 - 29
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 * File Introduction:
 * - Shared ANSI color helpers and console output formatters for the Python
 *   layer, mirroring the behavior of srs/shared.sh.
"""

__LIST__: list[str] = ["0", "30", "31", "32", "33", "34", "35", "36", "37"]


class Color:
    """Build and apply ANSI SGR color sequences for console output."""

    __ansi__: str
    __font__: str
    __char__: str
    __list__: list[str] = list(__LIST__)

    reset: str
    dark: str
    red: str
    green: str
    yellow: str
    blue: str
    purple: str
    cyan: str
    white: str

    def __init__(
        self, highlight: bool = False, compatible: bool = False, bold_font: bool = False
    ) -> None:
        """Initialize the color codes according to the requested style.

        Args:
            highlight: Emit ANSI escape codes when True, plain text otherwise.
            compatible: Use the octal ESC escape when True.
            bold_font: Select the bold font SGR parameter when True.
        """
        if not highlight:
            self.__ansi__ = ""
            self.__font__ = ""
            self.__char__ = ""
            for i in range(len(self.__list__)):
                self.__list__[i] = ""
        else:
            if compatible:
                self.__ansi__ = "\033"
            else:
                self.__ansi__ = "\x1b"
            if bold_font:
                self.__font__ = "[0;"
            else:
                self.__font__ = "[1;"
            self.__char__ = "m"

        self.reset = self.__ansi__ + self.__font__ + self.__list__[0] + self.__char__
        self.dark = self.__ansi__ + self.__font__ + self.__list__[1] + self.__char__
        self.red = self.__ansi__ + self.__font__ + self.__list__[2] + self.__char__
        self.green = self.__ansi__ + self.__font__ + self.__list__[3] + self.__char__
        self.yellow = self.__ansi__ + self.__font__ + self.__list__[4] + self.__char__
        self.blue = self.__ansi__ + self.__font__ + self.__list__[5] + self.__char__
        self.purple = self.__ansi__ + self.__font__ + self.__list__[6] + self.__char__
        self.cyan = self.__ansi__ + self.__font__ + self.__list__[7] + self.__char__
        self.white = self.__ansi__ + self.__font__ + self.__list__[8] + self.__char__

    def d_string(self, s: str) -> str:
        """Wrap ``s`` with the dark color code and reset sequence."""
        return self.dark + s + self.reset

    def r_string(self, s: str) -> str:
        """Wrap ``s`` with the red color code and reset sequence."""
        return self.red + s + self.reset

    def g_string(self, s: str) -> str:
        """Wrap ``s`` with the green color code and reset sequence."""
        return self.green + s + self.reset

    def y_string(self, s: str) -> str:
        """Wrap ``s`` with the yellow color code and reset sequence."""
        return self.yellow + s + self.reset

    def b_string(self, s: str) -> str:
        """Wrap ``s`` with the blue color code and reset sequence."""
        return self.blue + s + self.reset

    def p_string(self, s: str) -> str:
        """Wrap ``s`` with the purple color code and reset sequence."""
        return self.purple + s + self.reset

    def c_string(self, s: str) -> str:
        """Wrap ``s`` with the cyan color code and reset sequence."""
        return self.cyan + s + self.reset

    def w_string(self, s: str) -> str:
        """Wrap ``s`` with the white color code and reset sequence."""
        return self.white + s + self.reset


class Outstd:
    """Standard console output helpers with colored level prefixes."""

    COLOR: Color = Color(True, False, True)

    @staticmethod
    def __fmt__(pl_char: str, pb_char: str, pr_char: str, bm_chars: str) -> str:
        """Assemble prefix, separator, and body into one output line."""
        return pl_char + pb_char + pr_char + ": " + bm_chars

    @staticmethod
    def warning(s: str) -> None:
        """Emit a warning line."""
        print(
            Outstd.__fmt__(
                "",
                Outstd.COLOR.y_string("WARNING"),
                "",
                Outstd.COLOR.y_string(s),
            )
        )

    @staticmethod
    def fatal(s: str) -> None:
        """Emit a fatal line with a bracketed red prefix."""
        print(
            Outstd.__fmt__(
                Outstd.COLOR.r_string("["),
                Outstd.COLOR.p_string("FATAL"),
                Outstd.COLOR.r_string("]"),
                Outstd.COLOR.p_string(s),
            )
        )

    @staticmethod
    def error(s: str) -> None:
        """Emit an error line with a bracketed red prefix."""
        print(
            Outstd.__fmt__(
                Outstd.COLOR.r_string("["),
                Outstd.COLOR.r_string("ERROR"),
                Outstd.COLOR.r_string("]"),
                Outstd.COLOR.p_string(s),
            )
        )

    @staticmethod
    def info(s: str) -> None:
        """Emit an info line with a bracketed cyan prefix."""
        print(
            Outstd.__fmt__(
                Outstd.COLOR.p_string("["),
                Outstd.COLOR.c_string("INFO "),
                Outstd.COLOR.p_string("]"),
                Outstd.COLOR.c_string(s),
            )
        )

    @staticmethod
    def done(s: str) -> None:
        """Emit a done line with a bracketed green prefix."""
        print(
            Outstd.__fmt__(
                Outstd.COLOR.g_string("["),
                Outstd.COLOR.g_string("DONE "),
                Outstd.COLOR.g_string("]"),
                Outstd.COLOR.g_string(s),
            )
        )


if __name__ == "__main__":
    pass
