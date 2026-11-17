#include <pybind11/pybind11.h>

#include "like.h"
#include "../../common/like.h"
#include "../common/like.h"

namespace py = pybind11;

py::class_<CooSparseVectorLikeBase, SparseVectorLikeBase> vector_sparse_coo_coo_sparse_vector_like_bindings(py::module_& m) {
    py::class_<CooSparseVectorLikeBase, SparseVectorLikeBase> coo_sparse_vector_like_base_py(m, "CooSparseVectorLike");

    coo_sparse_vector_like_base_py
        .def(py::init<>())
        .def("indices", [](CooSparseVectorLikeBase&) -> py::object {
            PyErr_SetString(PyExc_NotImplementedError, "indices function not implemented");
            throw py::error_already_set();
        }, "Returns sequence of indices of non-zero elements")
        .def("values", [](CooSparseVectorLikeBase&) -> py::object {
            PyErr_SetString(PyExc_NotImplementedError, "values function not implemented");
            throw py::error_already_set();
        }, "Returns sequence of values of non-zero elements");

    return coo_sparse_vector_like_base_py;
}
