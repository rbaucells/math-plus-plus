#ifndef MATHPP_IMPLEMENTATION_VECTOR_SPARSE_COO_OPERATORS_COMPARE_H
#define MATHPP_IMPLEMENTATION_VECTOR_SPARSE_COO_OPERATORS_COMPARE_H

#include <cstddef>
#include <tuple>
#include <type_traits>
#include "../traits.h"
#include "mathpp/implementation/common/compare.h"
#include "mathpp/implementation/common/expressions.h"
#include "mathpp/implementation/common/precision.h"
#include "mathpp/implementation/common/traits.h"

template<coo_sparse_vector_like T, coo_sparse_vector_like U, coo_sparse_vector_like... ARGS> requires has_common_type<typename T::ValueType, typename U::ValueType, typename ARGS::ValueType...>
[[nodiscard]] bool compare(const T& a, const U& b, const ARGS&... args) {
    return compare(Precision(epsilon<underlying_type_t<std::common_type_t<typename T::ValueType, typename U::ValueType, typename ARGS::ValueType...>>>()), a, b, args...);
}

template<coo_sparse_vector_like T, coo_sparse_vector_like U, coo_sparse_vector_like... ARGS> requires has_common_type<typename T::ValueType, typename U::ValueType, typename ARGS::ValueType...>
[[nodiscard]] bool compare(const Precision<underlying_type_t<std::common_type_t<typename T::ValueType, typename U::ValueType, typename ARGS::ValueType...>>> precision, const T& a, const U& b, const ARGS&... args) {
    if (!(a.n() == b.n() && ((b.n() == args.n()) && ...))) {
        return false;
    }

    return [&](const auto& aValues, const auto& bValues, const auto&... argValues) -> bool {
        return [&](const auto& aIndices, const auto& bIndices, const auto&... argIndices) -> bool {
            return [&](auto aValuesIts, auto bValuesIts, auto... argValuesIts) -> bool {
                return [&](auto aIndicesIts, auto bIndicesIts, auto... argIndicesIts) -> bool {
                    for (;;(++(aValuesIts.first), ++(aIndicesIts.first), ++(bValuesIts.first), ++(bIndicesIts.first), (++(argValuesIts.first), ...), (++(argIndicesIts.first), ...))) {
                        const bool aValuesEnd = aValuesIts.first == aValuesIts.second;
                        const bool aIndicesEnd = aIndicesIts.first == aIndicesIts.second;

                        const bool bValuesEnd = bValuesIts.first == bValuesIts.second;
                        const bool bIndicesEnd = bIndicesIts.first == bIndicesIts.second;

                        if (aValuesEnd != aIndicesEnd) {
                            return false;
                        }

                        if (aValuesEnd != bValuesEnd || ((bValuesEnd != (argValuesIts.first == argValuesIts.second)) || ...)) {
                            return false;
                        }

                        if (aIndicesEnd != bIndicesEnd || ((bIndicesEnd != (argIndicesIts.first == argIndicesIts.second)) || ...)) {
                            return false;
                        }

                        if (aValuesEnd || aIndicesEnd) {
                            return true;
                        }

                        if (!compare(precision, *aValuesIts.first, *bValuesIts.first, (*argValuesIts.first)...)) {
                            return false;
                        }

                        if (!compare(*aIndicesIts.first, *bIndicesIts.first, (*argIndicesIts.first)...)) {
                            return false;
                        }
                    }
                }(std::pair(aIndices.begin(), aIndices.end()), std::pair(bIndices.begin(), bIndices.end()), (std::pair(argIndices.begin(), argIndices.end()))...);
            }(std::pair(aValues.begin(), aValues.end()), std::pair(bValues.begin(), bValues.end()), (std::pair(argValues.begin(), argValues.end()))...);
        }(a.indices(), b.indices(), args.indices()...);
    }(a.values(), b.values(), args.values()...);
}

