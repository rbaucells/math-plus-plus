#ifndef MATHPY_VECTOR_SPARSE_DOK_LIKE_H
#define MATHPY_VECTOR_SPARSE_DOK_LIKE_H

#include <pybind11/pybind11.h>
#include <cstddef>
#include <format>
#include <ranges>

#include "../common/like.h"
#include "mathpp/implementation/common/traits.h"
#include "mathpp/implementation/vector/sparse/dok/traits.h"

namespace py = pybind11;

struct DokSparseVectorLikeBase : SparseVectorLikeBase {
    virtual ~DokSparseVectorLikeBase() = default;
};

template<scalar T>
struct DokSparseVectorLikePyWrapper : SparseVectorLikePyWrapper<T> {
    using SparseVectorLikePyWrapper<T>::SparseVectorLikePyWrapper;

    struct ElementProxy {
        ElementProxy(const py::handle map, const std::size_t i) : map_(map), i_(i) {}

        operator T() const {
            return py::cast<T>(map_.attr("get")(i_, 0));
        }

        ElementProxy& operator=(const T v) {
            map_.attr("__setitem__")(i_, v);
            return *this;
        }

        ElementProxy& operator=(const ElementProxy& other) {
            map_.attr("__setitem__")(i_, static_cast<T>(other));
            return *this;
        }

    private:
        py::handle map_;
        std::size_t i_;
    };

    template<bool IsConst>
    struct MapView : std::ranges::view_interface<MapView<IsConst>>{
        MapView(py::object map) : map_(std::move(map)) {}

        [[nodiscard]] auto begin() const {
            // iter over items
            return items().begin();
        }

        [[nodiscard]] auto end() const {
            // iter over items
            return std::ranges::sentinel_t<decltype(items())>();
        }

        [[nodiscard]] bool empty() const {
            return py::len(map_) == 0;
        }

        [[nodiscard]] bool contains(std::size_t i) const {
            return py::cast<bool>(map_.attr("contains")(i));
        }

        [[nodiscard]] ElementProxy at(std::size_t i) requires (!IsConst) {
            // throws key::error if its not there. non-const version
            if (!contains(i)) {
                throw py::key_error(std::format("Could not find key {} in map", i));
            }

            return ElementProxy(map_, i);
        }

        [[nodiscard]] T at(std::size_t i) const {
            // throws key::error if its not there. const version
            if (!contains(i)) {
                throw py::key_error(std::format("Could not find key {} in map", i));
            }

            return py::cast<T>(map_.attr("__getitem__")(i));
        }

        [[nodiscard]] ElementProxy operator[](std::size_t i) requires (!IsConst) {
            // never throws
            return ElementProxy(map_, i);
        }

        [[nodiscard]] auto items() const {
            // iter items. either wrappers or fr fr
            return std::ranges::subrange(py::iter(map_), py::iterator::sentinel()) | std::views::transform([map = py::handle(map_)](py::handle item) {
                const std::size_t key = py::cast<std::size_t>(item.attr("first")());

                if constexpr (IsConst) {
                    return std::pair(key, py::cast<T>(item.attr("second")()));
                }
                else {
                    return std::pair(key, ElementProxy{map, key});
                }
            });
        }

        [[nodiscard]] auto keys() const {
            // iter items. either wrappers or fr fr
            return std::ranges::subrange(py::iter(map_), py::iterator::sentinel()) | std::views::transform([map = py::handle(map_)](py::handle item) -> std::size_t {
                return py::cast<std::size_t>(item.attr("first")());
            });
        }

        [[nodiscard]] auto values() const {
            // iter items. either wrappers or fr fr
            return std::ranges::subrange(py::iter(map_), py::iterator::sentinel()) | std::views::transform([map = py::handle(map_)](py::handle item) {
                const std::size_t key = py::cast<std::size_t>(item.attr("first")());

                if constexpr (IsConst) {
                    return py::cast<T>(item.attr("second")());
                }
                else {
                    return ElementProxy{map, key};
                }
            });
        }

    private:
        py::object map_;
    };

    [[nodiscard]] MapView<true> map() const {
        return MapView<true>{this->object.attr("map")()};
    }

    [[nodiscard]] MapView<false> map() {
        return MapView<false>{this->object.attr("map")()};
    }
};

static_assert(dok_sparse_vector_like<DokSparseVectorLikePyWrapper<float>>);

#endif // MATHPY_VECTOR_SPARSE_DOK_LIKE_H
