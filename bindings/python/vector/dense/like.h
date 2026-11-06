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
struct DenseVectorLikePyWrapper final : VectorLikePyWrapper<T> {
    using VectorLikePyWrapper<T>::VectorLikePyWrapper;

    struct DenseVectorLikeElementPyWrapper {
        DenseVectorLikeElementPyWrapper(const py::handle handle, const std::size_t i) : vector_(handle), i_(i) {}

        operator T() const {
            return py::cast<T>(vector_.attr("__getitem__")(i_));
        }

        DenseVectorLikeElementPyWrapper& operator=(const T v) {
            vector_.attr("__setitem__")(i_, v);
            return *this;
        }

    private:
        py::handle vector_;
        const std::size_t i_;
    };

    [[nodiscard]] T operator[](const std::size_t i) const {
        return py::cast<T>(this->object.attr("__getitem__")(i));
    }

    [[nodiscard]] DenseVectorLikeElementPyWrapper operator[](const std::size_t i) {
        return DenseVectorLikeElementPyWrapper(this->object, i);
    }
};

static_assert(dense_vector_like<DenseVectorLikePyWrapper<float>>);

#endif // MATHPY_VECTOR_DENSE_LIKE_H
