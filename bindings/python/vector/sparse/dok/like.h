#ifndef MATHPY_VECTOR_SPARSE_COO_LIKE_H
#define MATHPY_VECTOR_SPARSE_COO_LIKE_H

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

    struct DokSparseVectorLikeMapAtElementPyWrapper {
        DokSparseVectorLikeMapAtElementPyWrapper(const py::handle map, const std::size_t i) : map_(map), i_(i) {
            if (!py::cast<bool>(map.attr("contains")(i))) {
                throw py::key_error(std::format("Could not find key {} in map", i));
            }
        }

        operator T() const {
            return py::cast<T>(map_.attr("__getitem__")(i_));
        }

        DokSparseVectorLikeMapAtElementPyWrapper& operator=(const T v) {
            map_.attr("__setitem__")(i_, v);
        }

    private:
        py::handle map_;
        const std::size_t i_;
    };

    struct DokSparseVectorLikeMapIndexElementPyWrapper {
        DokSparseVectorLikeMapIndexElementPyWrapper(const py::handle map, const std::size_t i) : map_(map), i_(i) {}

        operator T() const {
            return py::cast<T>(map_.attr("get")(i_, 0));
        }

        DokSparseVectorLikeMapIndexElementPyWrapper& operator=(const T v) {
            map_.attr("__setitem__")(i_, v);
        }

    private:
        py::handle map_;
        const std::size_t i_;
    };

    template<typename U>
    struct DokSparseVectorLikeMapPyWrapper {
        DokSparseVectorLikeMapPyWrapper(const py::handle map, U view) : map_(map), view_(std::move(view)) {}

        [[nodiscard]] auto begin() const {
            return view_.begin();
        }

        [[nodiscard]] auto end() const {
            return view_.end();
        }

        [[nodiscard]] auto begin() {
            return view_.begin();
        }

        [[nodiscard]] auto end() {
            return view_.end();
        }

        [[nodiscard]] bool empty() const {
            return py::len(map_) == 0;
        }

        [[nodiscard]] bool contains(const std::size_t i) const {
            return py::cast<bool>(map_.attr("contains")(i));
        }

        [[nodiscard]] T at(const std::size_t i) const {
            // throws if i isn't there yet
            return map_.attr("__getitem__")(i);
        }

        DokSparseVectorLikeMapAtElementPyWrapper at(const std::size_t i) {
            // throws if i isn't there yet
            return DokSparseVectorLikeMapAtElementPyWrapper(map_, i);
        }

        DokSparseVectorLikeMapIndexElementPyWrapper operator[](const std::size_t i) {
            // dont throw no matter what
            return DokSparseVectorLikeMapIndexElementPyWrapper(map_, i);
        }

    private:
        py::handle map_;
        U view_;
    };

    template<typename U>
    struct DokSparseVectorLikeConstMapPyWrapper {
        DokSparseVectorLikeConstMapPyWrapper(const py::handle map, U view) : map_(map), view_(std::move(view)) {}

        [[nodiscard]] auto begin() const {
            return view_.begin();
        }

        [[nodiscard]] auto end() const {
            return view_.end();
        }

        [[nodiscard]] bool empty() const {
            return py::len(map_) == 0;
        }

        [[nodiscard]] bool contains(const std::size_t i) const {
            return py::cast<bool>(map_.attr("contains")(i));
        }

        [[nodiscard]] T at(const std::size_t i) const {
            // throws if i isn't there yet
            return map_.attr("__getitem__")(i);
        }

    private:
        py::handle map_;
        U view_;
    };

    [[nodiscard]] std::size_t nnz() const {
        return py::cast<std::size_t>(this->object.attr("nnz")());
    }

    [[nodiscard]] auto map() const {
        return DokSparseVectorLikeConstMapPyWrapper(this->object.attr("map")(), std::views::iota(0ul, nnz()) | std::views::transform([this](const std::size_t i) -> std::pair<std::size_t, T> {
            size_t j = 0;
            for (auto item : this->object.attr("map")()) {
                if (j == i) {
                    return {py::cast<std::size_t>(item.attr("first")()), py::cast<T>(item.attr("second")())};
                }

                ++j;
            }

            throw py::key_error("Could not find next in map iterator");
        }));
    }

    [[nodiscard]] auto map() {
        return DokSparseVectorLikeMapPyWrapper(this->object.attr("map")(), std::views::iota(0ul, nnz()) | std::views::transform([this](const std::size_t i) -> std::pair<std::size_t, T> {
            size_t j = 0;
            for (auto item : this->object.attr("map")()) {
                if (j == i) {
                    return {py::cast<std::size_t>(item.attr("first")()), py::cast<T>(item.attr("second")())};
                }

                ++j;
            }

            throw py::key_error("Could not find next in map iterator");
        }));
    }
};

static_assert(dok_sparse_vector_like<DokSparseVectorLikePyWrapper<float>>);

#endif // MATHPY_VECTOR_SPARSE_COO_LIKE_H
