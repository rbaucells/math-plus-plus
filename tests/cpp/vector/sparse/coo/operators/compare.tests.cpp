#include "gtest/gtest.h"
#include "../../../../telemetry.tests.h"

#include "mathpp/implementation/vector/sparse/coo/vector.h"
#include "mathpp/implementation/vector/sparse/coo/operators/compare.h"

TEST(coo_sparse_vector_equality_operator, given_coo_sparse_vectors_should_return_compare_expr) {
    static_assert(std::is_same_v<decltype(std::declval<CooSparseVector<float>>() == std::declval<CooSparseVector<float>>() == std::declval<CooSparseVector<float>>()), CooSparseVectorCompareExpr<CooSparseVector<float>, CooSparseVector<float>, CooSparseVector<float>>>);
}

TEST(coo_sparse_vector_compare, given_3_coo_sparse_vectors_should_return_true) {
    // arrange
    const CooSparseVector<float> a = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45}}};
    const CooSparseVector<double> b = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45}}};
    const CooSparseVector<int> c = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45}}};
    // act
    TelemetryTests::start();
    const bool result = compare(a, b, c);
    TelemetryTests::end();
    // assert
    ASSERT_TRUE(result);
    TelemetryTests::asserts({});
}

TEST(coo_sparse_vector_compare, given_3_coo_sparse_vectors_should_return_false) {
    // arrange
    const CooSparseVector<float> a = {20, {{0, 4}, {5, 6.99}, {10, 10}, {15, -45}}};
    const CooSparseVector<double> b = {20, {{0, 4}, {5, 6.99}, {10, 10}, {15, -45}}};
    const CooSparseVector<int> c = {20, {{0, 4}, {5, 7}, {10, 10}, {15, -45}}};
    // act
    TelemetryTests::start();
    const bool result = compare(a, b, c);
    TelemetryTests::end();
    // assert
    ASSERT_FALSE(result);
    TelemetryTests::asserts({});
}

TEST(coo_sparse_vector_compare, given_3_coo_sparse_vectors_and_precision_should_return_true) {
    // arrange
    const CooSparseVector<float> a = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45.09}}};
    const CooSparseVector<double> b = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45.05}}};
    const CooSparseVector<int> c = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45}}};
    // act
    TelemetryTests::start();
    const bool result = compare(Precision(0.1), a, b, c);
    TelemetryTests::end();
    // assert
    ASSERT_TRUE(result);
    TelemetryTests::asserts({});
}

TEST(coo_sparse_vector_compare, given_3_coo_sparse_vectors_and_precision_should_return_false) {
    // arrange
    const CooSparseVector<float> a = {20, {{0, 4}, {5, 6}, {10, 10.1f}, {15, -45.1}}};
    const CooSparseVector<double> b = {20, {{0, 4}, {5, 6}, {10, 10.1}, {15, -45.05}}};
    const CooSparseVector<int> c = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45}}};
    // act
    TelemetryTests::start();
    const bool result = compare(Precision(0.1), a, b, c);
    TelemetryTests::end();
    // assert
    ASSERT_FALSE(result);
    TelemetryTests::asserts({});
}

TEST(coo_sparse_vector_compare, given_coo_sparse_vectors_of_diff_size_should_return_false) {
    // arrange
    const CooSparseVector<float> a = {19, {{0, 4}, {5, 6}, {10, 10.1f}, {15, -45}}};
    const CooSparseVector<double> b = {20, {{0, 4}, {5, 6}, {10, 10.1}, {15, -45}}};
    // act
    TelemetryTests::start();
    const bool result = compare(a, b);
    TelemetryTests::end();
    // assert
    ASSERT_FALSE(result);
    TelemetryTests::asserts({});
}

TEST(coo_sparse_vector_compare, given_coo_sparse_vectors_of_diff_nnz_should_return_false) {
    // arrange
    const CooSparseVector<float> a = {20, {{0, 4}, {5, 6}, {10, 10.1f}}};
    const CooSparseVector<double> b = {20, {{0, 4}, {5, 6}, {10, 10.1}, {15, -45}}};
    // act
    TelemetryTests::start();
    const bool result = compare(a, b);
    TelemetryTests::end();
    // assert
    ASSERT_FALSE(result);
    TelemetryTests::asserts({});
}

TEST(coo_sparse_vector_equality_operator, given_coo_sparse_vectors_should_return_true) {
    // arrange
    const CooSparseVector<float> a = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45}}};
    const CooSparseVector<double> b = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45}}};
    const CooSparseVector<int> c = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45}}};
    // act
    TelemetryTests::start();
    const bool result = a == b == c;
    TelemetryTests::end();
    // assert
    ASSERT_TRUE(result);
    TelemetryTests::asserts({});
}

TEST(coo_sparse_vector_equality_operator, given_coo_sparse_vectors_should_return_false) {
    // arrange
    const CooSparseVector<float> a = {20, {{0, 4}, {5, 6.99}, {10, 10.}, {15, -45}}};
    const CooSparseVector<double> b = {20, {{0, 4}, {5, 6.99}, {10, 10}, {15, -45}}};
    const CooSparseVector<int> c = {20, {{0, 4}, {5, 7}, {10, 10}, {15, -45}}};
    // act
    const bool result = a == b == c;
    // assert
    ASSERT_FALSE(result);
}

TEST(coo_sparse_vector_equality_operator, given_coo_sparse_vectors_and_precision_should_return_true) {
    // arrange
    const CooSparseVector<float> a = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45.09}}};
    const CooSparseVector<double> b = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45.05}}};
    const CooSparseVector<int> c = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45}}};
    // act
    const bool result = (a == b == c) + Precision(0.1f);
    // assert
    ASSERT_TRUE(result);
}

TEST(coo_sparse_vector_equality_operator, given_coo_sparse_vectors_and_precision_should_return_false) {
    // arrange
    const CooSparseVector<float> a = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45.1}}};
    const CooSparseVector<double> b = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45.05}}};
    const CooSparseVector<int> c = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45}}};
    // act
    const bool result = (a == b == c) + Precision(0.08f);
    // assert
    ASSERT_FALSE(result);
}

TEST(coo_sparse_vector_equality_operator, given_coo_sparse_vector_of_diff_size_should_return_false) {
    // arrange
    const CooSparseVector<float> a = {19, {{0, 4}, {5, 6}, {10, 10.1f}, {15, -45}}};
    const CooSparseVector<double> b = {20, {{0, 4}, {5, 6}, {10, 10.1}, {15, -45}}};
    // act
    TelemetryTests::start();
    const bool result = a == b;
    TelemetryTests::end();
    // assert
    ASSERT_FALSE(result);
    TelemetryTests::asserts({});
}

TEST(coo_sparse_vector_equality_operator, given_coo_sparse_vector_of_diff_nnz_should_return_false) {
    // arrange
    const CooSparseVector<float> a = {20, {{0, 4}, {5, 6}, {10, 10.1f}}};
    const CooSparseVector<double> b = {20, {{0, 4}, {5, 6}, {10, 10.1}, {15, -45}}};
    // act
    TelemetryTests::start();
    const bool result = a == b;
    TelemetryTests::end();
    // assert
    ASSERT_FALSE(result);
    TelemetryTests::asserts({});
}
