/**
 * Date   : 2026 - 12 - 28
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#pragma once
#ifndef RBB_WORDSTD_HPP
#define RBB_WORDSTD_HPP

#include "rbb_logtype.hpp"

namespace rbb::wordstd::cfg::k
{
    inline constexpr stv ENABLE_CONSOLE_COMPATIBLE_MODE{"ENABLE_CONSOLE_COMPATIBLE_MODE"};
    inline constexpr stv ENABLE_CONSOLE_HIGHLIGHT_MODE{"ENABLE_CONSOLE_HIGHLIGHT_MODE"};
    inline constexpr stv ENABLE_CONSOLE_BOLD_FONT_MODE{"ENABLE_CONSOLE_BOLD_FONT_MODE"};
    inline constexpr stv LOG_CONSOLE_LEVEL_FILTER{"LOG_CONSOLE_LEVEL_FILTER"};
    inline constexpr stv LOG_CONSOLE_FORMAT_STYLE{"LOG_CONSOLE_FORMAT_STYLE"};
    inline constexpr stv LOG_CONSOLE_OUTPUT_MODE{"LOG_CONSOLE_OUTPUT_MODE"};
    inline constexpr stv LOG_FILE_FORMAT_STYLE{"LOG_FILE_FORMAT_STYLE"};
    inline constexpr stv LOG_FILE_OUTPUT_MODE{"LOG_FILE_OUTPUT_MODE"};
    inline constexpr stv LOG_WRITE_FILE_PATH{"LOG_WRITE_FILE_PATH"};
    inline constexpr stv LOG_WRITE_FILE_NAME{"LOG_WRITE_FILE_NAME"};
    inline constexpr stv LOG_FILE_SIZE_LIMIT{"LOG_FILE_SIZE_LIMIT"};
    inline constexpr stv LOG_FILE_LEVEL_FILTER{"LOG_FILE_LEVEL_FILTER"};
    inline constexpr stv LOG_MINI_LEVEL_FILTER{"LOG_MINI_LEVEL_FILTER"};
} // namespace rbb::wordstd::cfg::k

namespace rbb::wordstd::cfg::v
{
    inline constexpr stv LOG_FILE_SIZE_LIMIT_VALUE{"128MB"};
    inline constexpr stv DEBUG{"debug"};
    inline constexpr stv INFO{"info"};
    inline constexpr stv WARNING{"warning"};
    inline constexpr stv ERROR{"error"};
    inline constexpr stv FATAL{"fatal"};
    inline constexpr stv COMMENT{"#"};
    inline constexpr stv SEMICOLON{";"};
    inline constexpr stv EQUAL{"="};
    inline constexpr stv QUOTE{"\""};
    inline constexpr stv CONSOLE{"console"};
    inline constexpr stv FILE{"file"};
    inline constexpr stv TEXT{"text"};
    inline constexpr stv JSON{"json"};
    inline constexpr stv XML{"xml"};
    inline constexpr stv FALSE{"false"};
    inline constexpr stv TRUE{"true"};
} // namespace rbb::wordstd::cfg::v

namespace rbb::wordstd::k
{
    inline constexpr stv MESSAGE{"message"};                           // MESSAGE
    inline constexpr stv TIME{"time"};                                 // TIME
    inline constexpr stv LINE{"line"};                                 // LINE
    inline constexpr stv FILE{"file"};                                 // FILE
    inline constexpr stv LEFT_BRACE{"left_brace"};                     // {
    inline constexpr stv RIGHT_BRACE{"right_brace"};                   // }
    inline constexpr stv LEFT_SQUARE_BRACKET{"left_square_bracket"};   // [
    inline constexpr stv RIGHT_SQUARE_BRACKET{"right_square_bracket"}; // ]
    inline constexpr stv LEFT_PARENTHESIS{"left_parenthesis"};         // (
    inline constexpr stv RIGHT_PARENTHESIS{"right_parenthesis"};       // )
    inline constexpr stv SEQUENCE{"sequence"};                         // SEQUENCE
    inline constexpr stv LEVEL{"level"};                               // LEVEL
    inline constexpr stv COLON{"colon"};                               // :
    inline constexpr stv COMMA{"comma"};                               // ,
    inline constexpr stv EQUAL{"equal"};                               // =
    inline constexpr stv QUOTE{"quote"};                               // "
    inline constexpr stv GT{"gt"};                                     // >
    inline constexpr stv LT{"lt"};                                     // <
    inline constexpr stv SLASH{"slash"};                               // /
    inline constexpr stv QUESTION{"question"};                         // ?
    inline constexpr stv DEBUG{"debug"};                               // DEBUG
    inline constexpr stv INFO{"info"};                                 // INFO
    inline constexpr stv WARNING{"warning"};                           // WARNING
    inline constexpr stv ERROR{"error"};                               // ERROR
    inline constexpr stv FATAL{"fatal"};                               // FATAL
    inline constexpr stv XML_RECORD{"xml_record"};                     // record    xml
    inline constexpr stv XML_TIME{"xml_time"};                         // time      xml
    inline constexpr stv XML_LEVEL{"xml_level"};                       // level     xml
    inline constexpr stv XML_MESSAGE{"xml_message"};                   // message   xml
    inline constexpr stv XML_SEQUENCE{"xml_sequence"};                 // sequence  xml
    inline constexpr stv XML_FILE{"xml_file"};                         // file      xml
    inline constexpr stv XML_LINE{"xml_line"};                         // line      xml
} // namespace rbb::wordstd::k

namespace rbb::wordstd::v
{
    inline constexpr stv MESSAGE{"MESSAGE"};        // MESSAGE
    inline constexpr stv TIME{"TIME"};              // TIME
    inline constexpr stv LINE{"LINE"};              // LINE
    inline constexpr stv FILE{"FILE"};              // FILE
    inline constexpr stv LEFT_BRACE{"{"};           // {
    inline constexpr stv RIGHT_BRACE{"}"};          // }
    inline constexpr stv LEFT_SQUARE_BRACKET{"["};  // [
    inline constexpr stv RIGHT_SQUARE_BRACKET{"]"}; // ]
    inline constexpr stv LEFT_PARENTHESIS{"("};     // (
    inline constexpr stv RIGHT_PARENTHESIS{")"};    // )
    inline constexpr stv SEQUENCE{"SEQUENCE"};      // SEQUENCE
    inline constexpr stv LEVEL{"LEVEL"};            // LEVEL
    inline constexpr stv COLON{":"};                // :
    inline constexpr stv COMMA{","};                // ,
    inline constexpr stv EQUAL{"="};                // =
    inline constexpr stv QUOTE{"\""};               // "
    inline constexpr stv GT{">"};                   // >
    inline constexpr stv LT{"<"};                   // <
    inline constexpr stv SLASH{"/"};                // /
    inline constexpr stv QUESTION{"?"};             // ?
    inline constexpr stv DEBUG{"DEBUG"};            // DEBUG
    inline constexpr stv INFO{"INFO"};              // INFO
    inline constexpr stv WARNING{"WARNING"};        // WARNING
    inline constexpr stv ERROR{"ERROR"};            // ERROR
    inline constexpr stv FATAL{"FATAL"};            // FATAL
    inline constexpr stv XML_RECORD{"record"};      // record
    inline constexpr stv XML_TIME{"time"};          // time
    inline constexpr stv XML_LEVEL{"level"};        // level
    inline constexpr stv XML_MESSAGE{"message"};    // message
    inline constexpr stv XML_SEQUENCE{"sequence"};  // sequence
    inline constexpr stv XML_FILE{"file"};          // file
    inline constexpr stv XML_LINE{"line"};          // line
} // namespace rbb::wordstd::v

namespace rbb::wordstd::o
{
    inline constexpr stv SPACE_08{"        "}; // space 8
    inline constexpr stv SPACE_04{"    "};     // space 4
    inline constexpr stv SPACE_03{"   "};      // space 3
    inline constexpr stv SPACE_02{"  "};       // space 2
    inline constexpr stv SPACE_01{" "};        // space 1
    inline constexpr stv NEXT_LINE{"\n"};      // \n
    inline constexpr stv COMMENT{"#"};         // #
} // namespace rbb::wordstd::o

#endif // RBB_WORDSTD_HPP
