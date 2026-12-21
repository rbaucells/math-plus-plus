#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>
#include <pybind11/complex.h>
#include <ranges>
#include <cstddef>
#include <format>
#include <utility>
#include <type_traits>
#include <vector>
#include <variant>
#include <string>

#include "like.h"
#include "vector.h"
#include "../../../main.h"

namespace py = pybind11;

void dok_sparse_vector_bindings(py::module_& m) {
    py::class_<Py_DokSparseVector, DokSparseVectorLikeBase> dok_sparse_vector_base_py(m, "DokSparseVector");

    dok_sparse_vector_base_py
        .def(py::init([](const py::dtype dt) -> Py_DokSparseVector {
            return dispatch_dt(dt, [&]<typename T>() -> Py_DokSparseVector {
                return Py_DokSparseVector(std::in_place_type<DokSparseVector<T>>);
            });
        }), py::arg("dt"), "Constructs an empty DokSparseVector whose elements are of dtype 'dt'")
        .def(py::init([](const py::dtype dt, const std::size_t n) -> Py_DokSparseVector {
            return dispatch_dt(dt, [&]<typename T>() -> Py_DokSparseVector {
                return Py_DokSparseVector(std::in_place_type<DokSparseVector<T>>, n);
            });
        }), py::arg("dt"), py::arg("n"), "Constructs a DokSparseVector whose elements are of dtype 'dt' of size 'n'.")
        .def(py::init([](const std::size_t n, const py::sequence sequence) -> Py_DokSparseVector {
            const auto [dt, et, size] = get_sequence_info_pairs(sequence);

            if (et != EType::scalar) {
                throw py::type_error(std::format("Cannot construct DokSparseVector. Sequence of '{}', expected sequence of scalars", to_string(et)));
            }

            return dispatch_dt(dt, [&]<typename T>() -> Py_DokSparseVector {
                auto wrapper = std::views::iota(0u, size) | std::views::transform([&](const std::size_t i) -> std::tuple<std::size_t, T> {
                    return { py::cast<std::size_t>(sequence[i]()[py::cast(0)]), py::cast<T>(sequence[i][py::cast(1)]) };
                });

                return Py_DokSparseVector(std::in_place_type<DokSparseVector<T>>, n, wrapper);
            });
        }), py::arg("n"), py::arg("sequence"), "Constructs a DokSparseVector from a sequence of numbers. Internal 'dt' is set to the common dtype of the 'sequence'")
        .def(py::init([](const py::dtype dt, const std::size_t n, const py::sequence sequence) -> Py_DokSparseVector {
            const auto [sequenceDt, sequenceEt, size] = get_sequence_info_pairs(sequence);

            if (sequenceEt != EType::scalar) {
                throw py::type_error(std::format("Cannot construct DokSparseVector. Sequence of '{}', expected sequence of scalars", to_string(sequenceEt)));
            }

            return dispatch_dt(dt, [&]<typename T>() -> Py_DokSparseVector {
                return dispatch_dt(sequenceDt, [&]<typename U>() -> Py_DokSparseVector {
                    if constexpr (lossless_convertible<U, T>) {
                        auto wrapper = std::views::iota(0u, size) | std::views::transform([&](const std::size_t i) -> std::tuple<std::size_t, T> {
                            return { py::cast<std::size_t>(sequence[i][py::cast(0)]), py::cast<T>(sequence[i][py::cast(1)]) };
                        });

                        return Py_DokSparseVector(std::in_place_type<DokSparseVector<T>>, n, wrapper);
                    }
                    else {
                        throw py::type_error(std::format("Cannot construct DokSparseVector. Sequence elements of dtype '{}' cannot convert to vector dtype '{}'", py::cast<std::string>(py::str(sequenceDt)), py::cast<std::string>(py::str(dt))));
                    }
                });
            });
        }), py::arg("dt"), py::arg("n"), py::arg("sequence"), "Constructs a DokSparseVector from a sequence. Internal 'dt' is set to 'dt'. Elements of 'sequence' must be able to fit in the specified 'dt'")
        .def_static("copy", [](const Py_DokSparseVector& other) -> Py_DokSparseVector {
            return std::visit([]<typename T>(const DokSparseVector<T>& otherVec) -> Py_DokSparseVector {
                return Py_DokSparseVector(std::in_place_type<DokSparseVector<T>>, otherVec);
            }, other);
        }, py::arg("other"), "Returns a copy of the 'other' DokSparseVector")
        .def_static("copy", [](const py::dtype dt, const Py_DokSparseVector& other) -> Py_DokSparseVector {
            return std::visit([&]<typename T>(const DokSparseVector<T>& otherVec) -> Py_DokSparseVector {
                return dispatch_dt(dt, [&]<typename U>() -> Py_DokSparseVector {
                    if constexpr (lossless_convertible<T, U>) {
                        return Py_DokSparseVector(std::in_place_type<DokSparseVector<U>>, otherVec);
                    }
                    else {
                        throw py::type_error(std::format("Cannot copy DokSparseVector. Other DokSparseVector dtype '{}' cannot convert to vector dtype '{}'", py::cast<std::string>(py::str(py::dtype::of<T>())), py::cast<std::string>(py::str(dt))));
                    }
                });
            }, other);
        }, py::arg("dt"), py::arg("other"), "Returns a copy of the 'other' DokSparseVector. Copy's dtype is 'dt'. Dtype of 'other' must be able to convert to 'dt'")
        .def_static("copy", [](const PyDokSparseVectorLike other) -> Py_DokSparseVector {
            if (!py::isinstance<DokSparseVectorLikeBase>(other)) {
                throw py::type_error(std::format("Cannot copy DokSparseVector. Got '{}' expected a DokSparseVectorLike", py::cast<std::string>(py::str(other))));
            }

            const py::dtype dt = getattr(other, "dtype")();

            return dispatch_dt(dt, [&]<typename T>() -> Py_DokSparseVector {
                DokSparseVectorLikePyWrapper<T> wrapper = DokSparseVectorLikePyWrapper<T>(other);
                return Py_DokSparseVector(std::in_place_type<DokSparseVector<T>>, wrapper);
            });
        }, py::arg("other"), "Returns a copy of the 'other' DokSparseVectorLike")
        .def_static("copy", [](const py::dtype dt, const PyDokSparseVectorLike other) -> Py_DokSparseVector {
            if (!py::isinstance<DokSparseVectorLikeBase>(other)) {
                throw py::type_error(std::format("Cannot copy DokSparseVector. Got '{}' expected a DokSparseVectorLike", py::cast<std::string>(py::str(other))));
            }

            const py::dtype otherDt = getattr(other, "dtype")();

            return dispatch_dt(dt, [&]<typename T>() -> Py_DokSparseVector {
                return dispatch_dt(otherDt, [&]<typename U>() -> Py_DokSparseVector {
                    if constexpr (lossless_convertible<U, T>) {
                        DokSparseVectorLikePyWrapper<U> wrapper = DokSparseVectorLikePyWrapper<U>(other);
                        return Py_DokSparseVector(std::in_place_type<DokSparseVector<T>>, wrapper);
                    }
                    else {
                        throw py::type_error(std::format("Cannot copy DokSparseVector. Other DokSparseVectorLike dtype '{}' cannot convert to vector dtype '{}'", py::cast<std::string>(py::str(dt)), py::cast<std::string>(py::str(otherDt))));
                    }
                });
            });
        }, py::arg("dt"), py::arg("other"), "Returns a copy of the 'other' DokSparseVectorLike. Copy's dtype is 'dt'. Dtype of 'other' must be able to convert to 'dt'")
        .def_static("move", [](Py_DokSparseVector& other) -> Py_DokSparseVector {
            return std::visit([]<typename T>(DokSparseVector<T>& otherVec) -> Py_DokSparseVector {
                return Py_DokSparseVector(std::in_place_type<DokSparseVector<T>>, std::move(otherVec));
            }, other);
        }, py::arg("other"), "Returns a DokSparseVector constructed by moving from the 'other' vector. 'other' vector is left in empty yet valid state. Does not copy memory")
        .def("dtype", [](Py_DokSparseVector& self) -> py::dtype {
            return std::visit([]<typename T>(const DokSparseVector<T>&) -> py::dtype {
                return py::dtype::of<T>();
            }, self);
        }, "Returns the dtype that represents the vector's elements")
        .def("as_type", [](Py_DokSparseVector& self, const py::dtype dt) -> Py_DokSparseVector {
            return std::visit([&]<typename T>(const DokSparseVector<T>& vec) -> Py_DokSparseVector {
                return dispatch_dt(dt, [&]<scalar U>() -> Py_DokSparseVector {
                    return Py_DokSparseVector(std::in_place_type<DokSparseVector<U>>, vec.template as_type<U>());
                });
            }, self);
        }, py::arg("dt"))
        .def("n", [](Py_DokSparseVector& self) -> std::size_t {
            return std::visit([&]<typename T>(const DokSparseVector<T>& vec) -> std::size_t {
                return vec.n();
            }, self);
        }, "Returns the number of elements in the vector")
        .def("nnz", [](Py_DokSparseVector& self) -> std::size_t {
            return std::visit([&]<typename T>(const DokSparseVector<T>& vec) -> std::size_t {
                return vec.nnz();
            }, self);
        }, "Returns the number of non-zero elements in the vector")
        .def("is_complex", [](Py_DokSparseVector& self) -> bool {
            return std::visit([&]<typename T>(const DokSparseVector<T>& vec) -> bool {
                return DokSparseVector<T>::isComplex;
            }, self);
        }, "Returns whether the vector's elements are complex or real")
        .def("get", [](Py_DokSparseVector& self, const std::size_t i) -> AnyNumber {
            return std::visit([&]<typename T>(const DokSparseVector<T>& vec) -> AnyNumber {
                 return py::cast(vec.get(i));
             }, self);
        }, py::arg("i"), "Returns the element at index 'i'. Checks 'i' is within bounds. O(nnz)")
        .def("set", [](Py_DokSparseVector& self, const std::size_t i, const AnyNumber v) -> void {
            const py::dtype dt = get_dtype(v);

            dispatch_dt(dt, [&]<typename T>() -> void {
                std::visit([&]<typename U>(DokSparseVector<U>& vec) -> void {
                    if constexpr (std::is_convertible_v<T, U>) {
                        vec.set(i, py::cast<U>(v));
                    }
                    else {
                        throw py::type_error("Cannot assign to DokSparseVector element with incompatible arg type");
                    }
                }, self);
            });
        }, py::arg("i"), py::arg("v"), "Sets the vector's element at index 'i' to 'v'. Checks 'i' is within bounds. O(nnz)")
        .def("reshape", [](Py_DokSparseVector& self, const std::size_t newN) -> void {
            std::visit([&]<typename T>(DokSparseVector<T>& vec) -> void {
                vec.reshape(newN);
            }, self);
        }, py::arg("newN"), "Reshapes the vector to be of size 'newN'. Discards elements that dont fit in vector");

    using Py_DokSparseVectorMapVariant = std::variant<std::flat_map<std::size_t, int8_t>*, std::flat_map<std::size_t, uint8_t>*, std::flat_map<std::size_t, int16_t>*, std::flat_map<std::size_t, uint16_t>*, std::flat_map<std::size_t, int32_t>*, std::flat_map<std::size_t, uint32_t>*, std::flat_map<std::size_t, int64_t>*, std::flat_map<std::size_t, uint64_t>*, std::flat_map<std::size_t, float>*, std::flat_map<std::size_t, double>*, std::flat_map<std::size_t, std::complex<float>>*, std::flat_map<std::size_t, std::complex<double>>*>;

    struct Py_DokSparseVectorMap : Py_DokSparseVectorMapVariant {
        using Py_DokSparseVectorMapVariant::Py_DokSparseVectorMapVariant;
    };

    py::class_<Py_DokSparseVectorMap> dok_sparse_vector_map_base_py(dok_sparse_vector_base_py, "MapContainer");

    dok_sparse_vector_map_base_py
        .def("__len__", [](Py_DokSparseVectorMap& self) -> std::size_t {
            return std::visit([](const auto& map) -> std::size_t {
                return map->size();
            }, self);
        })
        .def("size", [](Py_DokSparseVectorMap& self) -> std::size_t {
            return std::visit([](const auto& map) -> std::size_t {
                return map->size();
            }, self);
        })
        .def("__contains__", [](Py_DokSparseVectorMap& self, const std::size_t key) -> bool {
            return std::visit([key](const auto& map) -> std::size_t {
                return map->contains(key);
            }, self);
        }, py::arg("key"))
        .def("contains", [](Py_DokSparseVectorMap& self, const std::size_t key) -> bool {
            return std::visit([key](const auto& map) -> std::size_t {
                return map->contains(key);
            }, self);
        }, py::arg("key"))
        .def("get", [](Py_DokSparseVectorMap& self, const std::size_t key, const AnyNumber def) -> AnyNumber {
            // gets, if not there returns def
            return std::visit([&](const auto& map) -> AnyNumber {
                if (!map->contains(key)) {
                    return def;
                }

                return py::cast(map->at(key));
            }, self);
        }, py::arg("key"), py::arg("default") = py::none())
        .def("__getitem__", [](Py_DokSparseVectorMap& self, const std::size_t key) -> AnyNumber {
            return std::visit([&](const auto& map) -> AnyNumber {
                return py::cast(map->at(key));
            }, self);
        }, py::arg("key"));

    using Py_DokSparseVectorMapKeysVariant = std::variant<const std::remove_reference_t<decltype(std::declval<std::flat_map<std::size_t, uint8_t>>().keys())>*>;

    struct Py_DokSparseVectorMapKeys : Py_DokSparseVectorMapKeysVariant {
        using Py_DokSparseVectorMapKeysVariant::Py_DokSparseVectorMapKeysVariant;
    };

    py::class_<Py_DokSparseVectorMapKeys> dok_sparse_vector_map_keys_base_py(dok_sparse_vector_map_base_py, "KeysContainer");

    dok_sparse_vector_map_keys_base_py
        .def("__iter__", [](Py_DokSparseVectorMapKeys& self) -> py::typing::Iterator<std::size_t> {
            return std::visit([](auto& container) -> py::typing::Iterator<std::size_t> {
                return py::make_iterator(container->begin(), container->end());
            }, self);
        })
        .def("__len__", [](Py_DokSparseVectorMapKeys& self) -> std::size_t {
            return std::visit([](const auto& container) -> std::size_t {
                return container->size();
            }, self);
        })
        .def("size", [](Py_DokSparseVectorMapKeys& self) -> std::size_t {
            return std::visit([](const auto& container) -> std::size_t {
                return container->size();
            }, self);
        })
        .def("__getitem__", [](Py_DokSparseVectorMapKeys& self, const std::size_t i) -> std::size_t {
            return std::visit([i](const auto& container) -> std::size_t {
                return container->operator[](i);
            }, self);
        }, py::arg("i"))
        .def("__setitem__", [](Py_DokSparseVectorMapKeys&, const std::size_t, const std::size_t) -> void {
            throw py::type_error("Cannot edit keys through KeysContainer");
        }, py::arg("i"), py::arg("v"))
        .def("__bool__", [](Py_DokSparseVectorMapKeys& self) -> bool {
            return std::visit([](const auto& container) -> bool {
                return container->empty();
            }, self);
        })
        .def("empty", [](Py_DokSparseVectorMapKeys& self) -> bool {
            return std::visit([](const auto& container) -> bool {
                return container->empty();
            }, self);
        })
        .def("__reversed__", [](Py_DokSparseVectorMapKeys& self) -> py::typing::Iterator<std::size_t> {
            return std::visit([](auto& container) -> py::typing::Iterator<std::size_t> {
                return py::make_iterator(container->rbegin(), container->rend());
            }, self);
        });

    dok_sparse_vector_map_base_py
        .def("__iter__", [](const Py_DokSparseVectorMap& self) {

        }, py::keep_alive<0, 1>())
        .def("keys", [](const Py_DokSparseVectorMap& self) -> Py_DokSparseVectorMapKeys {
            return std::visit([]<typename T>(const std::flat_map<std::size_t, T>* const map) -> Py_DokSparseVectorMapKeys {
                return Py_DokSparseVectorMapKeys(std::in_place_type<const std::remove_reference_t<decltype(std::declval<std::flat_map<std::size_t, T>>().keys())>*>, &map->keys());
            }, self);
        }, py::keep_alive<0, 1>())
        .def("values", [](const Py_DokSparseVectorMap& self) {

        }, py::keep_alive<0, 1>())
        .def("items", [](const Py_DokSparseVectorMap& self) {

        }, py::keep_alive<0, 1>());

    dok_sparse_vector_base_py
        .def("map", [](Py_DokSparseVector& self) -> Py_DokSparseVectorMap {
            return std::visit([&]<typename T>(DokSparseVector<T>& vec) -> Py_DokSparseVectorMap {
                return Py_DokSparseVectorMap(std::in_place_type<std::flat_map<std::size_t, T>*>, &vec.map());
            }, self);
        }, py::keep_alive<0, 1>());
}
