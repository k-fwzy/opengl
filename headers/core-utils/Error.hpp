#pragma once

#include <cstdio>
#include <exception>
#include <format>
#include <source_location>
#include <utility>
#include <expected>
#include <print>

#include "core_types.hpp"

using namespace core;
enum class
Severity { Crit,
            Err,
            Warn,
            Info };
enum class
ErrCode { Unknown, };
static constexpr vstr
to_string(
    Severity s
) noexcept {
    switch(s){
        case Severity::Crit:
                        return "crit";
        case Severity::Err:
                        return "err";
        case Severity::Warn:
                        return "warn";
        case Severity::Info:
                        return "info";
    }
    return "unknown";
}

struct _Error {
    Severity level;
    std::string msg;

    template<typename T>
    operator std::expected<T, _Error>() const;
};

template<typename T>
_Error::operator std::expected<T, _Error>() const {
    return std::unexpected<_Error>(*this);
}

struct Err {
    template<typename... Args>
    static std::unexpected<_Error>
    info(
        fstr<Args...> fmt,
        Args&&... args
    ){
        return std::unexpected<_Error>(
            _Error{ Severity::Info,
                    std::format(fmt,
                        std::forward<Args>(args)...) });
    }

    template<typename... Args>
    static std::unexpected<_Error>
    warn(
        fstr<Args...> fmt,
        Args&&... args
    ){
        return std::unexpected<_Error>(
            _Error{ Severity::Warn,
                    std::format(fmt,
                        std::forward<Args>(args)...) });
    }

    template<typename... Args>
    static std::unexpected<_Error>
    err(
        fstr<Args...> fmt,
        Args&&... args
    ){
        return std::unexpected<_Error>(
            _Error{ Severity::Err,
                    std::format(fmt,
                        std::forward<Args>(args)...) });
    }

    template<typename... Args>
    static std::unexpected<_Error>
    crit(
        fstr<Args...> fmt,
        Args&&... args
    ){
        return std::unexpected<_Error>(
            _Error{ Severity::Crit,
                    std::format(fmt,
                        std::forward<Args>(args)...) });
    }
};
