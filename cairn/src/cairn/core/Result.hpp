#pragma once

#include <functional>
#include <type_traits>
#include <variant>

#include "cairn/core/Logger.hpp"

namespace cairn::core
{

    ////////////////////////////////////////////////////////////////////////////////////
    // Success
    ////////////////////////////////////////////////////////////////////////////////////
    template<typename T = std::monostate>
    struct Success
    {
    public:
        // Constructor
        constexpr Success(T value = T()) noexcept
            : m_Value(std::move(value))
        {
        }

        template<typename O>
            requires(!std::same_as<O, T> && std::convertible_to<O, T>)
        constexpr Success(Success<O> other)
            : m_Value(std::move(other.value()))
        {
        }

        // Getters
        T& value() noexcept
        {
            return m_Value;
        }

        const T& value() const noexcept
        {
            return m_Value;
        }

    private:
        T m_Value;
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // Error
    ////////////////////////////////////////////////////////////////////////////////////
    template<typename E>
    struct Error
    {
    public:
        // Constructor
        constexpr Error(E error = E()) noexcept
            : m_Error(std::move(error))
        {
        }

        template<typename O>
            requires(!std::same_as<O, E> && std::convertible_to<O, E>)
        constexpr Error(Error<O> other)
            : m_Error(std::move(other.error()))
        {
        }

        // Getters
        E& error() noexcept
        {
            return m_Error;
        }

        const E& error() const noexcept
        {
            return m_Error;
        }

    private:
        E m_Error;
    };

    ////////////////////////////////////////////////////////////////////////////////////
    // Result<T, E>
    ////////////////////////////////////////////////////////////////////////////////////
    template<class T, class E>
    class Result
    {
    public:
        using Value = std::conditional_t<std::is_void_v<T>, std::monostate, T>;

    public:
        // Constructors
        template<typename V>
            requires std::convertible_to<V, Value>
        constexpr Result(Success<V> success) noexcept
            : m_Data(std::in_place_type<Success<Value>>, std::move(success.value()))
        {
        }

        template<typename V>
            requires std::convertible_to<V, E>
        constexpr Result(Error<V> error) noexcept
            : m_Data(std::in_place_type<Error<E>>, std::move(error.error()))
        {
        }

        // Methods
        template<typename F>
        constexpr auto map(F&& func)
        {
            using FResult = std::remove_cvref_t<decltype(call(std::forward<F>(func)))>;
            using ResultType = Result<FResult, E>;

            if (is_error())
            {
                return ResultType(Error<E>(error()));
            }

            if constexpr (std::is_void_v<FResult>)
            {
                call(std::forward<F>(func));
                return ResultType(Success<>());
            }
            else
            {
                return ResultType(Success<FResult>(call(std::forward<F>(func))));
            }
        }

        template<typename F>
            requires(!std::is_same_v<std::invoke_result_t<F, E>, void>)
        constexpr auto map_err(F&& func)
        {
            using FResult = std::remove_cvref_t<std::invoke_result_t<F, E>>;
            using ResultType = Result<T, FResult>;

            if (is_success())
            {
                return ResultType(Success<Value>(value()));
            }

            return ResultType(Err<FResult>(std::invoke(std::forward<F>(func), error())));
        }

        // Getters
        constexpr Value value()
        {
            CAIRN_ASSERT(is_success(), "Extracting succesful result from a error result.");
            return std::move(std::get<Success<Value>>(m_Data).value());
        }

        constexpr Value value_or(Value fallback)
        {
            if (std::holds_alternative<Success<Value>>(m_Data))
            {
                return std::move(std::get<Success<Value>>(m_Data).value());
            }

            return std::move(fallback);
        }

        constexpr E error()
        {
            CAIRN_ASSERT(is_error(), "Extracting error result from a succesful result.");
            return std::move(std::get<Error<E>>(m_Data).error());
        }

        constexpr bool is_success() const noexcept
        {
            return m_Data.index() == 0;
        }
        constexpr bool is_error() const noexcept
        {
            return !is_success();
        }

        // Operators
        constexpr explicit operator bool() const noexcept
        {
            return is_success();
        }

    private:
        // Private methods
        template<typename F>
        constexpr decltype(auto) call(F&& func)
        {
            if constexpr (std::is_void_v<T>)
            {
                return std::invoke(std::forward<F>(func));
            }
            else
            {
                return std::invoke(std::forward<F>(func), value());
            }
        }

    private:
        std::variant<Success<Value>, Error<E>> m_Data;
    };

}
