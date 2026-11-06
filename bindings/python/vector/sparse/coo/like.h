#ifndef MATHPY_VECTOR_SPARSE_COO_LIKE_H
#define MATHPY_VECTOR_SPARSE_COO_LIKE_H

#include <pybind11/pybind11.h>
#include <cstddef>
#include <ranges>

#include "../common/like.h"
#include "mathpp/implementation/common/traits.h"
#include "mathpp/implementation/vector/sparse/coo/traits.h"


namespace py = pybind11;

struct CooSparseVectorLikeBase : SparseVectorLikeBase {
    virtual ~CooSparseVectorLikeBase() = default;
};

template<scalar T>
struct CooSparseVectorLikePyWrapper : SparseVectorLikePyWrapper<T> {
    using SparseVectorLikePyWrapper<T>::SparseVectorLikePyWrapper;

    struct CooSparseVectorLikeIndicesElementPyWrapper {
        CooSparseVectorLikeIndicesElementPyWrapper(const py::handle indices, const std::size_t i) : indices_(indices), i_(i) {}

        operator std::size_t() const {
            return py::cast<std::size_t>(indices_.attr("__getitem__")(i_));
        }

        CooSparseVectorLikeIndicesElementPyWrapper& operator=(const std::size_t v) {
            indices_.attr("__setitem__")(i_, v);
            return *this;
        }

    private:
        py::handle indices_;
        const std::size_t i_;
    };

    struct CooSparseVectorLikeValuesElementPyWrapper {
        CooSparseVectorLikeValuesElementPyWrapper(const py::handle values, const std::size_t i) : values_(values), i_(i) {}

        operator T() const {
            return py::cast<T>(values_.attr("__getitem__")(i_));
        }

        CooSparseVectorLikeValuesElementPyWrapper& operator=(const T v) {
            values_.attr("__setitem__")(i_, v);
            return *this;
        }

    private:
        py::handle values_;
        const std::size_t i_;
    };

    [[nodiscard]] std::size_t nnz() const {
        return py::cast<std::size_t>(this->object.attr("nnz")());
    }

    [[nodiscard]] auto indices() const {
        return std::views::iota(0ul, nnz()) | std::views::transform([this](const std::size_t i) -> std::size_t {
            return py::cast<std::size_t>(this->object.attr("indices")().attr("__getitem__")(i));
        });
    }

    [[nodiscard]] auto indices() {
        return std::views::iota(0ul, nnz()) | std::views::transform([this](const std::size_t i) -> CooSparseVectorLikeIndicesElementPyWrapper {
            return CooSparseVectorLikeIndicesElementPyWrapper(this->object.attr("indices")(), i);
        });
    }

    [[nodiscard]] auto values() const {
        return std::views::iota(0ul, nnz()) | std::views::transform([this](const std::size_t i) -> T {
            return py::cast<T>(this->object.attr("values")().attr("__getitem__")(i));
        });
    }

    [[nodiscard]] auto values() {
        return std::views::iota(0ul, nnz()) | std::views::transform([this](const std::size_t i) -> CooSparseVectorLikeValuesElementPyWrapper {
            return CooSparseVectorLikeValuesElementPyWrapper(this->object.attr("values")(), i);
        });
    }
};

static_assert(coo_sparse_vector_like<CooSparseVectorLikePyWrapper<float>>);

#endif // MATHPY_VECTOR_SPARSE_COO_LIKE_H
