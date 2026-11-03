#include <pybind11/pybind11.h>
#include "main.h"

#include "like.h"
#include "../common/like.h"

namespace py = pybind11;

py::class_<CooSparseVectorLikeBase, SparseVectorLikeBase> vector_sparse_coo_coo_sparse_vector_like_bindings(py::module_& m);
void coo_sparse_vector_bindings(py::module_& m);
void coo_sparse_vector_view_bindings(py::module_& m);

void vector_sparse_coo_bindings(py::module_& m) {
    py::class_<CooSparseVectorLikeBase, SparseVectorLikeBase> coo_sparse_vector_like_base_py = vector_sparse_coo_coo_sparse_vector_like_bindings(m);
    coo_sparse_vector_bindings(m);
    coo_sparse_vector_view_bindings(m);
}
