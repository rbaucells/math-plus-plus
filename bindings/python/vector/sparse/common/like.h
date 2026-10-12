#ifndef MATHPY_VECTOR_SPARSE_COMMON_LIKE_H
#define MATHPY_VECTOR_SPARSE_COMMON_LIKE_H

#include <pybind11/pybind11.h>
#include <cstddef>

#include "../../common/like.h"

namespace py = pybind11;

struct SparseVectorLikeBase : VectorLikeBase {
    virtual ~SparseVectorLikeBase() = default;
};

template<scalar T>
struct SparseVectorLikePyWrapper : VectorLikePyWrapper<T> {
    using VectorLikePyWrapper<T>::VectorLikePyWrapper;

    [[nodiscard]] std::size_t nnz() const {
        return py::cast<std::size_t>(this->object.attr("nnz")());
    }
};

#endif // MATHPY_VECTOR_SPARSE_COMMON_LIKE_H
