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
[[nodiscard]] bool compare(const Precision<underlying_type_t<std::common_type_t<typename T::ValueType, typename ARGS::ValueType...>>> precision, const T& a, const U& b, const ARGS&... args) {
    if (!(a.n() == b.n() && ((b.n() == args.n()) && ...))) {
        return false;
    }

    if (!(a.nnz() == b.nnz() && ((b.nnz() == args.nnz()) && ...))) {
        return false;
    }

    const std::size_t nnz = a.nnz();

    const auto aValues = a.values();
    const auto aIndices = a.indices();

    const auto bValues = b.values();
    const auto bIndices = b.indices();

    const std::tuple values = std::tuple(args.values()...);
    const std::tuple indices = std::tuple(args.indices()...);

    return std::apply([&](const auto&... valuess) -> bool {
        return std::apply([&](const auto&... indicess) -> bool {
            for (std::size_t i = 0; i < nnz; i++) {
                if (!compare(precision, aValues[i], bValues[i], valuess...)) {
                    return false;
                }

                if (!compare(aIndices[i], bIndices[i], indicess...)) {
                    return false;
                }
            }

            return true;
        }, indices);
    }, values);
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
            return SparseVectorCompareExpr<ARGS..., OTHER>(precision, m..., other);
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
