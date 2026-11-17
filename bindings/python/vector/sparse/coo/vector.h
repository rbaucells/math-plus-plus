#ifndef MATHPY_VECTOR_DENSE_VECTOR_H
#define MATHPY_VECTOR_DENSE_VECTOR_H

#include <variant>
#include <complex>
#include "mathpp/implementation/vector/sparse/coo/vector.h"

#include <cstdint>

// CooSparseVector of any type
struct Py_CooSparseVector final : std::variant<CooSparseVector<int8_t>, CooSparseVector<uint8_t>, CooSparseVector<int16_t>, CooSparseVector<uint16_t>, CooSparseVector<int32_t>, CooSparseVector<uint32_t>, CooSparseVector<int64_t>, CooSparseVector<uint64_t>, CooSparseVector<float>, CooSparseVector<double>, CooSparseVector<std::complex<float>>, CooSparseVector<std::complex<double>>>, CooSparseVectorLikeBase {
    using std::variant<CooSparseVector<int8_t>, CooSparseVector<uint8_t>, CooSparseVector<int16_t>, CooSparseVector<uint16_t>, CooSparseVector<int32_t>, CooSparseVector<uint32_t>, CooSparseVector<int64_t>, CooSparseVector<uint64_t>, CooSparseVector<float>, CooSparseVector<double>, CooSparseVector<std::complex<float>>, CooSparseVector<std::complex<double>>>::variant;
};

#endif // MATHPY_VECTOR_DENSE_VECTOR_H
