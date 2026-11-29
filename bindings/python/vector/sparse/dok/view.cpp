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
#include "mathpp/implementation/vector/sparse/dok/view.h"

#include "vector.h"

#include "../../../main.h"

DEFINE_CLEAN_OBJECT_CASTER(PyDokSparseVector, "DokSparseVector")

void dok_sparse_vector_view_bindings(py::module_& m) {
    using Py_DokSparseVectorViewMapVariant = std::variant<decltype(std::declval<const DokSparseVectorView<int8_t>>().map()), decltype(std::declval<const DokSparseVectorView<uint8_t>>().map()), decltype(std::declval<const DokSparseVectorView<int16_t>>().map()), decltype(std::declval<const DokSparseVectorView<uint16_t>>().map()), decltype(std::declval<const DokSparseVectorView<int32_t>>().map()), decltype(std::declval<const DokSparseVectorView<uint32_t>>().map()), decltype(std::declval<const DokSparseVectorView<int64_t>>().map()), decltype(std::declval<const DokSparseVectorView<uint64_t>>().map()), decltype(std::declval<const DokSparseVectorView<float>>().map()), decltype(std::declval<const DokSparseVectorView<double>>().map()), decltype(std::declval<const DokSparseVectorView<std::complex<float>>>().map()), decltype(std::declval<const DokSparseVectorView<std::complex<double>>>().map())>;

    struct Py_DokSparseVectorViewMap : Py_DokSparseVectorViewMapVariant {
        using Py_DokSparseVectorViewMapVariant::Py_DokSparseVectorViewMapVariant;
    };

    py::class_<Py_DokSparseVectorViewMap>(m, "DokSparseVectorViewMapView")
        .def("__len__", [](Py_DokSparseVectorViewMap& self) -> std::size_t {
            return std::visit([](const auto& map) -> std::size_t {
                return map.size();
            }, self);
        })
        .def("size", [](Py_DokSparseVectorViewMap& self) -> std::size_t {
            return std::visit([](const auto& map) -> std::size_t {
                return map.size();
            }, self);
        })
        .def("__contains__", [](Py_DokSparseVectorViewMap& self, const std::size_t key) -> bool {
            return std::visit([key](const auto& map) -> std::size_t {
                return map.contains(key);
            }, self);
        }, py::arg("key"))
        .def("contains", [](Py_DokSparseVectorViewMap& self, const std::size_t key) -> bool {
            return std::visit([key](const auto& map) -> std::size_t {
                return map.contains(key);
            }, self);
        }, py::arg("key"))
        .def("get", [](Py_DokSparseVectorViewMap& self, const std::size_t key, const AnyNumber def) -> AnyNumber {
            // gets, if not there returns def
            return std::visit([&](const auto& map) -> AnyNumber {
                if (!map.contains(key)) {
                    return def;
                }

                return py::cast(map.at(key));
            }, self);
        }, py::arg("key"), py::arg("default") = py::none())
        .def("__getitem__", [](Py_DokSparseVectorViewMap& self, const std::size_t key) -> AnyNumber {
            return std::visit([&](const auto& map) -> AnyNumber {
                return py::cast(map.at(key));
            }, self);
        }, py::arg("key"))
        .def("__iter__", [](Py_DokSparseVectorViewMap& self) {
            // iter over keys
            return std::visit([&](const auto& map) -> py::typing::Iterator<std::size_t> {
                return py::make_key_iterator(map.begin(), map.end());
            }, self);
        }, py::keep_alive<0, 1>())
        .def("keys", [](Py_DokSparseVectorViewMap& self) {
            // iter over keys
            return std::visit([&](const auto& map) -> py::typing::Iterator<std::size_t> {
                return py::make_key_iterator(map.begin(), map.end());
            }, self);
        }, py::keep_alive<0, 1>())
        .def("items", [](Py_DokSparseVectorViewMap& self) {
            // iter over items
            return std::visit([&](const auto& map) -> py::typing::Iterator<std::pair<std::size_t, AnyNumber>> {
                return py::make_iterator(map.begin(), map.end());
            }, self);
        }, py::keep_alive<0, 1>())
        .def("values", [](Py_DokSparseVectorViewMap& self) {
            // iter over items
            return std::visit([&](const auto& map) -> py::typing::Iterator<AnyNumber> {
                return py::make_value_iterator(map.begin(), map.end());
            }, self);
        }, py::keep_alive<0, 1>());


    py::class_<Py_DokSparseVectorView, DokSparseVectorLikeBase>(m, "DokSparseVectorView")
        .def(py::init([](const PyDokSparseVector& owner, const std::size_t n, const std::size_t offset) -> Py_DokSparseVectorView {
            return std::visit([&]<typename T>(const DokSparseVector<T>& vec) -> Py_DokSparseVectorView {
                return Py_DokSparseVectorView(owner, std::in_place_type<std::shared_ptr<const DokSparseVectorView<T>>>, std::make_shared<DokSparseVectorView<T>>(vec, n, offset));
            }, py::cast<const Py_DokSparseVector&>(owner));
        }), py::arg("owner"), py::arg("n"), py::arg("offset"), py::keep_alive<1, 2>(), "Constructs a DokSparseVectorView on another DokSparseVector with a specified 'n' size with an 'offset' relative to the DokSparseVector parent")
        .def("dtype", [](Py_DokSparseVectorView& self) -> py::dtype {
            return std::visit([]<typename T>(const std::shared_ptr<const DokSparseVectorView<T>>& v) -> py::dtype {
                return py::dtype::of<T>();
            }, self);
        }, "Returns the dtype that represents the view's elements")
        .def("is_complex", [](Py_DokSparseVectorView& self) -> bool {
            return std::visit([]<typename T>(const std::shared_ptr<const DokSparseVectorView<T>>& v) -> bool {
                return DokSparseVectorView<T>::isComplex;
            }, self);
        }, "Returns whether the view's elements are complex or real")
        .def("n", [](Py_DokSparseVectorView& self) -> std::size_t {
            return std::visit([]<typename T>(const std::shared_ptr<const DokSparseVectorView<T>>& v) -> std::size_t {
                return v->n();
            }, self);
        }, "Returns the number of elements in the view")
        .def("nnz", [](Py_DokSparseVectorView& self) -> std::size_t {
            return std::visit([]<typename T>(const std::shared_ptr<const DokSparseVectorView<T>>& v) -> std::size_t {
                return v->nnz();
            }, self);
        }, "Returns the number of non-zero elements in the view")
        .def("offset", [](Py_DokSparseVectorView& self) -> std::size_t {
            return std::visit([]<typename T>(const std::shared_ptr<const DokSparseVectorView<T>>& v) -> std::size_t {
                return v->offset();
            }, self);
        }, "Returns the number of elements the view is offset from its parent")
        .def("get", [](Py_DokSparseVectorView& self, const std::size_t i) -> AnyNumber {
            return std::visit([&]<typename T>(const std::shared_ptr<const DokSparseVectorView<T>>& v) -> AnyNumber {
                return py::cast(v->get(i));
            }, self);
        }, py::arg("i"), "Returns the element at index 'i' of the view")
        .def("set", [](Py_DokSparseVectorView&, const std::size_t, AnyNumber) -> void {
            throw py::type_error("Cannot set on dense vector view");
        }, py::arg("i"), py::arg("v"), "Sets the view's element at index 'i' to 'v'")
        .def("map", [](Py_DokSparseVectorView& self) -> Py_DokSparseVectorViewMap {
            return std::visit([&]<typename T>(const std::shared_ptr<const DokSparseVectorView<T>>& v) -> Py_DokSparseVectorViewMap {
                return Py_DokSparseVectorViewMap(std::in_place_type<decltype(std::declval<const DokSparseVectorView<T>>().map())>, v->map());
            }, self);
        }, py::keep_alive<0, 1>())
        .def("owner", [](Py_DokSparseVectorView& self) {
            return self.owner;
        }, py::return_value_policy::reference);
}
