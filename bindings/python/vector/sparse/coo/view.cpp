#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>
#include <pybind11/complex.h>
#include <pybind11/stl.h>
#include <memory>
#include <variant>
#include <ranges>
#include <cstddef>
#include <format>
#include <utility>

#include "like.h"
#include "view.h"
#include "vector.h"

#include "../../../main.h"

DEFINE_CLEAN_OBJECT_CASTER(PyCooSparseVector, "CooSparseVector")

void coo_sparse_vector_view_bindings(py::module_& m) {
    py::class_<Py_CooSparseVectorView, CooSparseVectorLikeBase> coo_sparse_vector_like_view_base_py(m, "CooSparseVectorView");

    coo_sparse_vector_like_view_base_py
        .def(py::init([](const PyCooSparseVector& owner, const std::size_t n, const std::size_t offset) -> Py_CooSparseVectorView {
            return std::visit([&]<typename T>(const CooSparseVector<T>& vec) -> Py_CooSparseVectorView {
                return Py_CooSparseVectorView(owner, std::in_place_type<std::shared_ptr<const CooSparseVectorView<T>>>, std::make_shared<CooSparseVectorView<T>>(vec, n, offset));
            }, py::cast<const Py_CooSparseVector&>(owner));
        }), py::arg("owner"), py::arg("n"), py::arg("offset"), py::keep_alive<1, 2>(), "Constructs a CooSparseVectorView on another CooSparseVector with a specified 'n' size with an 'offset' relative to the CooSparseVector parent")
        .def("dtype", [](Py_CooSparseVectorView& self) -> py::dtype {
            return std::visit([]<typename T>(const std::shared_ptr<const CooSparseVectorView<T>>& v) -> py::dtype {
                return py::dtype::of<T>();
            }, self);
        }, "Returns the dtype that represents the view's elements")
        .def("is_complex", [](Py_CooSparseVectorView& self) -> bool {
            return std::visit([]<typename T>(const std::shared_ptr<const CooSparseVectorView<T>>& v) -> bool {
                return CooSparseVectorView<T>::isComplex;
            }, self);
        }, "Returns whether the view's elements are complex or real")
        .def("n", [](Py_CooSparseVectorView& self) -> std::size_t {
            return std::visit([]<typename T>(const std::shared_ptr<const CooSparseVectorView<T>>& v) -> std::size_t {
                return v->n();
            }, self);
        }, "Returns the number of elements in the view")
        .def("nnz", [](Py_CooSparseVectorView& self) -> std::size_t {
            return std::visit([]<typename T>(const std::shared_ptr<const CooSparseVectorView<T>>& v) -> std::size_t {
                return v->nnz();
            }, self);
        }, "Returns the number of non-zero elements in the view")
        .def("offset", [](Py_CooSparseVectorView& self) -> std::size_t {
            return std::visit([]<typename T>(const std::shared_ptr<const CooSparseVectorView<T>>& v) -> std::size_t {
                return v->offset();
            }, self);
        }, "Returns the number of elements the view is offset from its parent")
        .def("get", [](Py_CooSparseVectorView& self, const std::size_t i) -> AnyNumber {
            return std::visit([&]<typename T>(const std::shared_ptr<const CooSparseVectorView<T>>& v) -> AnyNumber {
                return py::cast(v->get(i));
            }, self);
        }, py::arg("i"), "Returns the element at index 'i' of the view")
        .def("set", [](Py_CooSparseVectorView&, const std::size_t, AnyNumber) -> void {
            throw py::type_error("Cannot set on dense vector view");
        }, py::arg("i"), py::arg("v"), "Sets the view's element at index 'i' to 'v'")
        .def("owner", [](Py_CooSparseVectorView& self) -> PyCooSparseVector {
            return self.owner;
        });

    using Py_CooSparseVectorViewIndicesVariant = std::variant<decltype(std::declval<const CooSparseVectorView<int8_t>>().indices()), decltype(std::declval<const CooSparseVectorView<uint8_t>>().indices()), decltype(std::declval<const CooSparseVectorView<int16_t>>().indices()), decltype(std::declval<const CooSparseVectorView<uint16_t>>().indices()), decltype(std::declval<const CooSparseVectorView<int32_t>>().indices()), decltype(std::declval<const CooSparseVectorView<uint32_t>>().indices()), decltype(std::declval<const CooSparseVectorView<int64_t>>().indices()), decltype(std::declval<const CooSparseVectorView<uint64_t>>().indices()), decltype(std::declval<const CooSparseVectorView<float>>().indices()), decltype(std::declval<const CooSparseVectorView<double>>().indices()), decltype(std::declval<const CooSparseVectorView<std::complex<float>>>().indices()), decltype(std::declval<const CooSparseVectorView<std::complex<double>>>().indices())>;

    struct Py_CooSparseVectorViewIndices : Py_CooSparseVectorViewIndicesVariant {
        using Py_CooSparseVectorViewIndicesVariant::Py_CooSparseVectorViewIndicesVariant;
    };

    py::class_<Py_CooSparseVectorViewIndices>(coo_sparse_vector_like_view_base_py, "IndicesContainer")
        .def("__iter__", [](Py_CooSparseVectorViewIndices& self) -> py::typing::Iterator<std::size_t> {
            return std::visit([](auto& container) -> py::typing::Iterator<std::size_t> {
                return py::make_iterator(container.begin(), container.end());
            }, self);
        })
        .def("__len__", [](Py_CooSparseVectorViewIndices& self) -> std::size_t {
            return std::visit([](const auto& container) -> std::size_t {
                return container.size();
            }, self);
        })
        .def("size", [](Py_CooSparseVectorViewIndices& self) -> std::size_t {
            return std::visit([](const auto& container) -> std::size_t {
                return container.size();
            }, self);
        })
        .def("__getitem__", [](Py_CooSparseVectorViewIndices& self, const std::size_t i) -> std::size_t {
            return std::visit([i](const auto& container) -> std::size_t {
                return container[i];
            }, self);
        }, py::arg("i"))
        .def("__setitem__", [](Py_CooSparseVectorViewIndices&, const std::size_t, const std::size_t) -> void {
            throw py::type_error("Cannot edit owner indices through view");
        }, py::arg("i"), py::arg("v"))
        .def("__bool__", [](Py_CooSparseVectorViewIndices& self) -> bool {
            return std::visit([](const auto& container) -> bool {
                return container.empty();
            }, self);
        })
        .def("empty", [](Py_CooSparseVectorViewIndices& self) -> bool {
            return std::visit([](const auto& container) -> bool {
                return container.empty();
            }, self);
        })
        .def("__reversed__", [](Py_CooSparseVectorViewIndices& self) -> py::typing::Iterator<std::size_t> {
            return std::visit([](auto& container) -> py::typing::Iterator<std::size_t> {
                return py::make_iterator(std::make_reverse_iterator(container.end()), std::make_reverse_iterator(container.begin()));
            }, self);
        });
    
    using Py_CooSparseVectorViewValuesVariant = std::variant<decltype(std::declval<const CooSparseVectorView<int8_t>>().values()), decltype(std::declval<const CooSparseVectorView<uint8_t>>().values()), decltype(std::declval<const CooSparseVectorView<int16_t>>().values()), decltype(std::declval<const CooSparseVectorView<uint16_t>>().values()), decltype(std::declval<const CooSparseVectorView<int32_t>>().values()), decltype(std::declval<const CooSparseVectorView<uint32_t>>().values()), decltype(std::declval<const CooSparseVectorView<int64_t>>().values()), decltype(std::declval<const CooSparseVectorView<uint64_t>>().values()), decltype(std::declval<const CooSparseVectorView<float>>().values()), decltype(std::declval<const CooSparseVectorView<double>>().values()), decltype(std::declval<const CooSparseVectorView<std::complex<float>>>().values()), decltype(std::declval<const CooSparseVectorView<std::complex<double>>>().values())>;

    struct Py_CooSparseVectorViewValues : Py_CooSparseVectorViewValuesVariant {
        using Py_CooSparseVectorViewValuesVariant::Py_CooSparseVectorViewValuesVariant;
    };

    py::class_<Py_CooSparseVectorViewValues>(coo_sparse_vector_like_view_base_py, "ValuesContainer")
        .def("__iter__", [](Py_CooSparseVectorViewValues& self) -> py::typing::Iterator<AnyNumber> {
            return std::visit([](auto& container) -> py::typing::Iterator<AnyNumber> {
                return py::make_iterator(container.begin(), container.end());
            }, self);
        })
        .def("__len__", [](Py_CooSparseVectorViewValues& self) -> std::size_t {
            return std::visit([](const auto& container) -> std::size_t {
                return container.size();
            }, self);
        })
        .def("size", [](Py_CooSparseVectorViewValues& self) -> std::size_t {
            return std::visit([](const auto& container) -> std::size_t {
                return container.size();
            }, self);
        })
        .def("__getitem__", [](Py_CooSparseVectorViewValues& self, const std::size_t i) -> AnyNumber {
            return std::visit([i](const auto& container) -> AnyNumber {
                return py::cast(container[i]);
            }, self);
        }, py::arg("i"))
        .def("__setitem__", [](Py_CooSparseVectorViewValues&, const std::size_t, const std::size_t) -> void {
            throw py::type_error("Cannot edit owner values through view");
        }, py::arg("i"), py::arg("v"))
        .def("__bool__", [](Py_CooSparseVectorViewValues& self) -> bool {
            return std::visit([](const auto& container) -> bool {
                return container.empty();
            }, self);
        })
        .def("empty", [](Py_CooSparseVectorViewValues& self) -> bool {
            return std::visit([](const auto& container) -> bool {
                return container.empty();
            }, self);
        })
        .def("__reversed__", [](Py_CooSparseVectorViewValues& self) -> py::typing::Iterator<AnyNumber> {
            return std::visit([](auto& container) -> py::typing::Iterator<AnyNumber> {
                return py::make_iterator(std::make_reverse_iterator(container.end()), std::make_reverse_iterator(container.begin()));
            }, self);
        });


    coo_sparse_vector_like_view_base_py
        .def("indices", [](Py_CooSparseVectorView& self) -> Py_CooSparseVectorViewIndices {
            return std::visit([]<typename T>(const std::shared_ptr<const CooSparseVectorView<T>>& v) -> Py_CooSparseVectorViewIndices {
                return Py_CooSparseVectorViewIndices(std::in_place_type<decltype(std::declval<const std::shared_ptr<const CooSparseVectorView<T>>&>()->indices())>, v->indices());
            }, self);
        }, py::keep_alive<0, 1>())
        .def("values", [](Py_CooSparseVectorView& self) -> Py_CooSparseVectorViewValues {
            return std::visit([]<typename T>(const std::shared_ptr<const CooSparseVectorView<T>>& v) -> Py_CooSparseVectorViewValues {
                return Py_CooSparseVectorViewValues(std::in_place_type<decltype(std::declval<const std::shared_ptr<const CooSparseVectorView<T>>&>()->values())>, v->values());
            }, self);
        }, py::keep_alive<0, 1>());
}
