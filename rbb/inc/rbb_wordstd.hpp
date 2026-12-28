/**
 * Date   : 2026 - 12 - 28
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
**/
#pragma once
#ifndef RBB_WORDSTD_HPP
#define RBB_WORDSTD_HPP

namespace rbb::wordstd::cfg::k {
    constexpr char *ENABLE_CONSOLE_COMPATIBLE_MODE {"ENABLE_CONSOLE_COMPATIBLE_MODE"};
    constexpr char *ENABLE_CONSOLE_HIGHLIGHT_MODE {"ENABLE_CONSOLE_HIGHLIGHT_MODE"};
    constexpr char *ENABLE_CONSOLE_BOLD_FONT_MODE {"ENABLE_CONSOLE_BOLD_FONT_MODE"};
    constexpr char *LOG_CONSOLE_LEVEL_FILTER {"LOG_CONSOLE_LEVEL_FILTER"};
    constexpr char *LOG_CONSOLE_FORMAT_STYLE {"LOG_CONSOLE_FORMAT_STYLE"};
    constexpr char *LOG_CONSOLE_OUTPUT_MODE {"LOG_CONSOLE_OUTPUT_MODE"};
    constexpr char *LOG_FILE_FORMAT_STYLE {"LOG_FILE_FORMAT_STYLE"};
    constexpr char *LOG_FILE_OUTPUT_MODE {"LOG_FILE_OUTPUT_MODE"};
    constexpr char *LOG_WRITE_FILE_PATH {"LOG_WRITE_FILE_PATH"};
    constexpr char *LOG_WRITE_FILE_NAME {"LOG_WRITE_FILE_NAME"};
    constexpr char *LOG_FILE_SIZE_LIMIT {"LOG_FILE_SIZE_LIMIT"};
    constexpr char *LOG_FILE_LEVEL_FILTER {"LOG_FILE_LEVEL_FILTER"};
    constexpr char *LOG_MINI_LEVEL_FILTER {"LOG_MINI_LEVEL_FILTER"};
}

namespace rbb::wordstd::cfg::v {
    constexpr char *LOG_FILE_SIZE_LIMIT_VALUE {"128MB"};
    constexpr char *DEBUG {"debug"};
    constexpr char *INFO {"info"};
    constexpr char *WARNING {"warning"};
    constexpr char *ERROR {"error"};
    constexpr char *FATAL {"fatal"};
    constexpr char *COMMENT {"#"};
    constexpr char *SEMICOLON {";"};
    constexpr char *EQUAL {"="};
    constexpr char *QUOTE {"\""};
    constexpr char *CONSOLE {"console"};
    constexpr char *FILE {"file"};
    constexpr char *TEXT {"text"};
    constexpr char *JSON {"json"};
    constexpr char *XML {"xml"};
    constexpr char *FALSE {"false"};
    constexpr char *TRUE {"true"};
}

namespace rbb::wordstd::k {
    constexpr char *MESSAGE {"message"};                           // MESSAGE
    constexpr char *TIME {"time"};                                 // TIME
    constexpr char *LINE {"line"};                                 // LINE
    constexpr char *FILE {"file"};                                 // FILE
    constexpr char *LEFT_BRACE {"left_brace"};                     // {
    constexpr char *RIGHT_BRACE {"right_brace"};                   // }
    constexpr char *LEFT_SQUARE_BRACKET {"left_square_bracket"};   // [
    constexpr char *RIGHT_SQUARE_BRACKET {"right_square_bracket"}; // ]
    constexpr char *LEFT_PARENTHESIS {"left_parenthesis"};         // (
    constexpr char *RIGHT_PARENTHESIS {"right_parenthesis"};       // )
    constexpr char *SEQUENCE {"sequence"};                         // SEQUENCE
    constexpr char *LEVEL {"level"};                               // LEVEL
    constexpr char *COLON {"colon"};                               // :
    constexpr char *COMMA {"comma"};                               // ,
    constexpr char *EQUAL {"equal"};                               // =
    constexpr char *QUOTE {"quote"};                               // "
    constexpr char *GT {"gt"};                                     // >
    constexpr char *LT {"lt"};                                     // <
    constexpr char *SLASH {"slash"};                               // /
    constexpr char *QUESTION {"question"};                         // ?
    constexpr char *DEBUG {"debug"};                               // DEBUG
    constexpr char *INFO {"info"};                                 // INFO
    constexpr char *WARNING {"warning"};                           // WARNING
    constexpr char *ERROR {"error"};                               // ERROR
    constexpr char *FATAL {"fatal"};                               // FATAL
    constexpr char *XML_RECORD {"xml_record"};                     // record    xml
    constexpr char *XML_TIME {"xml_time"};                         // time      xml
    constexpr char *XML_LEVEL {"xml_level"};                       // level     xml
    constexpr char *XML_MESSAGE {"xml_message"};                   // message   xml
    constexpr char *XML_SEQUENCE {"xml_sequence"};                 // sequence  xml
    constexpr char *XML_FILE {"xml_file"};                         // file      xml
    constexpr char *XML_LINE {"xml_line"};                         // line      xml
}

namespace rbb::wordstd::v {
    constexpr char *MESSAGE {"MESSAGE"};        // MESSAGE
    constexpr char *TIME {"TIME"};              // TIME
    constexpr char *LINE {"LINE"};              // LINE
    constexpr char *FILE {"FILE"};              // FILE
    constexpr char *LEFT_BRACE {"{"};           // {
    constexpr char *RIGHT_BRACE {"}"};          // }
    constexpr char *LEFT_SQUARE_BRACKET {"["};  // [
    constexpr char *RIGHT_SQUARE_BRACKET {"]"}; // ]
    constexpr char *LEFT_PARENTHESIS {"("};     // (
    constexpr char *RIGHT_PARENTHESIS {")"};    // )
    constexpr char *SEQUENCE {"SEQUENCE"};      // SEQUENCE
    constexpr char *LEVEL {"LEVEL"};            // LEVEL
    constexpr char *COLON {":"};                // :
    constexpr char *COMMA {","};                // ,
    constexpr char *EQUAL {"="};                // =
    constexpr char *QUOTE {"\""};               // "
    constexpr char *GT {">"};                   // >
    constexpr char *LT {"<"};                   // <
    constexpr char *SLASH {"/"};                // /
    constexpr char *QUESTION {"?"};             // ?
    constexpr char *DEBUG {"DEBUG"};            // DEBUG
    constexpr char *INFO {"INFO"};              // INFO
    constexpr char *WARNING {"WARNING"};        // WARNING
    constexpr char *ERROR {"ERROR"};            // ERROR
    constexpr char *FATAL {"FATAL"};            // FATAL
    constexpr char *XML_RECORD {"record"};      // record
    constexpr char *XML_TIME {"time"};          // time
    constexpr char *XML_LEVEL {"level"};        // level
    constexpr char *XML_MESSAGE {"message"};    // message
    constexpr char *XML_SEQUENCE {"sequence"};  // sequence
    constexpr char *XML_FILE {"file"};          // file
    constexpr char *XML_LINE {"line"};          // line
}

namespace rbb::wordstd::o {
    constexpr char *SPACE_08 {"        "}; // space 8
    constexpr char *SPACE_04 {"    "};     // space 4
    constexpr char *SPACE_03 {"   "};      // space 3
    constexpr char *SPACE_02 {"  "};       // space 2
    constexpr char *SPACE_01 {" "};        // space 1
    constexpr char *NEXT_LINE {"\n"};      // \n
    constexpr char *COMMENT {"#"};         // #
}

#endif  // RBB_WORDSTD_HPP
