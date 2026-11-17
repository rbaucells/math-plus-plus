#include "compare.h"
#include "mathpp/implementation/vector/sparse/dok/operators/compare.h"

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
#include "mathpp/implementation/vector/sparse/dok/operators/compare.h"

#include "../like.h"
#include "../vector.h"
#include "../../../../main.h"
#include "../../../../common/precision.h"

namespace py = pybind11;

// DynamicDokSparseVectorCompareExpr of any type of DokSparseVectorLikePyWrapper
using Py_DokSparseVectorCompareExpr = std::variant<DynamicDokSparseVectorCompareExpr<DokSparseVectorLikePyWrapper<uint8_t>>, DynamicDokSparseVectorCompareExpr<DokSparseVectorLikePyWrapper<uint16_t>>, DynamicDokSparseVectorCompareExpr<DokSparseVectorLikePyWrapper<uint32_t>>, DynamicDokSparseVectorCompareExpr<DokSparseVectorLikePyWrapper<uint64_t>>, DynamicDokSparseVectorCompareExpr<DokSparseVectorLikePyWrapper<int8_t>>, DynamicDokSparseVectorCompareExpr<DokSparseVectorLikePyWrapper<int16_t>>, DynamicDokSparseVectorCompareExpr<DokSparseVectorLikePyWrapper<int32_t>>, DynamicDokSparseVectorCompareExpr<DokSparseVectorLikePyWrapper<int64_t>>, DynamicDokSparseVectorCompareExpr<DokSparseVectorLikePyWrapper<float>>, DynamicDokSparseVectorCompareExpr<DokSparseVectorLikePyWrapper<double>>, DynamicDokSparseVectorCompareExpr<DokSparseVectorLikePyWrapper<std::complex<float>>>, DynamicDokSparseVectorCompareExpr<DokSparseVectorLikePyWrapper<std::complex<double>>>>;

void vector_sparse_dok_operators_compare_bindings(py::module_& m, py::class_<DokSparseVectorLikeBase, SparseVectorLikeBase> dok_sparse_vector_like_base_py) {
    py::class_<Py_DokSparseVectorCompareExpr>(m, "DokSparseVectorCompareExpr", "Lazily evaluated expression for comparison between DokSparseVectorLike objects")
        .def("evaluate", [](Py_DokSparseVectorCompareExpr& self) -> bool {
            return std::visit([]<typename T>(const DynamicDokSparseVectorCompareExpr<T>& expr) -> bool {
                return expr.evaluate();
            }, self);
        }, "Evaluates the compare expression to be true or false")
        .def("__or__", [](Py_DokSparseVectorCompareExpr& self, const py::type type) -> bool {
            if (!type.is(py::module_::import("builtins").attr("bool"))) {
                throw py::type_error(std::format("DokSparseVectorCompareExpr cannot evaluate as a '{}', must evaluate to bool", py::cast<std::string>(py::str(type))));
            }

            return std::visit([]<typename T>(const DynamicDokSparseVectorCompareExpr<T>& expr) -> bool {
                return expr;
            }, self);
        }, py::arg("type"), "Evaluates the compare expression to be true or false. 'type' must be 'bool'")
        .def("__eq__", [](Py_DokSparseVectorCompareExpr& self, const PyDokSparseVectorLike other) -> Py_DokSparseVectorCompareExpr& {
            if (!py::isinstance<DokSparseVectorLikeBase>(other)) {
                throw py::type_error(std::format("Cannot compare with DokSparseVectorCompareExpr. Got '{}' expected DokSparseVectorLike", py::cast<std::string>(py::str(other))));
            }

            std::visit([&]<typename T>(DynamicDokSparseVectorCompareExpr<T>& expr) -> void {
                expr.add(DokSparseVectorLikePyWrapper<typename T::ValueType>(other));
            }, self);

            return self;
        }, py::arg("other"), "Compares DokSparseVectorLike 'other' with expression. (appends it to the expression)")
        .def("__add__", [](Py_DokSparseVectorCompareExpr& self, const Py_Precision precision) -> Py_DokSparseVectorCompareExpr& {
            std::visit([&]<typename T>(DynamicDokSparseVectorCompareExpr<T>& expr) -> void {
                std::visit([&]<typename U>(const Precision<U>& p) -> void {
                    if constexpr (lossless_convertible<U, underlying_type_t<typename T::ValueType>>) {
                        expr.add(p);
                    }
                    else {
                        throw py::type_error(std::format("Cannot set precision on DokSparseVectorCompareExpr. 'precision' dtype '{}' cannot convert to expression dtype '{}'", py::cast<std::string>(py::str(py::dtype::of<U>())), py::cast<std::string>(py::str(py::dtype::of<typename T::ValueType>()))));
                    }
                }, precision);
            }, self);

            return self;
        }, py::arg("precision"), "Sets the precision for the comparison to use when evaluated");

    dok_sparse_vector_like_base_py.def("__eq__", [](const py::object self, const PyDokSparseVectorLike other) -> Py_DokSparseVectorCompareExpr {
        if (!py::isinstance<DokSparseVectorLikeBase>(other)) {
            throw py::type_error(std::format("Cannot compare with DokSparseVectorLike. Got '{}' expected DokSparseVectorLike", py::cast<std::string>(py::str(other))));
        }

        const py::dtype selfDt = get_dtype(self);
        const py::dtype otherDt = get_dtype(other);

        return dispatch_dt(selfDt, [&]<typename T>() -> Py_DokSparseVectorCompareExpr {
            return dispatch_dt(otherDt, [&]<typename U>() -> Py_DokSparseVectorCompareExpr {
                if constexpr (has_common_type<T, U>) {
                    return Py_DokSparseVectorCompareExpr(std::in_place_type<DynamicDokSparseVectorCompareExpr<DokSparseVectorLikePyWrapper<std::common_type_t<T, U>>>>, DokSparseVectorLikePyWrapper<std::common_type_t<T, U>>(self), DokSparseVectorLikePyWrapper<std::common_type_t<T, U>>(other));
                }
                else {
                    throw py::type_error(std::format("Cannot compare with DokSparseVectorLike. 'other' DokSparseVectorLike dtype '{}' cannot convert to vector dtype '{}'", py::cast<std::string>(py::str(otherDt)), py::cast<std::string>(py::str(selfDt))));
                }
            });
        });
    });
}
