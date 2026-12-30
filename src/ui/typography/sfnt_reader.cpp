#include "ui/typography/sfnt_reader.h"

#include <cstring>

namespace vexa
{
namespace
{
constexpr std::size_t k_header_size = 12;
constexpr std::size_t k_record_size = 16;
constexpr std::size_t k_tag_size = 4;
}

sfnt_reader::sfnt_reader(const std::vector<unsigned char>& blob)
    : data_(blob.data()), size_(blob.size())
{
}

bool sfnt_reader::contains(std::size_t at, std::size_t length) const
{
    return at <= size_ && length <= size_ - at;
}

bool sfnt_reader::matches(std::size_t at, const char* tag) const
{
    return contains(at, k_tag_size) && std::memcmp(data_ + at, tag, k_tag_size) == 0;
}

std::size_t sfnt_reader::table(const char* tag) const
{
    const unsigned int count = u16(4);
    for (unsigned int i = 0; i < count; i++)
    {
        const std::size_t record = k_header_size + i * k_record_size;
        if (!contains(record, k_record_size))
            break;
        if (matches(record, tag))
            return u32(record + 8);
    }
    return 0;
}

unsigned int sfnt_reader::u16(std::size_t at) const
{
    return contains(at, 2) ? static_cast<unsigned int>((data_[at] << 8) | data_[at + 1]) : 0u;
}

int sfnt_reader::s16(std::size_t at) const
{
    const int value = static_cast<int>(u16(at));
    return value >= 0x8000 ? value - 0x10000 : value;
}

unsigned int sfnt_reader::u32(std::size_t at) const
{
    return contains(at, 4) ? (u16(at) << 16) | u16(at + 2) : 0u;
}
}
