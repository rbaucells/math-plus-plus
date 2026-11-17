#include <pybind11/pybind11.h>

#include "like.h"
#include "../../common/like.h"
#include "../common/like.h"

namespace py = pybind11;

py::class_<DokSparseVectorLikeBase, SparseVectorLikeBase> vector_sparse_dok_dok_sparse_vector_like_bindings(py::module_& m) {
    py::class_<DokSparseVectorLikeBase, SparseVectorLikeBase> dok_sparse_vector_like_base_py(m, "DokSparseVectorLike", "Any dicitonary of keys sparse vector. Dictionary must be sorted");

    dok_sparse_vector_like_base_py
        .def(py::init<>())
        .def("map", [](SparseVectorLikeBase&) -> py::object {
            PyErr_SetString(PyExc_NotImplementedError, "map function not implemented");
            throw py::error_already_set();
        }, "Returns map object");

    return dok_sparse_vector_like_base_py;
}
