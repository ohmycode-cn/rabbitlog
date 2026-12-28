/**
 * Date   : 2026 - 12 - 28
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
**/
#pragma once
#ifndef RBB_WORDSTD_HPP
#define RBB_WORDSTD_HPP

#include <string_view>

namespace rbb::wordstd::cfg::k {
    inline constexpr std::string_view ENABLE_CONSOLE_COMPATIBLE_MODE {"ENABLE_CONSOLE_COMPATIBLE_MODE"};
    inline constexpr std::string_view ENABLE_CONSOLE_HIGHLIGHT_MODE {"ENABLE_CONSOLE_HIGHLIGHT_MODE"};
    inline constexpr std::string_view ENABLE_CONSOLE_BOLD_FONT_MODE {"ENABLE_CONSOLE_BOLD_FONT_MODE"};
    inline constexpr std::string_view LOG_CONSOLE_LEVEL_FILTER {"LOG_CONSOLE_LEVEL_FILTER"};
    inline constexpr std::string_view LOG_CONSOLE_FORMAT_STYLE {"LOG_CONSOLE_FORMAT_STYLE"};
    inline constexpr std::string_view LOG_CONSOLE_OUTPUT_MODE {"LOG_CONSOLE_OUTPUT_MODE"};
    inline constexpr std::string_view LOG_FILE_FORMAT_STYLE {"LOG_FILE_FORMAT_STYLE"};
    inline constexpr std::string_view LOG_FILE_OUTPUT_MODE {"LOG_FILE_OUTPUT_MODE"};
    inline constexpr std::string_view LOG_WRITE_FILE_PATH {"LOG_WRITE_FILE_PATH"};
    inline constexpr std::string_view LOG_WRITE_FILE_NAME {"LOG_WRITE_FILE_NAME"};
    inline constexpr std::string_view LOG_FILE_SIZE_LIMIT {"LOG_FILE_SIZE_LIMIT"};
    inline constexpr std::string_view LOG_FILE_LEVEL_FILTER {"LOG_FILE_LEVEL_FILTER"};
    inline constexpr std::string_view LOG_MINI_LEVEL_FILTER {"LOG_MINI_LEVEL_FILTER"};
}

namespace rbb::wordstd::cfg::v {
    inline constexpr std::string_view LOG_FILE_SIZE_LIMIT_VALUE {"128MB"};
    inline constexpr std::string_view DEBUG {"debug"};
    inline constexpr std::string_view INFO {"info"};
    inline constexpr std::string_view WARNING {"warning"};
    inline constexpr std::string_view ERROR {"error"};
    inline constexpr std::string_view FATAL {"fatal"};
    inline constexpr std::string_view COMMENT {"#"};
    inline constexpr std::string_view SEMICOLON {";"};
    inline constexpr std::string_view EQUAL {"="};
    inline constexpr std::string_view QUOTE {"\""};
    inline constexpr std::string_view CONSOLE {"console"};
    inline constexpr std::string_view FILE {"file"};
    inline constexpr std::string_view TEXT {"text"};
    inline constexpr std::string_view JSON {"json"};
    inline constexpr std::string_view XML {"xml"};
    inline constexpr std::string_view FALSE {"false"};
    inline constexpr std::string_view TRUE {"true"};
}

