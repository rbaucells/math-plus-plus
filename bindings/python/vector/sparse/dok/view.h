#ifndef MATHPY_VECTOR_SPARSE_DOK_VIEW_H
#define MATHPY_VECTOR_SPARSE_DOK_VIEW_H

#include <variant>
#include <memory>
#include <complex>
#include "mathpp/implementation/vector/sparse/dok/view.h"

#include <cstdint>

// DokSparseVectorView of any type
struct Py_DokSparseVectorView final : std::variant<std::shared_ptr<const DokSparseVectorView<int8_t>>, std::shared_ptr<const DokSparseVectorView<uint8_t>>, std::shared_ptr<const DokSparseVectorView<int16_t>>, std::shared_ptr<const DokSparseVectorView<uint16_t>>, std::shared_ptr<const DokSparseVectorView<int32_t>>, std::shared_ptr<const DokSparseVectorView<uint32_t>>, std::shared_ptr<const DokSparseVectorView<int64_t>>, std::shared_ptr<const DokSparseVectorView<uint64_t>>, std::shared_ptr<const DokSparseVectorView<float>>, std::shared_ptr<const DokSparseVectorView<double>>, std::shared_ptr<const DokSparseVectorView<std::complex<float>>>, std::shared_ptr<const DokSparseVectorView<std::complex<double>>>>, DokSparseVectorLikeBase {
    py::object owner;

    template<typename... ARGS>
    Py_DokSparseVectorView(py::object owner, ARGS&&... variantArgs) : std::variant<std::shared_ptr<const DokSparseVectorView<int8_t>>, std::shared_ptr<const DokSparseVectorView<uint8_t>>, std::shared_ptr<const DokSparseVectorView<int16_t>>, std::shared_ptr<const DokSparseVectorView<uint16_t>>, std::shared_ptr<const DokSparseVectorView<int32_t>>, std::shared_ptr<const DokSparseVectorView<uint32_t>>, std::shared_ptr<const DokSparseVectorView<int64_t>>, std::shared_ptr<const DokSparseVectorView<uint64_t>>, std::shared_ptr<const DokSparseVectorView<float>>, std::shared_ptr<const DokSparseVectorView<double>>, std::shared_ptr<const DokSparseVectorView<std::complex<float>>>, std::shared_ptr<const DokSparseVectorView<std::complex<double>>>>(std::forward<ARGS>(variantArgs)...), owner(std::move(owner)) {

    }
};

#endif // MATHPY_VECTOR_SPARSE_DOK_VIEW_H
