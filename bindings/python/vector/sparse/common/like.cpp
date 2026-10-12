#include <pybind11/pybind11.h>
#include <cstddef>

#include "like.h"
#include "../../common/like.h"

#include "../../../main.h"

namespace py = pybind11;

py::class_<SparseVectorLikeBase, VectorLikeBase> vector_sparse_common_sparse_vector_like_bindings(py::module_& m) {
    py::class_<SparseVectorLikeBase, VectorLikeBase> sparse_vector_like_base_py(m, "SparseVectorLike");

    sparse_vector_like_base_py
        .def(py::init<>())
        .def("nnz", [](VectorLikeBase&) -> std::size_t {
            PyErr_SetString(PyExc_NotImplementedError, "nnz function not implemented");
            throw py::error_already_set();
        }, "Returns the number of non zero elements in the vector");

    return sparse_vector_like_base_py;
}