template<std::ranges::random_access_range R, coo_sparse_vector_like T = std::ranges::range_value_t<R>> requires coo_sparse_vector_like<std::ranges::range_value_t<R>>
[[nodiscard]] bool compare(const Precision<underlying_type_t<typename T::ValueType>> precision, const R& args) {
    if (args.size() < 2) {
        throw InvalidSizeException("Cannot compare with less than 2 coo sparse vector arguments");
    }

    const std::size_t n = (*args.begin()).n();

    for (const T& v : args) {
        if (v.n() != n) {
            return false;
        }
    }

    std::vector<std::pair<decltype(std::begin(args[0].values())), decltype(std::end(args[0].values()))>> valuesIts(args.size());
    std::vector<std::pair<decltype(std::begin(args[0].indices())), decltype(std::end(args[0].indices()))>> indicesIts(args.size());

    for (std::size_t i = 0; i < args.size(); i++) {
        const auto values = args[i].values();
        const auto indices = args[i].indices();
        valuesIts[i] = {values.begin(), values.end()};
        indicesIts[i] = {indices.begin(), indices.end()};
    }

    for (;;) {
        const bool aValuesEnd = valuesIts[0].first == valuesIts[0].second;
        const bool aIndicesEnd = indicesIts[0].first == indicesIts[0].second;

        if (aValuesEnd != aIndicesEnd) {
            return false;
        }

        for (std::size_t i = 0; i < args.size(); i++) {
            if ((valuesIts[i].first == valuesIts[i].second) != aValuesEnd) {
                return false;
            }

            if ((indicesIts[i].first == indicesIts[i].second) != aIndicesEnd) {
                return false;
            }
        }

        if (aValuesEnd || aIndicesEnd) {
            return true;
        }

        auto valuesAccessor = std::views::iota(0u, args.size()) | std::views::transform([&](const std::size_t ii) -> T::ValueType {
            return *valuesIts[ii].first;
        });

        if (!compare(precision, valuesAccessor)) {
            return false;
        }

        auto indicesAccessor = std::views::iota(0u, args.size()) | std::views::transform([&](const std::size_t ii) -> std::size_t {
            return *indicesIts[ii].first;
        });

        if (!compare(indicesAccessor)) {
            return false;
        }

        for (std::size_t i = 0; i < args.size(); i++) {
            ++(valuesIts[i].first);
            ++(indicesIts[i].first);
        }
    }
}

template<coo_sparse_vector_like... ARGS> requires has_common_type<typename ARGS::ValueType...>
struct CooSparseVectorCompareExpr {
    std::tuple<const ARGS&...> args;

    Precision<underlying_type_t<std::common_type_t<typename ARGS::ValueType...>>> precision;

    explicit CooSparseVectorCompareExpr(const Precision<underlying_type_t<std::common_type_t<typename ARGS::ValueType...>>> precision, const ARGS&... args) : args(args...), precision(precision) {
    }

    [[nodiscard]] bool evaluate() const {
        return std::apply([this](const auto&... m) {
            return compare(precision, m...);
        }, this->args);
    }

    operator bool() const {
        return evaluate();
    }

    template<sparse_vector_like OTHER> requires has_common_type<typename ARGS::ValueType..., typename OTHER::ValueType>
    CooSparseVectorCompareExpr<ARGS..., OTHER> operator==(const OTHER& other) const {
        return std::apply([&](const auto&... m) {
            return CooSparseVectorCompareExpr<ARGS..., OTHER>(precision, m..., other);
        }, this->args);
    }

    CooSparseVectorCompareExpr<ARGS...>& operator+(const Precision<underlying_type_t<std::common_type_t<typename ARGS::ValueType...>>>& newPrecision) {
        precision.value = newPrecision.value;
        return *this;
    }
};

template<coo_sparse_vector_like T, coo_sparse_vector_like U> requires has_common_type<typename T::ValueType, typename U::ValueType>
CooSparseVectorCompareExpr<T, U> operator==(const T& a, const U& b) {
    return CooSparseVectorCompareExpr<T, U>(Precision(epsilon<underlying_type_t<std::common_type_t<typename T::ValueType, typename U::ValueType>>>()), a, b);
}

template<coo_sparse_vector_like T>
struct DynamicCooSparseVectorCompareExpr {
    std::vector<VectorExprStorage<T>> vector;

    Precision<underlying_type_t<typename T::ValueType>> precision = Precision(epsilon<underlying_type_t<typename T::ValueType>>());

    explicit DynamicCooSparseVectorCompareExpr(std::vector<VectorExprStorage<T>> v) : vector(std::move(v)) {}

    template<typename... Args> requires (std::same_as<std::remove_cvref_t<Args>, VectorExprStorage<T>> && ...)
    explicit DynamicCooSparseVectorCompareExpr(Args&&... args) : vector{std::forward<Args>(args)...} {}

    [[nodiscard]] bool evaluate() const {
        return compare(precision, vector);
    }

    operator bool() const {
        return evaluate();
    }

    DynamicCooSparseVectorCompareExpr<T>& add(VectorExprStorage<T> other) {
        vector.push_back(other);
        return *this;
    }

    DynamicCooSparseVectorCompareExpr<T>& add(const Precision<underlying_type_t<typename T::ValueType>>& newPrecision) {
        precision.value = newPrecision.value;
        return *this;
    }
};

#endif // MATHPP_IMPLEMENTATION_VECTOR_SPARSE_COO_OPERATORS_COMPARE_H
