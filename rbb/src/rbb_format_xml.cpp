/**
 * Date   : 2026 - 12 - 27
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#include "rbb_format.hpp"
#include "rbb_format_xml.hpp"
#include "rbb_logtype.hpp"
#include "rbb_wordstd.hpp"
#include <sstream>

namespace rbb::format
{
    namespace
    {
        namespace key = rbb::wordstd::k;
        namespace tag = rbb::wordstd::v;
        namespace oth = rbb::wordstd::o;

        /**
         * @brief Delegated parameter list shared by XML format style helpers.
         *
         * @details Keeps the common formatting inputs in one place so breaking
         * changes to the parameter layout do not require updating every style
         * implementation. Large data is not copied: string fields are
         * non-owning views and the token map is held by reference. Only small
         * view, reference, and scalar values are copied.
         */
        struct FormatXmlFields
        {
            stv next_line;
            stv space_04;
            const smp &token_map;
            stv time;
            stv level;
            stv message;
            stv file;
            i32 line;
        };

        /**
         * @brief Binds the fields shared by the XML format styles.
         *
         * @param params Format parameters to read.
         *
         * @return Structure holding token constants and parameter fields.
         *
         * @details References string data and params.token without copying
         * the underlying buffers, so both style helpers avoid repeating the
         * same setup.
         */
        auto makeFormatXmlFields(const FormatParams &params) -> FormatXmlFields
        {
            return FormatXmlFields{
                .next_line = oth::NEXT_LINE,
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
         * @brief Appends one XML element with text content.
         *
         * @param buf Output stream receiving the element.
         * @param fields Shared XML token and parameter fields.
         * @param name Element name to wrap the value with.
         * @param value Text content of the element.
         *
         * @return None.
         *
         * @details Writes <name>value</name> using the less-than, greater-than,
         * and slash tokens from the shared fields.
         */
        auto appendTextElement(
            std::stringstream &buf,
            const FormatXmlFields &fields,
            const stv name,
            const stv value) -> void
        {
            const str &lt{fields.token_map.at(str{key::LT})};
            const str &gt{fields.token_map.at(str{key::GT})};
            const str &slash{fields.token_map.at(str{key::SLASH})};

            buf << lt << name << gt << value << lt << slash << name << gt;
        }

        /**
         * @brief Appends the numeric line XML element.
         *
         * @param buf Output stream receiving the element.
         * @param fields Shared XML token and parameter fields.
         *
         * @return None.
         *
         * @details Writes <line>value</line> using the less-than, greater-than,
         * and slash tokens from the shared fields.
         */
        auto appendLineElement(std::stringstream &buf, const FormatXmlFields &fields) -> void
        {
            const str &lt{fields.token_map.at(str{key::LT})};
            const str &gt{fields.token_map.at(str{key::GT})};
            const str &slash{fields.token_map.at(str{key::SLASH})};

            buf << lt << tag::XML_LINE << gt << fields.line << lt << slash << tag::XML_LINE << gt;
        }
    } // namespace

    /**
     * @brief Formats a log entry as single-line XML.
     *
     * @param params Format parameters containing time, level, message, file,
     * line, and token map.
     *
     * @return Stream containing a single-line XML record and newline.
     *
     * @details Writes a record element containing time, level, message, file,
     * and line child elements on one line using the token map punctuation.
     */
    auto FormatXML::single_line_style(const FormatParams &params) -> std::stringstream
    {
        auto fields{makeFormatXmlFields(params)};
        const str &lt{fields.token_map.at(str{key::LT})};
        const str &gt{fields.token_map.at(str{key::GT})};
        const str &slash{fields.token_map.at(str{key::SLASH})};

        std::stringstream buf;
        buf << lt << tag::XML_RECORD << gt;
        appendTextElement(buf, fields, tag::XML_TIME, fields.time);
        appendTextElement(buf, fields, tag::XML_LEVEL, fields.level);
        appendTextElement(buf, fields, tag::XML_MESSAGE, fields.message);
        appendTextElement(buf, fields, tag::XML_FILE, fields.file);
        appendLineElement(buf, fields);
        buf << lt << slash << tag::XML_RECORD << gt << fields.next_line;
        return buf;
    }

    /**
     * @brief Formats a log entry as indented XML.
     *
     * @param params Format parameters containing time, level, message, file,
     * line, and token map.
     *
     * @return Stream containing an indented XML record and newline.
     *
     * @details Writes the record element and each child element on indented
     * lines using the token map punctuation.
     */
    auto FormatXML::default_style(const FormatParams &params) -> std::stringstream
    {
        auto fields{makeFormatXmlFields(params)};
        const str &lt{fields.token_map.at(str{key::LT})};
        const str &gt{fields.token_map.at(str{key::GT})};
        const str &slash{fields.token_map.at(str{key::SLASH})};

        std::stringstream buf;
        buf << lt << tag::XML_RECORD << gt << fields.next_line;
        buf << fields.space_04;
        appendTextElement(buf, fields, tag::XML_TIME, fields.time);
        buf << fields.next_line;
        buf << fields.space_04;
        appendTextElement(buf, fields, tag::XML_LEVEL, fields.level);
        buf << fields.next_line;
        buf << fields.space_04;
        appendTextElement(buf, fields, tag::XML_MESSAGE, fields.message);
        buf << fields.next_line;
        buf << fields.space_04;
        appendTextElement(buf, fields, tag::XML_FILE, fields.file);
        buf << fields.next_line;
        buf << fields.space_04;
        appendLineElement(buf, fields);
        buf << fields.next_line;
        buf << lt << slash << tag::XML_RECORD << gt << fields.next_line;
        return buf;
    }

    /**
     * @brief Dispatches formatting to the XML style selected in params.
     *
     * @param params Format parameters including the desired style.
     *
     * @return Formatted XML log entry string.
     *
     * @details Calls single_line_style() for SINGLE_LINE_STYLE and
     * default_style() for all other styles, then returns the stream contents.
     */
    auto FormatXML::format(const FormatParams &params) -> str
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
