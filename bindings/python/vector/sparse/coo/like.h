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
        py::handle handle;
        std::size_t i;

        CooSparseVectorLikeIndicesElementPyWrapper(py::handle object, std::size_t i) : handle(object), i(i) {}

        operator std::size_t() const {
            return py::cast<std::size_t>(handle.attr("indices")()[py::cast(i)]);
        }

        void operator=(const std::size_t v) {
            handle.attr("indices")()[py::cast(i)] = v;
        }
    };

    struct CooSparseVectorLikeValuesElementPyWrapper {
        py::handle handle;
        std::size_t i;

        CooSparseVectorLikeValuesElementPyWrapper(py::handle object, std::size_t i) : handle(object), i(i) {}

        operator T() const {
            return py::cast<T>(handle.attr("values")()[py::cast(i)]);
        }

        void operator=(const T v) {
            handle.attr("values")()[py::cast(i)] = v;
        }
    };

    [[nodiscard]] std::size_t nnz() const {
        return py::cast<std::size_t>(this->object.attr("nnz")());
    }

    [[nodiscard]] auto indices() const {
        return std::views::iota(0ul, nnz()) | std::views::transform([this](const std::size_t i) -> std::size_t {
            return py::cast<std::size_t>(this->object.attr("indices")()[py::cast(i)]);
        });
    }

    [[nodiscard]] auto indices() {
        return std::views::iota(0ul, nnz()) | std::views::transform([this](const std::size_t i) -> CooSparseVectorLikeIndicesElementPyWrapper {
            return CooSparseVectorLikeIndicesElementPyWrapper(this->object, i);
        });
    }

    [[nodiscard]] auto values() const {
        return std::views::iota(0ul, nnz()) | std::views::transform([this](const std::size_t i) -> T {
            return py::cast<std::size_t>(this->object.attr("values")()[py::cast(i)]);
        });
    }

    [[nodiscard]] auto values() {
        return std::views::iota(0ul, nnz()) | std::views::transform([this](const std::size_t i) -> CooSparseVectorLikeValuesElementPyWrapper {
            return CooSparseVectorLikeValuesElementPyWrapper(this->object, i);
        });
    }
};

static_assert(coo_sparse_vector_like<CooSparseVectorLikePyWrapper<float>>);

#endif // MATHPY_VECTOR_SPARSE_COO_LIKE_H
