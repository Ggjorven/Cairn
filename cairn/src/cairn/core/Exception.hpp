#pragma once

#include <cctype>
#include <ranges>
#include <format>
#include <source_location>
#include <stdexcept>
#include <type_traits>
#include <typeindex>

namespace cairn
{

    ////////////////////////////////////////////////////////////////////////////////////
    // Exception
    ////////////////////////////////////////////////////////////////////////////////////
    class Exception : public std::runtime_error
    {
    public:
        static constexpr const std::string_view s_EmptyMessage = "developer left error message empty";

    public:
        explicit Exception(
            const std::string& message, std::type_index type, std::source_location location = std::source_location::current())
            : std::runtime_error(Exception::debug_error((message.empty() ? std::string(s_EmptyMessage) : message), location)),
              m_Message((message.empty() ? s_EmptyMessage : message)),
              m_Location(location),
              m_Type(type)
        {
        }

        [[nodiscard]] std::string flat_error() const noexcept
        {
            return Exception::flat_error(m_Message);
        }

        [[nodiscard]] std::string error_sentence() const noexcept
        {
            return Exception::error_sentence(flat_error());
        }

        [[nodiscard]] std::string debug_error() const noexcept
        {
            return Exception::debug_error(error_sentence(), m_Location);
        }

        [[nodiscard]] std::type_index static_type() const noexcept
        {
            return m_Type;
        }

    private:
        [[nodiscard]] static std::string flat_error(const std::string& what) noexcept
        {
            std::string result = what;

            if (!result.empty() && (result.size() == 1 || !std::isupper(static_cast<unsigned char>(result[1])))) // NOLINT
            {
                result[0] = static_cast<char>(std::tolower(static_cast<unsigned char>(result[0]))); // NOLINT
            }

            if (result.ends_with('.'))
            {
                result.pop_back();
            }

            return result;
        }

        [[nodiscard]] static std::string error_sentence(const std::string& flatError) noexcept
        {
            std::string flat = flatError;
            flat.front() = static_cast<char>(std::toupper(static_cast<unsigned char>(flat.front())));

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
        const std::type_index m_Type; // NOTE: Used for ExceptionHandler
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // ExceptionHandler
    ////////////////////////////////////////////////////////////////////////////////////
    template<typename TBaseException = Exception>
        requires(std::is_base_of_v<Exception, TBaseException>)
    class ExceptionHandler
    {
    public:
        explicit ExceptionHandler(TBaseException& exception)
            : m_Exception(exception)
        {
        }

        template<typename TException, typename F>
        bool handle(const F& func)
            requires(std::is_base_of_v<TBaseException, TException> &&
                     std::is_same_v<std::invoke_result_t<F, std::remove_cvref_t<TException>&>, bool>)
        {
            using TClean = std::remove_cvref_t<TException>;

            if (m_Exception.static_type() == std::type_index(typeid(TClean)))
            {
                func(static_cast<TException&>(m_Exception));
                return true;
            }

            return false;
        }

    private:
        TBaseException& m_Exception;
    };

}

////////////////////////////////////////////////////////////////////////////////////
// Macros
////////////////////////////////////////////////////////////////////////////////////
#define CAIRN_EXCEPTION(name)              /* NOLINT */                                                                          \
    class name : public ::cairn::Exception /* NOLINT */                                                                          \
    {                                                                                                                            \
    public:                                                                                                                      \
        template<typename... TArgs>                                                                                              \
        explicit name(std::source_location location, std::format_string<TArgs...> fmt, TArgs&&... args)                          \
            : Exception(std::format(fmt, std::forward<TArgs>(args)...), std::type_index(typeid(name)), location)                 \
        {                                                                                                                        \
        }                                                                                                                        \
                                                                                                                                 \
    protected:                                                                                                                   \
        name(const std::string& message, std::type_index type, std::source_location location)                                    \
            : ::cairn::Exception(message, type, location)                                                                        \
        {                                                                                                                        \
        }                                                                                                                        \
    }

#define CAIRN_DERIVE_EXCEPTION(name, base) /* NOLINT */                                                                          \
    class name : public base               /* NOLINT */                                                                          \
    {                                                                                                                            \
    public:                                                                                                                      \
        template<typename... TArgs>                                                                                              \
        explicit name(std::source_location location, std::format_string<TArgs...> fmt, TArgs&&... args)                          \
            : base(std::format(fmt, std::forward<TArgs>(args)...), std::type_index(typeid(name)), location)                      \
        {                                                                                                                        \
        }                                                                                                                        \
                                                                                                                                 \
    protected:                                                                                                                   \
        name(const std::string& message, std::type_index type, std::source_location location)                                    \
            : base(message, type, location)                                                                                      \
        {                                                                                                                        \
        }                                                                                                                        \
    }

#ifndef CAIRN_VERIFY
    #define CAIRN_VERIFY(condition, exception, fmt, ...) /*NOLINT*/                                                              \
        do                                                                                                                       \
        {                                                                                                                        \
            if (!(condition))                                                                                                    \
            {                                                                                                                    \
                throw exception(std::source_location::current(), fmt __VA_OPT__(, ) __VA_ARGS__);                                \
            }                                                                                                                    \
        }                                                                                                                        \
        while (false)
#endif
