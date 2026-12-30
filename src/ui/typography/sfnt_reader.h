#pragma once

#include <cstddef>
#include <vector>

namespace vexa
{
class sfnt_reader final
{
  public:
    explicit sfnt_reader(const std::vector<unsigned char>& blob);

    [[nodiscard]] bool contains(std::size_t at, std::size_t length) const;
    [[nodiscard]] bool matches(std::size_t at, const char* tag) const;
    [[nodiscard]] std::size_t table(const char* tag) const;

    [[nodiscard]] unsigned int u16(std::size_t at) const;
    [[nodiscard]] int s16(std::size_t at) const;
    [[nodiscard]] unsigned int u32(std::size_t at) const;

  private:
    const unsigned char* data_ = nullptr;
    std::size_t size_ = 0;
};
}
