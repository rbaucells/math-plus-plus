#ifndef MATHPP_IMPLEMENTATION_VECTOR_SPARSE_DOK_OPERATORS_COMPARE_H
#define MATHPP_IMPLEMENTATION_VECTOR_SPARSE_DOK_OPERATORS_COMPARE_H

#include <type_traits>
#include <cstddef>
#include <tuple>
#include "../traits.h"
#include "mathpp/implementation/common/precision.h"
#include "mathpp/implementation/common/traits.h"
#include "mathpp/implementation/common/compare.h"

template<dok_sparse_vector_like T, dok_sparse_vector_like U, dok_sparse_vector_like... ARGS> requires has_common_type<typename T::ValueType, typename U::ValueType, typename ARGS::ValueType...>
[[nodiscard]] bool compare(const T& a, const U& b, const ARGS&... args) {
    return compare(Precision(epsilon<underlying_type_t<std::common_type_t<typename T::ValueType, typename U::ValueType, typename ARGS::ValueType...>>>()), a, b, args...);
}

template<dok_sparse_vector_like T, dok_sparse_vector_like U, dok_sparse_vector_like... ARGS> requires has_common_type<typename T::ValueType, typename U::ValueType, typename ARGS::ValueType...>
[[nodiscard]] bool compare(const Precision<underlying_type_t<std::common_type_t<typename T::ValueType, typename U::ValueType, typename ARGS::ValueType...>>> precision, const T& a, const U& b, const ARGS&... args) {
    if (!(a.n() == b.n() && ((b.n() == args.n()) && ...))) {
        return false;
    }

    return [&](const auto& aMap, const auto& bMap, const auto&... mapss) -> bool {
        return [&](auto aIts, auto bIts, auto... argIts) -> bool {
            for (;;(++(aIts.first), ++(bIts.first), (++(argIts.first), ...))) {
                const bool aEnd = aIts.first == aIts.second;
                const bool bEnd = bIts.first == bIts.second;

                if (aEnd != bEnd || ((bEnd != (argIts.first == argIts.second)) || ...)) {
                    return false;
                }

                if (aEnd) {
                    return true;
                }

                if (!compare(precision, (*(aIts.first)).second, (*(bIts.first)).second, ((*(argIts.first)).second)...)) {
                    return false;
                }

                if (!compare((*(aIts.first)).first, (*(bIts.first)).first, ((*(argIts.first)).first)...)) {
                    return false;
                }
            }
        }(std::pair(aMap.begin(), aMap.end()), std::pair(bMap.begin(), bMap.end()), (std::pair(mapss.begin(), mapss.end()))...);
    }(a.map(), b.map(), args.map()...);
}

template<dok_sparse_vector_like... ARGS> requires has_common_type<typename ARGS::ValueType...>
struct DokSparseVectorCompareExpr {
    std::tuple<const ARGS&...> args;

    Precision<underlying_type_t<std::common_type_t<typename ARGS::ValueType...>>> precision;

    explicit DokSparseVectorCompareExpr(const Precision<underlying_type_t<std::common_type_t<typename ARGS::ValueType...>>> precision, const ARGS&... args) : args(args...), precision(precision) {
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
    DokSparseVectorCompareExpr<ARGS..., OTHER> operator==(const OTHER& other) const {
        return std::apply([&](const auto&... m) {
            return DokSparseVectorCompareExpr<ARGS..., OTHER>(precision, m..., other);
        }, this->args);
    }

    DokSparseVectorCompareExpr<ARGS...>& operator+(const Precision<underlying_type_t<std::common_type_t<typename ARGS::ValueType...>>>& newPrecision) {
        precision.value = newPrecision.value;
        return *this;
    }
};

template<dok_sparse_vector_like T, dok_sparse_vector_like U> requires has_common_type<typename T::ValueType, typename U::ValueType>
DokSparseVectorCompareExpr<T, U> operator==(const T& a, const U& b) {
    return DokSparseVectorCompareExpr<T, U>(Precision(epsilon<underlying_type_t<std::common_type_t<typename T::ValueType, typename U::ValueType>>>()), a, b);
}

#endif // MATHPP_IMPLEMENTATION_VECTOR_SPARSE_DOK_OPERATORS_COMPARE_H
