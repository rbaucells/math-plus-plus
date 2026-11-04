#ifndef MATHPY_VECTOR_SPARSE_COMMON_LIKE_H
#define MATHPY_VECTOR_SPARSE_COMMON_LIKE_H

#include <pybind11/pybind11.h>
#include <cstddef>

#include "../../common/like.h"
#include "mathpp/implementation/common/traits.h"
#include "mathpp/implementation/vector/sparse/common/traits.h"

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

static_assert(sparse_vector_like<SparseVectorLikePyWrapper<float>>);

#endif // MATHPY_VECTOR_SPARSE_COMMON_LIKE_H
