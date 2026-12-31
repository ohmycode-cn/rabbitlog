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
    namespace
    {
        namespace key = rbb::wordstd::k;
        namespace oth = rbb::wordstd::o;

        /**
         * @brief Delegated parameter list shared by text format style helpers.
         *
         * @details Keeps the common formatting inputs in one place so breaking
         * changes to the parameter layout do not require updating every style
         * implementation. Large data is not copied: string fields are
         * non-owning views and the token map is held by reference. Only small
         * view, reference, and scalar values are copied.
         */
        struct FormatTextFields
        {
            stv next_line;
            stv space_01;
            stv space_04;
            const smp &token_map;
            stv message;
            stv level;
            i32 line;
            stv file;
            stv time;
        };

        /**
         * @brief Binds the fields shared by the text format styles.
         *
         * @param params Format parameters to read.
         *
         * @return Structure holding token constants and parameter fields.
         *
         * @details References string data and params.token without copying
         * the underlying buffers, so both style helpers avoid repeating the
         * same setup.
         */
        auto makeFormatTextFields(const FormatParams &params) -> FormatTextFields
        {
            return FormatTextFields{
                .next_line = oth::NEXT_LINE,
                .space_01 = oth::SPACE_01,
                .space_04 = oth::SPACE_04,
                .token_map = params.token,
                .message = params.message,
                .level = params.level,
                .line = params.line,
                .file = params.file,
                .time = params.time,
            };
        }
    } // namespace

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
        auto fields{makeFormatTextFields(params)};

        std::stringstream buf;
        buf
            // [time]+space 1
            << fields.token_map.at(str{key::LEFT_SQUARE_BRACKET})
            << fields.time
            << fields.token_map.at(str{key::RIGHT_SQUARE_BRACKET})
            << fields.space_01
            // level+space 1
            << fields.level
            << fields.space_01
            // message+space 1
            << fields.message
            << fields.space_01
            // file:line\n
            << fields.file
            << fields.token_map.at(str{key::COLON})
            << fields.line
            << fields.next_line;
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
        auto fields{makeFormatTextFields(params)};

        std::stringstream buf;
        buf
            // [time]+space 1
            << fields.token_map.at(str{key::LEFT_SQUARE_BRACKET})
            << fields.time
            << fields.token_map.at(str{key::RIGHT_SQUARE_BRACKET})
            << fields.space_01
            // file:line\n
            << fields.file
            << fields.token_map.at(str{key::COLON})
            << fields.line
            << fields.next_line
            // space 4 + |\n
            // space 4 + +--:
            << fields.space_04
            << "|"
            << fields.next_line
            << fields.space_04
            << "+--"
            // (level):+space 1
            << fields.token_map.at(str{key::LEFT_PARENTHESIS})
            << fields.level
            << fields.token_map.at(str{key::RIGHT_PARENTHESIS})
            << fields.token_map.at(str{key::COLON})
            << fields.space_01
            // message
            << fields.message
            << fields.next_line;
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
