#include <pybind11/pybind11.h>
#include "main.h"

#include "like.h"
#include "../common/like.h"

namespace py = pybind11;

py::class_<DokSparseVectorLikeBase, SparseVectorLikeBase> vector_sparse_dok_dok_sparse_vector_like_bindings(py::module_& m);
void dok_sparse_vector_bindings(py::module_& m);
void dok_sparse_vector_view_bindings(py::module_& m);

void vector_sparse_dok_bindings(py::module_& m) {
    py::class_<DokSparseVectorLikeBase, SparseVectorLikeBase> dok_sparse_vector_like_base_py = vector_sparse_dok_dok_sparse_vector_like_bindings(m);
    dok_sparse_vector_bindings(m);
    dok_sparse_vector_view_bindings(m);
}
