/**
 * Date   : 2026 - 12 - 27
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#include "rbb_logtype.hpp"
#include "rbb_format_json.hpp"

namespace rbb::format
{
    /**
     * @brief Formats a log entry as JSON.
     *
     * @param params Format parameters; currently unused.
     *
     * @return Placeholder string "Tmp String".
     *
     * @details No JSON serialization is implemented yet; the function returns
     * a temporary string and ignores params.
     */
    auto FormatJson::format(const FormatParams &params) -> str
    {
        return "Tmp String";
    }
} // namespace rbb::format
