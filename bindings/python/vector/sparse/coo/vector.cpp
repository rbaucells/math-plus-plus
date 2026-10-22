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

void coo_sparse_vector_bindings(py::module_& m) {
    py::class_<Py_CooSparseVector, CooSparseVectorLikeBase>(m, "CooSparseVector")
        .def(py::init([](const py::dtype dt) -> Py_CooSparseVector {
            return dispatch_dt(dt, [&]<typename T>() -> Py_CooSparseVector {
                return Py_CooSparseVector(std::in_place_type<CooSparseVector<T>>);
            });
        }), py::arg("dt"), "Constructs an empty CooSparseVector whose elements are of dtype 'dt'")
        .def(py::init([](const py::dtype dt, const std::size_t n) -> Py_CooSparseVector {
            return dispatch_dt(dt, [&]<typename T>() -> Py_CooSparseVector {
                return Py_CooSparseVector(std::in_place_type<CooSparseVector<T>>, n);
            });
        }), py::arg("dt"), py::arg("n"), "Constructs a CooSparseVector whose elements are of dtype 'dt' of size 'n'.")
        .def(py::init([](const py::dtype dt, const std::size_t n, const std::size_t nnz) -> Py_CooSparseVector {
            return dispatch_dt(dt, [&]<typename T>() -> Py_CooSparseVector {
                return Py_CooSparseVector(std::in_place_type<CooSparseVector<T>>, n, nnz);
            });
        }), py::arg("dt"), py::arg("n"), py::arg("nnz"), "Constructs a CooSparseVector whose elements are of dtype 'dt' of size 'n' and with 'nnz' number of non-zero elements.")
        .def(py::init([](const std::size_t n, const py::sequence sequence) -> Py_CooSparseVector {
            const auto [dt, et, size] = get_sequence_info_pairs(sequence);

            if (et != EType::scalar) {
                throw py::type_error(std::format("Cannot construct CooSparseVector. Sequence of '{}', expected sequence of scalars", to_string(et)));
            }

            return dispatch_dt(dt, [&]<typename T>() -> Py_CooSparseVector {
                auto wrapper = std::views::iota(0u, size) | std::views::transform([&](const std::size_t i) -> std::tuple<T, std::size_t> {
                    return { py::cast<T>(sequence[i].begin()), py::cast<std::size_t>(sequence[i].end()) };
                });

                return Py_CooSparseVector(std::in_place_type<CooSparseVector<T>>, n, wrapper);
            });
        }), py::arg("n"), py::arg("sequence"), "Constructs a CooSparseVector from a sequence of numbers. Internal 'dt' is set to the common dtype of the 'sequence'")
        .def(py::init([](const py::dtype dt, const std::size_t n, const py::sequence sequence) -> Py_CooSparseVector {
            const auto [sequenceDt, sequenceEt, size] = get_sequence_info_pairs(sequence);

            if (sequenceEt != EType::scalar) {
                throw py::type_error(std::format("Cannot construct CooSparseVector. Sequence of '{}', expected sequence of scalars", to_string(sequenceEt)));
            }

            return dispatch_dt(dt, [&]<typename T>() -> Py_CooSparseVector {
                return dispatch_dt(sequenceDt, [&]<typename U>() -> Py_CooSparseVector {
                    if constexpr (lossless_convertible<U, T>) {
                        auto wrapper = std::views::iota(0u, size) | std::views::transform([&](const std::size_t i) -> std::tuple<T, std::size_t> {
                            return { py::cast<T>(sequence[i][py::cast(0)]), py::cast<std::size_t>(sequence[i][py::cast(1)]) };
                        });

                        return Py_CooSparseVector(std::in_place_type<CooSparseVector<T>>, n, wrapper);
                    }
                    else {
                        throw py::type_error(std::format("Cannot construct CooSparseVector. Sequence elements of dtype '{}' cannot convert to vector dtype '{}'", py::cast<std::string>(py::str(sequenceDt)), py::cast<std::string>(py::str(dt))));
                    }
                });
            });
        }), py::arg("dt"), py::arg("n"), py::arg("sequence"), "Constructs a CooSparseVector from a sequence. Internal 'dt' is set to 'dt'. Elements of 'sequence' must be able to fit in the specified 'dt'")
        .def_static("copy", [](const Py_CooSparseVector& other) -> Py_CooSparseVector {
            return std::visit([]<typename T>(const CooSparseVector<T>& otherVec) -> Py_CooSparseVector {
                return Py_CooSparseVector(std::in_place_type<CooSparseVector<T>>, otherVec);
            }, other);
        }, py::arg("other"), "Returns a copy of the 'other' CooSparseVector")
        .def_static("copy", [](const py::dtype dt, const Py_CooSparseVector& other) -> Py_CooSparseVector {
            return std::visit([&]<typename T>(const CooSparseVector<T>& otherVec) -> Py_CooSparseVector {
                return dispatch_dt(dt, [&]<typename U>() -> Py_CooSparseVector {
                    if constexpr (lossless_convertible<T, U>) {
                        return Py_CooSparseVector(std::in_place_type<CooSparseVector<U>>, otherVec);
                    }
                    else {
                        throw py::type_error(std::format("Cannot copy CooSparseVector. Other CooSparseVector dtype '{}' cannot convert to vector dtype '{}'", py::cast<std::string>(py::str(py::dtype::of<T>())), py::cast<std::string>(py::str(dt))));
                    }
                });
            }, other);
        }, py::arg("dt"), py::arg("other"), "Returns a copy of the 'other' CooSparseVector. Copy's dtype is 'dt'. Dtype of 'other' must be able to convert to 'dt'")
        .def_static("copy", [](const PyCooSparseVectorLike other) -> Py_CooSparseVector {
            if (!py::isinstance<CooSparseVectorLikeBase>(other)) {
                throw py::type_error(std::format("Cannot copy CooSparseVector. Got '{}' expected a CooSparseVectorLike", py::cast<std::string>(py::str(other))));
            }

            const py::dtype dt = getattr(other, "dtype")();

            return dispatch_dt(dt, [&]<typename T>() -> Py_CooSparseVector {
                CooSparseVectorLikePyWrapper<T> wrapper = CooSparseVectorLikePyWrapper<T>(other);
                return Py_CooSparseVector(std::in_place_type<CooSparseVector<T>>, wrapper);
            });
        }, py::arg("other"), "Returns a copy of the 'other' CooSparseVectorLike")
        .def_static("copy", [](const py::dtype dt, const PyCooSparseVectorLike other) -> Py_CooSparseVector {
            if (!py::isinstance<CooSparseVectorLikeBase>(other)) {
                throw py::type_error(std::format("Cannot copy CooSparseVector. Got '{}' expected a CooSparseVectorLike", py::cast<std::string>(py::str(other))));
            }

            const py::dtype otherDt = getattr(other, "dtype")();

            return dispatch_dt(dt, [&]<typename T>() -> Py_CooSparseVector {
                return dispatch_dt(otherDt, [&]<typename U>() -> Py_CooSparseVector {
                    if constexpr (lossless_convertible<U, T>) {
                        CooSparseVectorLikePyWrapper<U> wrapper = CooSparseVectorLikePyWrapper<U>(other);
                        return Py_CooSparseVector(std::in_place_type<CooSparseVector<T>>, wrapper);
                    }
                    else {
                        throw py::type_error(std::format("Cannot copy CooSparseVector. Other CooSparseVectorLike dtype '{}' cannot convert to vector dtype '{}'", py::cast<std::string>(py::str(dt)), py::cast<std::string>(py::str(otherDt))));
                    }
                });
            });
        }, py::arg("dt"), py::arg("other"), "Returns a copy of the 'other' CooSparseVectorLike. Copy's dtype is 'dt'. Dtype of 'other' must be able to convert to 'dt'")
        .def_static("move", [](Py_CooSparseVector& other) -> Py_CooSparseVector {
            return std::visit([]<typename T>(CooSparseVector<T>& otherVec) -> Py_CooSparseVector {
                return Py_CooSparseVector(std::in_place_type<CooSparseVector<T>>, std::move(otherVec));
            }, other);
        }, py::arg("other"), "Returns a CooSparseVector constructed by moving from the 'other' vector. 'other' vector is left in empty yet valid state. Does not copy memory")
        .def("dtype", [](Py_CooSparseVector& self) -> py::dtype {
            return std::visit([]<typename T>(const CooSparseVector<T>&) -> py::dtype {
                return py::dtype::of<T>();
            }, self);
        }, "Returns the dtype that represents the vector's elements")
        .def("as_type", [](Py_CooSparseVector& self, const py::dtype dt) -> Py_CooSparseVector {
            return std::visit([&]<typename T>(const CooSparseVector<T>& vec) -> Py_CooSparseVector {
                return dispatch_dt(dt, [&]<scalar U>() -> Py_CooSparseVector {
                    return Py_CooSparseVector(std::in_place_type<CooSparseVector<U>>, vec.template as_type<U>());
                });
            }, self);
        }, py::arg("dt"))
        .def("n", [](Py_CooSparseVector& self) -> std::size_t {
            return std::visit([&]<typename T>(const CooSparseVector<T>& vec) -> std::size_t {
                return vec.n();
            }, self);
        }, "Returns the number of elements in the vector")
        .def("nnz", [](Py_CooSparseVector& self) -> std::size_t {
            return std::visit([&]<typename T>(const CooSparseVector<T>& vec) -> std::size_t {
                return vec.nnz();
            }, self);
        }, "Returns the number of non-zero elements in the vector")
        .def("is_complex", [](Py_CooSparseVector& self) -> bool {
            return std::visit([&]<typename T>(const CooSparseVector<T>& vec) -> bool {
                return CooSparseVector<T>::isComplex;
            }, self);
        }, "Returns whether the vector's elements are complex or real")
        .def("get", [](Py_CooSparseVector& self, const std::size_t i) -> AnyNumber {
            return std::visit([&]<typename T>(const CooSparseVector<T>& vec) -> AnyNumber {
                 return py::cast(vec.get(i));
             }, self);
        }, py::arg("i"), "Returns the element at index 'i'. Checks 'i' is within bounds. O(nnz)")
        .def("set", [](Py_CooSparseVector& self, const std::size_t i, const AnyNumber v) -> void {
            const py::dtype dt = get_dtype(v);

            dispatch_dt(dt, [&]<typename T>() -> void {
                return std::visit([&]<typename U>(CooSparseVector<U>& vec) -> void {
                    if constexpr (std::is_convertible_v<T, U>) {
                        vec.set(i, py::cast<U>(v));
                    }
                    else {
                        throw py::type_error("Cannot assign to CooSparseVector element with incompatible arg type");
                    }
                }, self);
            });
        }, py::arg("i"), py::arg("v"), "Sets the vector's element at index 'i' to 'v'. Checks 'i' is within bounds. O(nnz)")
        .def("reshape", [](Py_CooSparseVector& self, const std::size_t newN, const bool deleteOutOfBounds) -> void {
            std::visit([&]<typename T>(CooSparseVector<T>& vec) -> void {
                vec.reshape(newN, deleteOutOfBounds);
            }, self);
        }, py::arg("newN"), py::arg("deleteOutOfBounds") = true, "Reshapes the vector to be of size 'newN'. Discards elements that dont fit in vector if 'deleteOutOfBounds' is true")
        .def("indices", [](Py_CooSparseVector& self) -> py::array_t<std::size_t> {
            return std::visit([]<typename T>(CooSparseVector<T>& v) -> py::array_t<std::size_t> {
                size_t total_elements = v.nnz();

                py::capsule base(v.rawIndices(), [](void* /* p */) {});

                std::vector<size_t> shape = { total_elements };
                std::vector<size_t> strides = { sizeof(std::size_t) };

                return py::array_t<std::size_t>(shape, strides, v.rawIndices(), base);
            }, self);
        }, "Returns a ndarray to represent 'indices' pointer inside the CooSparseVector")
        .def("values", [](Py_CooSparseVector& self) -> py::array {
            return std::visit([]<typename T>(CooSparseVector<T>& v) -> py::array {
                size_t total_elements = v.nnz();

                py::capsule base(v.rawValues(), [](void* /* p */) {});

                std::vector<size_t> shape = { total_elements };
                std::vector<size_t> strides = { sizeof(T) };

                return py::array_t<T>(shape, strides, v.rawValues(), base);
            }, self);
        }, "Returns a ndarray to represent 'values' pointer inside the CooSparseVector");
}
