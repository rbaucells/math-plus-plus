#ifndef MATHPY_VECTOR_SPARSE_COO_VIEW_H
#define MATHPY_VECTOR_SPARSE_COO_VIEW_H

#include <variant>
#include <memory>
#include <complex>
#include "mathpp/implementation/vector/sparse/coo/view.h"

#include <cstdint>

// CooSparseVectorView of any type
struct Py_CooSparseVectorView final : std::variant<std::shared_ptr<const CooSparseVectorView<int8_t>>, std::shared_ptr<const CooSparseVectorView<uint8_t>>, std::shared_ptr<const CooSparseVectorView<int16_t>>, std::shared_ptr<const CooSparseVectorView<uint16_t>>, std::shared_ptr<const CooSparseVectorView<int32_t>>, std::shared_ptr<const CooSparseVectorView<uint32_t>>, std::shared_ptr<const CooSparseVectorView<int64_t>>, std::shared_ptr<const CooSparseVectorView<uint64_t>>, std::shared_ptr<const CooSparseVectorView<float>>, std::shared_ptr<const CooSparseVectorView<double>>, std::shared_ptr<const CooSparseVectorView<std::complex<float>>>, std::shared_ptr<const CooSparseVectorView<std::complex<double>>>>, CooSparseVectorLikeBase {
    py::object owner;

    template<typename... ARGS>
    Py_CooSparseVectorView(py::object owner, ARGS&&... variantArgs) : std::variant<std::shared_ptr<const CooSparseVectorView<int8_t>>, std::shared_ptr<const CooSparseVectorView<uint8_t>>, std::shared_ptr<const CooSparseVectorView<int16_t>>, std::shared_ptr<const CooSparseVectorView<uint16_t>>, std::shared_ptr<const CooSparseVectorView<int32_t>>, std::shared_ptr<const CooSparseVectorView<uint32_t>>, std::shared_ptr<const CooSparseVectorView<int64_t>>, std::shared_ptr<const CooSparseVectorView<uint64_t>>, std::shared_ptr<const CooSparseVectorView<float>>, std::shared_ptr<const CooSparseVectorView<double>>, std::shared_ptr<const CooSparseVectorView<std::complex<float>>>, std::shared_ptr<const CooSparseVectorView<std::complex<double>>>>(std::forward<ARGS>(variantArgs)...), owner(std::move(owner)) {

    }
};

#endif // MATHPY_VECTOR_SPARSE_COO_VIEW_H
