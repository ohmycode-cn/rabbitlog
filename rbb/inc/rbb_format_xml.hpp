/**
 * Date   : 2026 - 12 - 27
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#pragma once
#ifndef RBB_FORMAT_XML_HPP
#define RBB_FORMAT_XML_HPP

#include "rbb_logtype.hpp"
#include "rbb_format.hpp"

namespace rbb::format
{
    class FormatXML : public Format
    {
      public:
        auto format(const FormatParams &params) -> str override;
        ~FormatXML() override = default;
    };
} // namespace rbb::format

#endif // RBB_FORMAT_XML_HPP
