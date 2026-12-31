/**
 * Date   : 2026 - 12 - 27
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#include <sstream>
#include "rbb_format.hpp"
#include "rbb_logtype.hpp"
#include "rbb_format_text.hpp"
#include "rbb_wordstd.hpp"

namespace rbb::format
{
    /**
     * @brief Formats a log entry in single-line style.
     *
     * @param params Format parameters containing time, level, message, file,
     * line, and token map.
     *
     * @return Stream containing "[time] level message file:line\n".
     *
     * @details Uses the token map for brackets and the colon, and fixed
     * spacing and newline constants, to write the fields in single-line order.
     */
    auto FormatText::single_line_style(const FormatParams &params) -> std::stringstream
    {
        namespace oth = rbb::wordstd::o;
        namespace key = rbb::wordstd::k;
        auto nxt{oth::NEXT_LINE};
        auto sp1{oth::SPACE_01};
        auto map{&params.token};
        auto msg{params.message};
        auto lvl{params.level};
        auto lne{params.line};
        auto fle{params.file};
        auto tme{params.time};

        std::stringstream buf;
        buf
            // [time]+space 1
            << map->at(str{key::LEFT_SQUARE_BRACKET})
            << tme
            << map->at(str{key::RIGHT_SQUARE_BRACKET})
            << sp1
            // level+space 1
            << lvl
            << sp1
            // message+space 1
            << msg
            << sp1
            // file:line\n
            << fle
            << map->at(str{key::COLON})
            << lne
            << nxt;
        return buf;
    }

    /**
     * @brief Formats a log entry in multi-line default style.
     *
     * @param params Format parameters containing time, level, message, file,
     * line, and token map.
     *
     * @return Stream containing "[time] file:line\n    |\n    +--(level): message\n".
     *
     * @details Uses the token map for brackets, parentheses, and the colon,
     * then appends the message with fixed indentation and separators.
     */
    auto FormatText::default_style(const FormatParams &params) -> std::stringstream
    {
        namespace oth = rbb::wordstd::o;
        namespace key = rbb::wordstd::k;
        auto nxt{oth::NEXT_LINE};
        auto sp1{oth::SPACE_01};
        auto sp4{oth::SPACE_04};
        auto map{&params.token};
        auto msg{params.message};
        auto lvl{params.level};
        auto lne{params.line};
        auto fle{params.file};
        auto tme{params.time};

        std::stringstream buf;
        buf
            // [time]+space 1
            << map->at(str{key::LEFT_SQUARE_BRACKET})
            << tme
            << map->at(str{key::RIGHT_SQUARE_BRACKET})
            << sp1
            // file:line\n
            << fle
            << map->at(str{key::COLON})
            << lne
            << nxt
            // space 4 + |\n
            // space 4 + +--:
            << sp4
            << "|"
            << nxt
            << sp4
            << "+--"
            // (level):+space 1
            << map->at(str{key::LEFT_PARENTHESIS})
            << lvl
            << map->at(str{key::RIGHT_PARENTHESIS})
            << map->at(str{key::COLON})
            << sp1
            // message
            << msg
            << nxt;
        return buf;
    }

    /**
     * @brief Dispatches formatting to the style selected in params.
     *
     * @param params Format parameters including the desired style.
     *
     * @return Formatted log entry string.
     *
     * @details Calls single_line_style() for SINGLE_LINE_STYLE and
     * default_style() for all other styles, then returns the stream contents.
     */
    auto FormatText::format(const FormatParams &params) -> str
    {
        std::stringstream buf;
        switch (params.style)
        {
        case FormatStyles::SINGLE_LINE_STYLE:
            buf = single_line_style(params);
            break;
        default:
            buf = default_style(params);
            break;
        }
        return buf.str();
    }
} // namespace rbb::format
