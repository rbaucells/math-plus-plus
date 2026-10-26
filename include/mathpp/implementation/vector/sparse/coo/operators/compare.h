#ifndef MATHPP_IMPLEMENTATION_VECTOR_SPARSE_COO_OPERATORS_COMPARE_H
#define MATHPP_IMPLEMENTATION_VECTOR_SPARSE_COO_OPERATORS_COMPARE_H

#include <type_traits>
#include <cstddef>
#include <tuple>
#include "../traits.h"
#include "mathpp/implementation/common/precision.h"
#include "mathpp/implementation/common/compare.h"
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

#endif // MATHPP_IMPLEMENTATION_VECTOR_SPARSE_COO_OPERATORS_COMPARE_H
