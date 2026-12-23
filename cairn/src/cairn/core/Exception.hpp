#pragma once

#include <cctype>
#include <ranges>
#include <format>
#include <source_location>
#include <stdexcept>

namespace cairn::core
{

    ////////////////////////////////////////////////////////////////////////////////////
    // Exception
    ////////////////////////////////////////////////////////////////////////////////////
    class Exception : public std::runtime_error
    {
    public:
        static constexpr const std::string_view s_EmptyMessage = "developer left error message empty";

    public:
        // Constructor
        explicit Exception(const std::string& message, std::source_location location = std::source_location::current())
            : std::runtime_error(Exception::debug_error((message.empty() ? std::string(s_EmptyMessage) : message), location)),
              m_Message((message.empty() ? s_EmptyMessage : message)),
              m_Location(location)
        {
        }

        // Getters
        [[nodiscard]] std::string flat_error() const noexcept
        {
            return Exception::flat_error(std::runtime_error::what());
        }

        [[nodiscard]] std::string error_sentence() const noexcept
        {
            return Exception::error_sentence(flat_error());
        }

        [[nodiscard]] std::string debug_error() const noexcept
        {
            return Exception::debug_error(error_sentence(), m_Location);
        }

    private:
        // Private static methods
        [[nodiscard]] static std::string flat_error(const std::string& what) noexcept
        {
            const auto loweredView = std::ranges::views::transform(what, [](unsigned char c) { return std::tolower(c); });
            std::string lowered = std::string(loweredView.begin(), loweredView.end());

            if (lowered.ends_with('.'))
            {
                return lowered.substr(0ULL, lowered.size() - 1ULL);
            }

            return lowered;
        }

        [[nodiscard]] static std::string error_sentence(const std::string& flatError) noexcept
        {
            std::string flat = flatError;
            char firstChar = flat.at(1);
            flat.replace(1UL, 1UL, std::string(1, firstChar));

            return flat.append(std::string(1, '.'));
        }

        [[nodiscard]] static std::string debug_error(
            const std::string& errorSentence, const std::source_location& location) noexcept
        {
            return std::format("{0}\n  location: {1}:{2}\n  function: {3}", errorSentence, location.file_name(), location.line(),
                location.function_name());
        }

    private:
        const std::string m_Message;
        const std::source_location m_Location;
    };

}

////////////////////////////////////////////////////////////////////////////////////
// Macros
////////////////////////////////////////////////////////////////////////////////////
// NOLINT
#define CAIRN_EXCEPTION(name)                    /* NOLINT */                                                                    \
    class name : public ::cairn::core::Exception /* NOLINT */                                                                    \
    {                                                                                                                            \
    public:                                                                                                                      \
        using ::cairn::core::Exception::Exception;                                                                               \
                                                                                                                                 \
    public:                                                                                                                      \
        template<typename... TArgs>                                                                                              \
        explicit name(std::source_location location, std::format_string<TArgs...> fmt, TArgs&&... args)                          \
            : Exception(std::format(fmt, std::forward<TArgs>(args)...), location)                                                \
        {                                                                                                                        \
        }                                                                                                                        \
    }
