#include "core/language.h"

namespace vexa::i18n
{
namespace
{
constexpr language_info k_info[k_language_count] = {
    {"EN", "English"},  {"RU", "Русский"},   {"ES", "Español"}, {"FR", "Français"},
    {"IT", "Italiano"}, {"PT", "Português"}, {"DE", "Deutsch"}, {"TR", "Türkçe"},
    {"ZH", "中文"},     {"AR", "ﺔﻴﺑﺮﻌﻟﺍ"},
};
}

const language_info& info(language which)
{
    return k_info[static_cast<int>(which)];
}

language& current()
{
    static language selected = language::english;
    return selected;
}
}
