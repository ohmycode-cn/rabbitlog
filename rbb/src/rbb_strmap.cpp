/**
 * Date   : 2026 - 12 - 31
 * Author : ohmycode-cn
 * E-Mail : ohcode@163.com
 * License: GPL3.0
 **/
#include "rbb_strmap.hpp"
#include "rbb_logtype.hpp"
#include "rbb_wordstd.hpp"

namespace rbb::smps
{
    /**
     * @brief Builds the log token replacement map.
     *
     * @return Map containing all 32 token keys paired with their replacement
     * values.
     *
     * @details Populates entries in wordstd::k and wordstd::v declaration
     * order; values are converted explicitly from string_view to string.
     */
    auto token_map() -> smp
    {
        namespace k = rbb::wordstd::k;
        namespace v = rbb::wordstd::v;

        const smp map{
            {str{k::MESSAGE}, str{v::MESSAGE}},
            {str{k::TIME}, str{v::TIME}},
            {str{k::LINE}, str{v::LINE}},
            {str{k::FILE}, str{v::FILE}},
            {str{k::LEFT_BRACE}, str{v::LEFT_BRACE}},
            {str{k::RIGHT_BRACE}, str{v::RIGHT_BRACE}},
            {str{k::LEFT_SQUARE_BRACKET}, str{v::LEFT_SQUARE_BRACKET}},
            {str{k::RIGHT_SQUARE_BRACKET}, str{v::RIGHT_SQUARE_BRACKET}},
            {str{k::LEFT_PARENTHESIS}, str{v::LEFT_PARENTHESIS}},
            {str{k::RIGHT_PARENTHESIS}, str{v::RIGHT_PARENTHESIS}},
            {str{k::SEQUENCE}, str{v::SEQUENCE}},
            {str{k::LEVEL}, str{v::LEVEL}},
            {str{k::COLON}, str{v::COLON}},
            {str{k::COMMA}, str{v::COMMA}},
            {str{k::EQUAL}, str{v::EQUAL}},
            {str{k::QUOTE}, str{v::QUOTE}},
            {str{k::GT}, str{v::GT}},
            {str{k::LT}, str{v::LT}},
            {str{k::SLASH}, str{v::SLASH}},
            {str{k::QUESTION}, str{v::QUESTION}},
            {str{k::DEBUG}, str{v::DEBUG}},
            {str{k::INFO}, str{v::INFO}},
            {str{k::WARNING}, str{v::WARNING}},
            {str{k::ERROR}, str{v::ERROR}},
            {str{k::FATAL}, str{v::FATAL}},
            {str{k::XML_RECORD}, str{v::XML_RECORD}},
            {str{k::XML_TIME}, str{v::XML_TIME}},
            {str{k::XML_LEVEL}, str{v::XML_LEVEL}},
            {str{k::XML_MESSAGE}, str{v::XML_MESSAGE}},
            {str{k::XML_SEQUENCE}, str{v::XML_SEQUENCE}},
            {str{k::XML_FILE}, str{v::XML_FILE}},
            {str{k::XML_LINE}, str{v::XML_LINE}},
        };

        return map;
    }
} // namespace rbb::smps