namespace rbb::wordstd::k {
    inline constexpr std::string_view MESSAGE {"message"};                           // MESSAGE
    inline constexpr std::string_view TIME {"time"};                                 // TIME
    inline constexpr std::string_view LINE {"line"};                                 // LINE
    inline constexpr std::string_view FILE {"file"};                                 // FILE
    inline constexpr std::string_view LEFT_BRACE {"left_brace"};                     // {
    inline constexpr std::string_view RIGHT_BRACE {"right_brace"};                   // }
    inline constexpr std::string_view LEFT_SQUARE_BRACKET {"left_square_bracket"};   // [
    inline constexpr std::string_view RIGHT_SQUARE_BRACKET {"right_square_bracket"}; // ]
    inline constexpr std::string_view LEFT_PARENTHESIS {"left_parenthesis"};         // (
    inline constexpr std::string_view RIGHT_PARENTHESIS {"right_parenthesis"};       // )
    inline constexpr std::string_view SEQUENCE {"sequence"};                         // SEQUENCE
    inline constexpr std::string_view LEVEL {"level"};                               // LEVEL
    inline constexpr std::string_view COLON {"colon"};                               // :
    inline constexpr std::string_view COMMA {"comma"};                               // ,
    inline constexpr std::string_view EQUAL {"equal"};                               // =
    inline constexpr std::string_view QUOTE {"quote"};                               // "
    inline constexpr std::string_view GT {"gt"};                                     // >
    inline constexpr std::string_view LT {"lt"};                                     // <
    inline constexpr std::string_view SLASH {"slash"};                               // /
    inline constexpr std::string_view QUESTION {"question"};                         // ?
    inline constexpr std::string_view DEBUG {"debug"};                               // DEBUG
    inline constexpr std::string_view INFO {"info"};                                 // INFO
    inline constexpr std::string_view WARNING {"warning"};                           // WARNING
    inline constexpr std::string_view ERROR {"error"};                               // ERROR
    inline constexpr std::string_view FATAL {"fatal"};                               // FATAL
    inline constexpr std::string_view XML_RECORD {"xml_record"};                     // record    xml
    inline constexpr std::string_view XML_TIME {"xml_time"};                         // time      xml
    inline constexpr std::string_view XML_LEVEL {"xml_level"};                       // level     xml
    inline constexpr std::string_view XML_MESSAGE {"xml_message"};                   // message   xml
    inline constexpr std::string_view XML_SEQUENCE {"xml_sequence"};                 // sequence  xml
    inline constexpr std::string_view XML_FILE {"xml_file"};                         // file      xml
    inline constexpr std::string_view XML_LINE {"xml_line"};                         // line      xml
}

namespace rbb::wordstd::v {
    inline constexpr std::string_view MESSAGE {"MESSAGE"};        // MESSAGE
    inline constexpr std::string_view TIME {"TIME"};              // TIME
    inline constexpr std::string_view LINE {"LINE"};              // LINE
    inline constexpr std::string_view FILE {"FILE"};              // FILE
    inline constexpr std::string_view LEFT_BRACE {"{"};           // {
    inline constexpr std::string_view RIGHT_BRACE {"}"};          // }
    inline constexpr std::string_view LEFT_SQUARE_BRACKET {"["};  // [
    inline constexpr std::string_view RIGHT_SQUARE_BRACKET {"]"}; // ]
    inline constexpr std::string_view LEFT_PARENTHESIS {"("};     // (
    inline constexpr std::string_view RIGHT_PARENTHESIS {")"};    // )
    inline constexpr std::string_view SEQUENCE {"SEQUENCE"};      // SEQUENCE
    inline constexpr std::string_view LEVEL {"LEVEL"};            // LEVEL
    inline constexpr std::string_view COLON {":"};                // :
    inline constexpr std::string_view COMMA {","};                // ,
    inline constexpr std::string_view EQUAL {"="};                // =
    inline constexpr std::string_view QUOTE {"\""};               // "
    inline constexpr std::string_view GT {">"};                   // >
    inline constexpr std::string_view LT {"<"};                   // <
    inline constexpr std::string_view SLASH {"/"};                // /
    inline constexpr std::string_view QUESTION {"?"};             // ?
    inline constexpr std::string_view DEBUG {"DEBUG"};            // DEBUG
    inline constexpr std::string_view INFO {"INFO"};              // INFO
    inline constexpr std::string_view WARNING {"WARNING"};        // WARNING
    inline constexpr std::string_view ERROR {"ERROR"};            // ERROR
    inline constexpr std::string_view FATAL {"FATAL"};            // FATAL
    inline constexpr std::string_view XML_RECORD {"record"};      // record
    inline constexpr std::string_view XML_TIME {"time"};          // time
    inline constexpr std::string_view XML_LEVEL {"level"};        // level
    inline constexpr std::string_view XML_MESSAGE {"message"};    // message
    inline constexpr std::string_view XML_SEQUENCE {"sequence"};  // sequence
    inline constexpr std::string_view XML_FILE {"file"};          // file
    inline constexpr std::string_view XML_LINE {"line"};          // line
}

namespace rbb::wordstd::o {
    inline constexpr std::string_view SPACE_08 {"        "}; // space 8
    inline constexpr std::string_view SPACE_04 {"    "};     // space 4
    inline constexpr std::string_view SPACE_03 {"   "};      // space 3
    inline constexpr std::string_view SPACE_02 {"  "};       // space 2
    inline constexpr std::string_view SPACE_01 {" "};        // space 1
    inline constexpr std::string_view NEXT_LINE {"\n"};      // \n
    inline constexpr std::string_view COMMENT {"#"};         // #
}

#endif  // RBB_WORDSTD_HPP
