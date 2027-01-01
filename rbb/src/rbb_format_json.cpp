/**
 * Date   : 2026 - 12 - 27
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#include "rbb_format.hpp"
#include "rbb_format_json.hpp"
#include "rbb_logtype.hpp"
#include "rbb_wordstd.hpp"
#include <sstream>

namespace rbb::format
{
    namespace
    {
        namespace key = rbb::wordstd::k;
        namespace oth = rbb::wordstd::o;

        /**
         * @brief Delegated parameter list shared by JSON format style helpers.
         *
         * @details Keeps the common formatting inputs in one place so breaking
         * changes to the parameter layout do not require updating every style
         * implementation. Large data is not copied: string fields are
         * non-owning views and the token map is held by reference. Only small
         * view, reference, and scalar values are copied.
         */
        struct FormatJsonFields
        {
            stv next_line;
            stv space_01;
            stv space_04;
            const smp &token_map;
            stv time;
            stv level;
            stv message;
            stv file;
            i32 line;
        };

        /**
         * @brief Binds the fields shared by the JSON format styles.
         *
         * @param params Format parameters to read.
         *
         * @return Structure holding token constants and parameter fields.
         *
         * @details References string data and params.token without copying
         * the underlying buffers, so both style helpers avoid repeating the
         * same setup.
         */
        auto makeFormatJsonFields(const FormatParams &params) -> FormatJsonFields
        {
            return FormatJsonFields{
                .next_line = oth::NEXT_LINE,
                .space_01 = oth::SPACE_01,
                .space_04 = oth::SPACE_04,
                .token_map = params.token,
                .time = params.time,
                .level = params.level,
                .message = params.message,
                .file = params.file,
                .line = params.line,
            };
        }

        /**
         * @brief Appends one quoted JSON member to the output stream.
         *
         * @param buf Output stream receiving the member.
         * @param fields Shared JSON token and parameter fields.
         * @param name Member name to quote.
         * @param value Member string value to quote.
         *
         * @return None.
         *
         * @details Writes "name": "value" using the quote, colon, and
         * spacing tokens from the shared fields without adding separators.
         */
        auto appendQuotedMember(std::stringstream &buf, const FormatJsonFields &fields, stv name, stv value) -> void
        {
            const str &quote{fields.token_map.at(str{key::QUOTE})};
            const str &colon{fields.token_map.at(str{key::COLON})};

            buf << quote << name << quote << colon << fields.space_01 << quote << value << quote;
        }

        /**
         * @brief Appends one numeric JSON member to the output stream.
         *
         * @param buf Output stream receiving the member.
         * @param fields Shared JSON token and parameter fields.
         *
         * @return None.
         *
         * @details Writes "line": <number> using the quote, colon, and
         * spacing tokens from the shared fields without adding separators.
         */
        auto appendLineMember(std::stringstream &buf, const FormatJsonFields &fields) -> void
        {
            const str &quote{fields.token_map.at(str{key::QUOTE})};
            const str &colon{fields.token_map.at(str{key::COLON})};

            buf << quote << key::LINE << quote << colon << fields.space_01 << fields.line;
        }
    } // namespace

    /**
     * @brief Formats a log entry as single-line JSON.
     *
     * @param params Format parameters containing time, level, message, file,
     * line, and token map.
     *
     * @return Stream containing a single-line JSON object and newline.
     *
     * @details Writes the opening brace, each member separated by a comma and
     * space, then the closing brace and a newline using the token map
     * punctuation, without a trailing comma.
     */
    auto FormatJson::single_line_style(const FormatParams &params) -> std::stringstream
    {
        auto fields{makeFormatJsonFields(params)};
        const str &left_brace{fields.token_map.at(str{key::LEFT_BRACE})};
        const str &right_brace{fields.token_map.at(str{key::RIGHT_BRACE})};
        const str &comma{fields.token_map.at(str{key::COMMA})};

        std::stringstream buf;
        buf
            << left_brace << fields.space_01;
        appendQuotedMember(buf, fields, key::TIME, fields.time);
        buf << comma << fields.space_01;
        appendQuotedMember(buf, fields, key::LEVEL, fields.level);
        buf << comma << fields.space_01;
        appendQuotedMember(buf, fields, key::MESSAGE, fields.message);
        buf << comma << fields.space_01;
        appendQuotedMember(buf, fields, key::FILE, fields.file);
        buf << comma << fields.space_01;
        appendLineMember(buf, fields);
        buf << fields.space_01 << right_brace << fields.next_line;
        return buf;
    }

    /**
     * @brief Formats a log entry as indented JSON.
     *
     * @param params Format parameters containing time, level, message, file,
     * line, and token map.
     *
     * @return Stream containing an indented JSON object and newline.
     *
     * @details Writes the opening brace on its own line, each member on an
     * indented line separated by a comma, and the closing brace on the final
     * line using the token map punctuation, without a trailing comma.
     */
    auto FormatJson::default_style(const FormatParams &params) -> std::stringstream
    {
        auto fields{makeFormatJsonFields(params)};
        const str &left_brace{fields.token_map.at(str{key::LEFT_BRACE})};
        const str &right_brace{fields.token_map.at(str{key::RIGHT_BRACE})};
        const str &comma{fields.token_map.at(str{key::COMMA})};

        std::stringstream buf;
        buf << left_brace << fields.next_line;
        buf << fields.space_04;
        appendQuotedMember(buf, fields, key::TIME, fields.time);
        buf << comma << fields.next_line;
        buf << fields.space_04;
        appendQuotedMember(buf, fields, key::LEVEL, fields.level);
        buf << comma << fields.next_line;
        buf << fields.space_04;
        appendQuotedMember(buf, fields, key::MESSAGE, fields.message);
        buf << comma << fields.next_line;
        buf << fields.space_04;
        appendQuotedMember(buf, fields, key::FILE, fields.file);
        buf << comma << fields.next_line;
        buf << fields.space_04;
        appendLineMember(buf, fields);
        buf << fields.next_line;
        buf << right_brace << fields.next_line;
        return buf;
    }

    /**
     * @brief Dispatches formatting to the JSON style selected in params.
     *
     * @param params Format parameters including the desired style.
     *
     * @return Formatted JSON log entry string.
     *
     * @details Calls single_line_style() for SINGLE_LINE_STYLE and
     * default_style() for all other styles, then returns the stream contents.
     */
    auto FormatJson::format(const FormatParams &params) -> str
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
