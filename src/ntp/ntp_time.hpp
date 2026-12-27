//
// Created by debilian on 27.12.2026.
//

#pragma once

#include <array>
#include <bit>
#include <chrono>
#include <cstdint>
#include <spdlog/fmt/chrono.h>
#include <spdlog/spdlog.h>

namespace NTPTime {
    struct ShortFormat
    {
        using ShortFormatDuration = std::chrono::duration<uint32_t, std::ratio<1, std::numeric_limits<uint16_t>::max() + 1ULL>>;

        uint16_t seconds;
        uint16_t fraction;

        [[nodiscard]] auto to_duration() const -> ShortFormatDuration
        {
            return ShortFormatDuration{(static_cast<uint32_t>(this->seconds) << 16) | this->fraction};
        }
    };
    static_assert(sizeof(ShortFormat) == 4);


    struct TimestampFormat
    {
        using ShortTimestampFormat = std::chrono::duration<uint64_t, std::ratio<1, std::numeric_limits<uint32_t>::max() + 1ULL>>;

        uint32_t seconds;
        uint32_t fraction;

        [[nodiscard]] auto to_duration() const -> ShortTimestampFormat
        {
            return ShortTimestampFormat{(static_cast<uint64_t>(this->seconds) << 32) | this->fraction};
        }

        static auto now() -> TimestampFormat
        {
            constexpr std::chrono::seconds NTP_UNIX_OFFSET{2'208'988'800};

            const auto since_unix  = std::chrono::system_clock::now().time_since_epoch();
            const auto seconds     = floor<std::chrono::seconds>(since_unix);
            const auto nanoseconds = duration_cast<std::chrono::nanoseconds>(since_unix - seconds).count();

            return {
                    .seconds  = static_cast<uint32_t>((seconds + NTP_UNIX_OFFSET).count()),
                    .fraction = static_cast<uint32_t>((static_cast<uint64_t>(nanoseconds) << 32) / 1'000'000'000ULL),
            };
        }
    };
    static_assert(sizeof(TimestampFormat) == 8);

    struct DateFormat
    {
        uint32_t era_number;
        uint32_t era_offset;
        uint64_t fraction;
    };
    static_assert(sizeof(DateFormat) == 16);
};// namespace NTPTime