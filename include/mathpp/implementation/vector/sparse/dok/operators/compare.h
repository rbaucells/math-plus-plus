#ifndef MATHPP_IMPLEMENTATION_VECTOR_SPARSE_DOK_OPERATORS_COMPARE_H
#define MATHPP_IMPLEMENTATION_VECTOR_SPARSE_DOK_OPERATORS_COMPARE_H

#include <type_traits>
#include <cstddef>
#include <tuple>
#include "../traits.h"
#include "mathpp/implementation/common/precision.h"
#include "mathpp/implementation/common/traits.h"
#include "mathpp/implementation/common/compare.h"
#include "mathpp/implementation/common/expressions.h"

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

template<std::ranges::random_access_range R, dok_sparse_vector_like T = std::ranges::range_value_t<R>> requires dok_sparse_vector_like<std::ranges::range_value_t<R>>
[[nodiscard]] bool compare(const Precision<underlying_type_t<typename T::ValueType>> precision, const R& args) {
    struct Storage {
        RangeStorage<decltype(std::declval<const T&>().map())> map;

        std::ranges::iterator_t<decltype(map)> mapIt;
        const std::ranges::sentinel_t<decltype(map)> mapEnd;

        explicit Storage(const T& arg) : map(arg.map()), mapIt(std::ranges::begin(map)), mapEnd(std::ranges::end(map)) {}
    };

    if (args.size() < 2) {
        throw InvalidSizeException("Cannot compare with less than 2 dok sparse vector arguments");
    }

    const std::size_t n = (*args.begin()).n();

    for (const T& v : args) {
        if (v.n() != n) {
            return false;
        }
    }

    std::vector<Storage> storage;
    storage.reserve(args.size());

    for (const auto& arg : args) {
        storage.emplace_back(arg);
    }

    for (;;) {
        const bool aEnd = storage[0].mapIt == storage[0].mapEnd;

        for (std::size_t i = 1; i < args.size(); i++) {
            if ((storage[i].mapIt == storage[i].mapEnd) != aEnd) {
                return false;
            }
        }

        if (aEnd) {
            return true;
        }

        auto valuesAccessor = storage | std::views::transform([](const Storage& c) -> T::ValueType {
            return std::get<1>(*c.mapIt);
        });

        if (!compare(precision, valuesAccessor)) {
            return false;
        }

        auto indicesAccessor = storage | std::views::transform([](Storage& c) -> std::size_t {
            const std::size_t i = std::get<0>(*c.mapIt);

            // doing this here cuz remove one loop of all arguments since this should be the last time we see this c anyway.
            ++c.mapIt;

            return i;
        });

        if (!compare(indicesAccessor)) {
            return false;
        }
    }
}

template<std::ranges::random_access_range R, dok_sparse_vector_like T = std::ranges::range_value_t<R>> requires dok_sparse_vector_like<std::ranges::range_value_t<R>>
[[nodiscard]] bool compare(const R& range) {
    return compare(Precision(epsilon<underlying_type_t<typename T::ValueType>>()), range);
}

template<dok_sparse_vector_like T>
struct DynamicDokSparseVectorCompareExpr {
    std::vector<VectorExprStorage<T>> vector;

    Precision<underlying_type_t<typename T::ValueType>> precision = Precision(epsilon<underlying_type_t<typename T::ValueType>>());

    explicit DynamicDokSparseVectorCompareExpr(std::vector<VectorExprStorage<T>> v) : vector(std::move(v)) {}

    template<typename... Args> requires (std::same_as<std::remove_cvref_t<Args>, VectorExprStorage<T>> && ...)
    explicit DynamicDokSparseVectorCompareExpr(Args&&... args) : vector{std::forward<Args>(args)...} {}

    [[nodiscard]] bool evaluate() const {
        return compare(precision, vector);
    }

    operator bool() const {
        return evaluate();
    }

    DynamicDokSparseVectorCompareExpr<T>& add(VectorExprStorage<T> other) {
        vector.push_back(other);
        return *this;
    }

    DynamicDokSparseVectorCompareExpr<T>& add(const Precision<underlying_type_t<typename T::ValueType>>& newPrecision) {
        precision.value = newPrecision.value;
        return *this;
    }
};

#endif // MATHPP_IMPLEMENTATION_VECTOR_SPARSE_DOK_OPERATORS_COMPARE_H
