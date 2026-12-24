#pragma once

#include <cctype>
#include <ranges>
#include <format>
#include <source_location>

namespace cairn::core
{

    ////////////////////////////////////////////////////////////////////////////////////
    // Error
    ////////////////////////////////////////////////////////////////////////////////////
    class Error
    {
    public:
        static constexpr const std::string_view s_EmptyMessage = "developer left error message empty";

    public:
        // Constructor
        explicit Error(const std::string& message, std::source_location location = std::source_location::current())
            : m_Message((message.empty() ? s_EmptyMessage : message)), m_Location(location)
        {
        }

        // Getters
        [[nodiscard]] std::string flat_error() const
        {
            const auto loweredView =
                std::ranges::views::transform(m_Message, [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            std::string lowered = std::string(loweredView.begin(), loweredView.end());

            if (lowered.ends_with('.'))
            {
                return lowered.substr(0ULL, lowered.size() - 1ULL);
            }

            return lowered;
        }

        [[nodiscard]] std::string error_sentence() const
        {
            std::string flat = flat_error();
            flat.front() = static_cast<char>(std::toupper(static_cast<unsigned char>(flat.front())));

            return flat.append(std::string(1, '.'));
        }

        [[nodiscard]] std::string debug_error() const
        {
            return std::format("{0}\n  location: {1}:{2}\n  function: {3}", error_sentence(), m_Location.file_name(),
                m_Location.line(), m_Location.function_name());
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
#define CAIRN_ERROR(name)                    /* NOLINT */                                                                        \
    class name : public ::cairn::core::Error /* NOLINT */                                                                        \
    {                                                                                                                            \
    public:                                                                                                                      \
        using ::cairn::core::Error::Error;                                                                                       \
                                                                                                                                 \
    public:                                                                                                                      \
        template<typename... TArgs>                                                                                              \
        explicit name(std::source_location location, std::format_string<TArgs...> fmt, TArgs&&... args)                          \
            : Error(std::format(fmt, std::forward<TArgs>(args)...), location)                                                    \
        {                                                                                                                        \
        }                                                                                                                        \
    }
