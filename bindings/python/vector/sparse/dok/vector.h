#ifndef MATHPY_VECTOR_DENSE_VECTOR_H
#define MATHPY_VECTOR_DENSE_VECTOR_H

#include <variant>
#include <complex>
#include "mathpp/implementation/vector/sparse/dok/vector.h"

#include <cstdint>

// DokSparseVector of any type
struct Py_DokSparseVector final : std::variant<DokSparseVector<int8_t>, DokSparseVector<uint8_t>, DokSparseVector<int16_t>, DokSparseVector<uint16_t>, DokSparseVector<int32_t>, DokSparseVector<uint32_t>, DokSparseVector<int64_t>, DokSparseVector<uint64_t>, DokSparseVector<float>, DokSparseVector<double>, DokSparseVector<std::complex<float>>, DokSparseVector<std::complex<double>>>, DokSparseVectorLikeBase {
    using std::variant<DokSparseVector<int8_t>, DokSparseVector<uint8_t>, DokSparseVector<int16_t>, DokSparseVector<uint16_t>, DokSparseVector<int32_t>, DokSparseVector<uint32_t>, DokSparseVector<int64_t>, DokSparseVector<uint64_t>, DokSparseVector<float>, DokSparseVector<double>, DokSparseVector<std::complex<float>>, DokSparseVector<std::complex<double>>>::variant;
};

#endif // MATHPY_VECTOR_DENSE_VECTOR_H
