/**
 * Date   : 2026 - 12 - 27
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#pragma once
#ifndef RBB_OUTPUT_FILE_HPP
#define RBB_OUTPUT_FILE_HPP

#include <fstream>
#include <memory>
#include "rbb_logtype.hpp"
#include "rbb_output.hpp"

namespace rbb::output
{
    struct OutputFileParams
    {
        str fname{""};
        str fpath{""};
    };
    class OutputFile : public Output
    {
      private:
        struct OutputFileParams ofp;
        std::unique_ptr<std::ofstream> ofs;

      private:
        auto write(const str &line) -> bool;

      private:
        auto guard(bool (OutputFile::*func)(), bool &flag) -> bool;
        auto check() -> bool;
        auto openf() -> bool;
        auto cfile() -> void;

      public:
        auto init(const struct OutputFileParams &params) -> bool;
        auto output(const str &line) -> void override;
        ~OutputFile() override;
    };
} // namespace rbb::output

#endif // RBB_OUTPUT_FILE_HPP
