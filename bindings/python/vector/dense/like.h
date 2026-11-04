#ifndef MATHPY_VECTOR_DENSE_LIKE_H
#define MATHPY_VECTOR_DENSE_LIKE_H

#include <pybind11/pybind11.h>
#include <cstddef>

#include "../common/like.h"
#include "mathpp/implementation/common/traits.h"
#include "mathpp/implementation/vector/dense/traits.h"

namespace py = pybind11;

struct DenseVectorLikeBase : VectorLikeBase {
    virtual ~DenseVectorLikeBase() = default;
};

template<scalar T>
struct DenseVectorLikeElementPyWrapper {
    DenseVectorLikeElementPyWrapper(const py::handle handle, const std::size_t i) : handle(handle), i(i) {}

    DenseVectorLikeElementPyWrapper<T>& operator=(const T v) {
        handle.attr("__setitem__")(i, v);
        return *this;
    }

    operator T() const {
        return py::cast<T>(handle.attr("__getitem__")(i));
    }

private:
    py::handle handle;
    const std::size_t i;
};

template<scalar T>
struct DenseVectorLikePyWrapper final : VectorLikePyWrapper<T> {
    using VectorLikePyWrapper<T>::VectorLikePyWrapper;

    [[nodiscard]] T operator[](const std::size_t i) const {
        return py::cast<T>(this->object.attr("__getitem__")(i));
    }

    [[nodiscard]] DenseVectorLikeElementPyWrapper<T> operator[](const std::size_t i) {
        return DenseVectorLikeElementPyWrapper<T>(this->object, i);
    }
};

static_assert(dense_vector_like<DenseVectorLikePyWrapper<float>>);

#endif // MATHPY_VECTOR_DENSE_LIKE_H
