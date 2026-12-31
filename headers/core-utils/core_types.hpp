#pragma once

#include <cstddef>
#include <cstdint>
#include <expected>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>
#include <format>
#include <memory>

#if __has_include(<stdfloat>)
    #include <stdfloat>
#endif

struct _Error;

// rust-like types
namespace
    core
{
    using i8  = std::int8_t;
    using u8  = std::uint8_t;
    using i16 = std::int16_t;
    using u16 = std::uint16_t;
    using i32 = std::int32_t;
    using u32 = std::uint32_t;
    using i64 = std::int64_t;
    using u64 = std::uint64_t;

    using usize = std::size_t;
    using isize = std::ptrdiff_t;

    #if defined(__STDCPP_FLOAT16_T__)
        using f16 = std::float16_t;
    #else
        using f16 = float;
    #endif
    #if defined(__STDCPP_FLOAT32_T__)
        using f32 = std::float32_t;
    #else
        using f32 = float;
    #endif
    #if defined(__STDCPP_FLOAT64_T__)
        using f64 = std::float64_t;
    #else
        using f64 = double;
    #endif
    #if defined(__STDCPP_FLOAT128_T__)
        using f128 = std::float128_t;
    #else
        using f128 = long double;
    #endif

    using str  = std::string;
    using vstr = std::string_view;
    template<typename... Args>
        using fstr =
            std::format_string<Args...>;
    template<typename... Args>
        using wfstr =
            std::wformat_string<Args...>;

    template<typename K,
                typename V>
    using HashMap =
        std::unordered_map<K, V>;
    template<typename T>
        using Vec =
            std::vector<T>;
    template<class T,
            class Deleter>
        using Box =
            std::unique_ptr<T, Deleter>;
    template<typename T>
        using Ref =
            std::shared_ptr<T>;
    template<typename T>
        using Result =
            std::expected<T, _Error>;
}
