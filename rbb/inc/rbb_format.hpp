/**
 * Date   : 2026 - 12 - 27
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
**/
#pragma once
#ifndef RBB_FORMAT_HPP
#define RBB_FORMAT_HPP

#include <unordered_map>
#include <string>

namespace rbb::format {

    struct FormatParams {
        std::string time;
        std::string level;
        std::string message;
        std::unordered_map<std::string, std::string> token;
        std::string file;
        int line;
    };

    class Format {
        public:
        virtual auto format(const FormatParams &params) -> std::string = 0;
        virtual ~Format() = default;
    };
}

#endif  // RBB_FORMAT_HPP
