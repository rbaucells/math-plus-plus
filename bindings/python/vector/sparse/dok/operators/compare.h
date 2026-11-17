#ifndef MATHPY_VECTOR_SPARSE_DOK_OPERATORS_COMPARE_H
#define MATHPY_VECTOR_SPARSE_DOK_OPERATORS_COMPARE_H

#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>
#include <cstddef>
#include <ranges>
#include <variant>
#include <string>
#include <type_traits>

#include "../../common/like.h"
#include "../like.h"

#include "mathpp/implementation/common/precision.h"
#include "mathpp/implementation/common/traits.h"
#include "mathpp/implementation/vector/sparse/dok/operators/compare.h"

namespace py = pybind11;

template<typename T>
bool vector_sparse_dok_operators_compare(const std::size_t size, const Precision<underlying_type_t<T>> precision, const py::sequence sequence) {
    auto wrapper = std::views::iota(0u, size) | std::views::transform([&](const std::size_t i) -> DokSparseVectorLikePyWrapper<T> {
        return DokSparseVectorLikePyWrapper<T>(sequence[i]);
    });

    return compare(precision, wrapper);
}

template<typename T>
bool vector_sparse_dok_operators_compare(const std::size_t size, const Precision<underlying_type_t<T>> precision, const py::array array) {
    auto wrapper = std::views::iota(0u, size) | std::views::transform([&](const std::size_t i) -> DokSparseVectorLikePyWrapper<T> {
        return DokSparseVectorLikePyWrapper<T>(array[py::cast(i)]);
    });

    return compare(precision, wrapper);
}

#endif // MATHPY_VECTOR_SPARSE_DOK_OPERATORS_COMPARE_H
