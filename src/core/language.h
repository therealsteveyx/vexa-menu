#pragma once

namespace vexa::i18n
{
enum class language
{
    english = 0,
    russian,
    spanish,
    french,
    italian,
    portuguese,
    german,
    turkish,
    chinese,
    arabic,
};

inline constexpr int k_language_count = 10;

struct language_info
{
    const char* code;
    const char* name;
};

const language_info& info(language which);
language& current();
}
