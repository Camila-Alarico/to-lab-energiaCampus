#pragma once

#include <optional>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

// Resultado de una operacion que puede fallar de forma recuperable (sin excepciones).
// Se usara en CsvCampusAdapter (Result<EnergyCampus>).
template <typename T>
class Result {
public:
    static Result success(T value) {
        Result r;
        r.value_ = std::move(value);
        return r;
    }

    static Result failure(std::string error) {
        Result r;
        r.error_ = std::move(error);
        return r;
    }

    bool ok() const { return value_.has_value(); }
    explicit operator bool() const { return ok(); }
    const std::string& error() const { return error_; }

    const T& value() const {
        if (!value_) {
            throw std::logic_error("Result sin valor: " + error_);
        }
        return *value_;
    }

    T& value() {
        if (!value_) {
            throw std::logic_error("Result sin valor: " + error_);
        }
        return *value_;
    }

    // Aplica una lambda al valor si existe; propaga el error si no.
    template <typename F>
    auto map(F&& f) const -> Result<std::invoke_result_t<F, const T&>> {
        using U = std::invoke_result_t<F, const T&>;
        if (!ok()) {
            return Result<U>::failure(error_);
        }
        return Result<U>::success(f(*value_));
    }

private:
    Result() = default;

    std::optional<T> value_;
    std::string error_;
};