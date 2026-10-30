#ifndef MATHPY_VECTOR_SPARSE_COO_OPERATORS_MAIN_H
#define MATHPY_VECTOR_SPARSE_COO_OPERATORS_MAIN_H

#include <pybind11/pybind11.h>

#include "../like.h"
#include "../../common/like.h"

namespace py = pybind11;

void vector_sparse_coo_operators_bindings(py::module_& m, py::class_<CooSparseVectorLikeBase, SparseVectorLikeBase> coo_sparse_vector_like_base_py);

#endif // MATHPY_VECTOR_SPARSE_COO_OPERATORS_MAIN_H
