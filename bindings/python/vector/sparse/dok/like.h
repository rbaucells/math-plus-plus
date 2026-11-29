#ifndef MATHPY_VECTOR_SPARSE_DOK_LIKE_H
#define MATHPY_VECTOR_SPARSE_DOK_LIKE_H

#include <pybind11/pybind11.h>
#include <cstddef>
#include <format>
#include <iterator>
#include <ranges>
#include <type_traits>
#include <utility>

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
        ElementProxy(const py::object map, const std::size_t i) : map_(map), i_(i) {}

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
        py::object map_;
        std::size_t i_;
    };

    template<bool IsConst>
    struct MapView : std::ranges::view_interface<MapView<IsConst>>{
        struct Iterator {
            using MappedType = std::conditional_t<IsConst, T, ElementProxy>;
            using value_type = std::pair<std::size_t, MappedType>;
            using difference_type = std::ptrdiff_t;
            using iterator_concept = std::input_iterator_tag;

            explicit Iterator(py::object map) : map_(std::move(map)), iterator_(py::iter(map_)) {}

            [[nodiscard]] value_type operator*() const {
                const py::handle item = *iterator_;
                const std::size_t key = py::cast<std::size_t>(item);

                if constexpr (IsConst) {
                    return {key, py::cast<T>(map_[item])};
                }
                else {
                    return {key, ElementProxy{map_, key}};
                }
            }

            Iterator& operator++() {
                ++iterator_;
                return *this;
            }

            void operator++(int) {
                ++*this;
            }

            friend bool operator==(const Iterator& left, const Iterator& right) {
                return left.iterator_ == right.iterator_;
            }

            friend bool operator==(const Iterator& iterator, std::default_sentinel_t) {
                return iterator.iterator_ == py::iterator::sentinel();
            }

            friend bool operator==(std::default_sentinel_t, const Iterator& iterator) {
                return iterator == std::default_sentinel;
            }

        private:
            py::object map_;
            py::iterator iterator_;
        };

        MapView(py::object map) : map_(std::move(map)) {}

        [[nodiscard]] auto begin() const {
            return Iterator(map_);
        }

        [[nodiscard]] auto end() const {
            return std::default_sentinel;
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
            return std::ranges::subrange(begin(), end());
        }

        [[nodiscard]] auto keys() const {
            return items() | std::views::transform([](const auto& item) -> std::size_t {
                return item.first;
            });
        }

        [[nodiscard]] auto values() const {
            return items() | std::views::transform([](const auto& item) {
                return item.second;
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
