#include "compare.h"
#include "mathpp/implementation/vector/sparse/coo/operators/compare.h"

#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>
#include <pybind11/complex.h>
#include <complex>
#include <variant>
#include <memory>
#include <utility>
#include <type_traits>
#include <string>
#include <format>

#include "mathpp/implementation/common/traits.h"
#include "mathpp/implementation/vector/sparse/coo/operators/compare.h"

#include "../like.h"
#include "../vector.h"
#include "../../../../main.h"
#include "../../../../common/precision.h"

namespace py = pybind11;

// DynamicCooSparseVectorCompareExpr of any type of CooSparseVectorLikePyWrapper
using Py_CooSparseVectorCompareExpr = std::variant<DynamicCooSparseVectorCompareExpr<CooSparseVectorLikePyWrapper<uint8_t>>, DynamicCooSparseVectorCompareExpr<CooSparseVectorLikePyWrapper<uint16_t>>, DynamicCooSparseVectorCompareExpr<CooSparseVectorLikePyWrapper<uint32_t>>, DynamicCooSparseVectorCompareExpr<CooSparseVectorLikePyWrapper<uint64_t>>, DynamicCooSparseVectorCompareExpr<CooSparseVectorLikePyWrapper<int8_t>>, DynamicCooSparseVectorCompareExpr<CooSparseVectorLikePyWrapper<int16_t>>, DynamicCooSparseVectorCompareExpr<CooSparseVectorLikePyWrapper<int32_t>>, DynamicCooSparseVectorCompareExpr<CooSparseVectorLikePyWrapper<int64_t>>, DynamicCooSparseVectorCompareExpr<CooSparseVectorLikePyWrapper<float>>, DynamicCooSparseVectorCompareExpr<CooSparseVectorLikePyWrapper<double>>, DynamicCooSparseVectorCompareExpr<CooSparseVectorLikePyWrapper<std::complex<float>>>, DynamicCooSparseVectorCompareExpr<CooSparseVectorLikePyWrapper<std::complex<double>>>>;

void vector_sparse_coo_operators_compare_bindings(py::module_& m, py::class_<CooSparseVectorLikeBase, SparseVectorLikeBase> coo_sparse_vector_like_base_py) {
    py::class_<Py_CooSparseVectorCompareExpr>(m, "CooSparseVectorCompareExpr", "Lazily evaluated expression for comparison between CooSparseVectorLike objects")
        .def("evaluate", [](Py_CooSparseVectorCompareExpr& self) -> bool {
            return std::visit([]<typename T>(const DynamicCooSparseVectorCompareExpr<T>& expr) -> bool {
                return expr.evaluate();
            }, self);
        }, "Evaluates the compare expression to be true or false")
        .def("__or__", [](Py_CooSparseVectorCompareExpr& self, const py::type type) -> bool {
            if (!type.is(py::module_::import("builtins").attr("bool"))) {
                throw py::type_error(std::format("CooSparseVectorCompareExpr cannot evaluate as a '{}', must evaluate to bool", py::cast<std::string>(py::str(type))));
            }

            return std::visit([]<typename T>(const DynamicCooSparseVectorCompareExpr<T>& expr) -> bool {
                return expr;
            }, self);
        }, py::arg("type"), "Evaluates the compare expression to be true or false. 'type' must be 'bool'")
        .def("__eq__", [](Py_CooSparseVectorCompareExpr& self, const PyCooSparseVectorLike other) -> Py_CooSparseVectorCompareExpr& {
            if (!py::isinstance<CooSparseVectorLikeBase>(other)) {
                throw py::type_error(std::format("Cannot compare with CooSparseVectorCompareExpr. Got '{}' expected CooSparseVectorLike", py::cast<std::string>(py::str(other))));
            }

            std::visit([&]<typename T>(DynamicCooSparseVectorCompareExpr<T>& expr) -> void {
                expr.add(CooSparseVectorLikePyWrapper<typename T::ValueType>(other));
            }, self);

            return self;
        }, py::arg("other"), "Compares CooSparseVectorLike 'other' with expression. (appends it to the expression)")
        .def("__add__", [](Py_CooSparseVectorCompareExpr& self, const Py_Precision precision) -> Py_CooSparseVectorCompareExpr& {
            std::visit([&]<typename T>(DynamicCooSparseVectorCompareExpr<T>& expr) -> void {
                std::visit([&]<typename U>(const Precision<U>& p) -> void {
                    if constexpr (lossless_convertible<U, underlying_type_t<typename T::ValueType>>) {
                        expr.add(p);
                    }
                    else {
                        throw py::type_error(std::format("Cannot set precision on CooSparseVectorCompareExpr. 'precision' dtype '{}' cannot convert to expression dtype '{}'", py::cast<std::string>(py::str(py::dtype::of<U>())), py::cast<std::string>(py::str(py::dtype::of<typename T::ValueType>()))));
                    }
                }, precision);
            }, self);

            return self;
        }, py::arg("precision"), "Sets the precision for the comparison to use when evaluated");

    coo_sparse_vector_like_base_py.def("__eq__", [](const py::object self, const PyCooSparseVectorLike other) -> Py_CooSparseVectorCompareExpr {
        if (!py::isinstance<CooSparseVectorLikeBase>(other)) {
            throw py::type_error(std::format("Cannot compare with CooSparseVectorLike. Got '{}' expected CooSparseVectorLike", py::cast<std::string>(py::str(other))));
        }

        const py::dtype selfDt = get_dtype(self);
        const py::dtype otherDt = get_dtype(other);

        return dispatch_dt(selfDt, [&]<typename T>() -> Py_CooSparseVectorCompareExpr {
            return dispatch_dt(otherDt, [&]<typename U>() -> Py_CooSparseVectorCompareExpr {
                if constexpr (has_common_type<T, U>) {
                    return Py_CooSparseVectorCompareExpr(std::in_place_type<DynamicCooSparseVectorCompareExpr<CooSparseVectorLikePyWrapper<std::common_type_t<T, U>>>>, CooSparseVectorLikePyWrapper<std::common_type_t<T, U>>(self), CooSparseVectorLikePyWrapper<std::common_type_t<T, U>>(other));
                }
                else {
                    throw py::type_error(std::format("Cannot compare with CooSparseVectorLike. 'other' CooSparseVectorLike dtype '{}' cannot convert to vector dtype '{}'", py::cast<std::string>(py::str(otherDt)), py::cast<std::string>(py::str(selfDt))));
                }
            });
        });
    });
}
