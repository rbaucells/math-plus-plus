#include "gtest/gtest.h"
#include "../../../../telemetry.tests.h"

#include "mathpp/implementation/vector/sparse/dok/vector.h"
#include "mathpp/implementation/vector/sparse/dok/operators/compare.h"

TEST(dok_sparse_vector_equality_operator, given_dok_sparse_vectors_should_return_compare_expr) {
    static_assert(std::is_same_v<decltype(std::declval<DokSparseVector<float>>() == std::declval<DokSparseVector<float>>() == std::declval<DokSparseVector<float>>()), DokSparseVectorCompareExpr<DokSparseVector<float>, DokSparseVector<float>, DokSparseVector<float>>>);
}

TEST(dok_sparse_vector_compare, given_3_dok_sparse_vectors_should_return_true) {
    // arrange
    const DokSparseVector<float> a = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45}}};
    const DokSparseVector<double> b = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45}}};
    const DokSparseVector<int> c = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45}}};
    // act
    TelemetryTests::start();
    const bool result = compare(a, b, c);
    TelemetryTests::end();
    // assert
    ASSERT_TRUE(result);
    TelemetryTests::asserts({});
}

TEST(dok_sparse_vector_compare, given_3_dok_sparse_vectors_should_return_false) {
    // arrange
    const DokSparseVector<float> a = {20, {{0, 4}, {5, 6.99}, {10, 10}, {15, -45}}};
    const DokSparseVector<double> b = {20, {{0, 4}, {5, 6.99}, {10, 10}, {15, -45}}};
    const DokSparseVector<int> c = {20, {{0, 4}, {5, 7}, {10, 10}, {15, -45}}};
    // act
    TelemetryTests::start();
    const bool result = compare(a, b, c);
    TelemetryTests::end();
    // assert
    ASSERT_FALSE(result);
    TelemetryTests::asserts({});
}

TEST(dok_sparse_vector_compare, given_3_dok_sparse_vectors_and_precision_should_return_true) {
    // arrange
    const DokSparseVector<float> a = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45.09}}};
    const DokSparseVector<double> b = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45.05}}};
    const DokSparseVector<int> c = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45}}};
    // act
    TelemetryTests::start();
    const bool result = compare(Precision(0.1), a, b, c);
    TelemetryTests::end();
    // assert
    ASSERT_TRUE(result);
    TelemetryTests::asserts({});
}

TEST(dok_sparse_vector_compare, given_3_dok_sparse_vectors_and_precision_should_return_false) {
    // arrange
    const DokSparseVector<float> a = {20, {{0, 4}, {5, 6}, {10, 10.1f}, {15, -45.1}}};
    const DokSparseVector<double> b = {20, {{0, 4}, {5, 6}, {10, 10.1}, {15, -45.05}}};
    const DokSparseVector<int> c = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45}}};
    // act
    TelemetryTests::start();
    const bool result = compare(Precision(0.1), a, b, c);
    TelemetryTests::end();
    // assert
    ASSERT_FALSE(result);
    TelemetryTests::asserts({});
}

TEST(dok_sparse_vector_compare, given_dok_sparse_vectors_of_diff_size_should_return_false) {
    // arrange
    const DokSparseVector<float> a = {19, {{0, 4}, {5, 6}, {10, 10.1f}, {15, -45}}};
    const DokSparseVector<double> b = {20, {{0, 4}, {5, 6}, {10, 10.1}, {15, -45}}};
    // act
    TelemetryTests::start();
    const bool result = compare(a, b);
    TelemetryTests::end();
    // assert
    ASSERT_FALSE(result);
    TelemetryTests::asserts({});
}

TEST(dok_sparse_vector_compare, given_dok_sparse_vectors_of_diff_nnz_should_return_false) {
    // arrange
    const DokSparseVector<float> a = {20, {{0, 4}, {5, 6}, {10, 10.1f}}};
    const DokSparseVector<double> b = {20, {{0, 4}, {5, 6}, {10, 10.1}, {15, -45}}};
    // act
    TelemetryTests::start();
    const bool result = compare(a, b);
    TelemetryTests::end();
    // assert
    ASSERT_FALSE(result);
    TelemetryTests::asserts({});
}

TEST(dok_sparse_vector_equality_operator, given_dok_sparse_vectors_should_return_true) {
    // arrange
    const DokSparseVector<float> a = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45}}};
    const DokSparseVector<double> b = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45}}};
    const DokSparseVector<int> c = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45}}};
    // act
    TelemetryTests::start();
    const bool result = a == b == c;
    TelemetryTests::end();
    // assert
    ASSERT_TRUE(result);
    TelemetryTests::asserts({});
}

TEST(dok_sparse_vector_equality_operator, given_dok_sparse_vectors_should_return_false) {
    // arrange
    const DokSparseVector<float> a = {20, {{0, 4}, {5, 6.99}, {10, 10.}, {15, -45}}};
    const DokSparseVector<double> b = {20, {{0, 4}, {5, 6.99}, {10, 10}, {15, -45}}};
    const DokSparseVector<int> c = {20, {{0, 4}, {5, 7}, {10, 10}, {15, -45}}};
    // act
    const bool result = a == b == c;
    // assert
    ASSERT_FALSE(result);
}

TEST(dok_sparse_vector_equality_operator, given_dok_sparse_vectors_and_precision_should_return_true) {
    // arrange
    const DokSparseVector<float> a = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45.09}}};
    const DokSparseVector<double> b = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45.05}}};
    const DokSparseVector<int> c = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45}}};
    // act
    const bool result = (a == b == c) + Precision(0.1f);
    // assert
    ASSERT_TRUE(result);
}

TEST(dok_sparse_vector_equality_operator, given_dok_sparse_vectors_and_precision_should_return_false) {
    // arrange
    const DokSparseVector<float> a = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45.1}}};
    const DokSparseVector<double> b = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45.05}}};
    const DokSparseVector<int> c = {20, {{0, 4}, {5, 6}, {10, 10}, {15, -45}}};
    // act
    const bool result = (a == b == c) + Precision(0.08f);
    // assert
    ASSERT_FALSE(result);
}

TEST(dok_sparse_vector_equality_operator, given_dok_sparse_vector_of_diff_size_should_return_false) {
    // arrange
    const DokSparseVector<float> a = {19, {{0, 4}, {5, 6}, {10, 10.1f}, {15, -45}}};
    const DokSparseVector<double> b = {20, {{0, 4}, {5, 6}, {10, 10.1}, {15, -45}}};
    // act
    TelemetryTests::start();
    const bool result = a == b;
    TelemetryTests::end();
    // assert
    ASSERT_FALSE(result);
    TelemetryTests::asserts({});
}

TEST(dok_sparse_vector_equality_operator, given_dok_sparse_vector_of_diff_nnz_should_return_false) {
    // arrange
    const DokSparseVector<float> a = {20, {{0, 4}, {5, 6}, {10, 10.1f}}};
    const DokSparseVector<double> b = {20, {{0, 4}, {5, 6}, {10, 10.1}, {15, -45}}};
    // act
    TelemetryTests::start();
    const bool result = a == b;
    TelemetryTests::end();
    // assert
    ASSERT_FALSE(result);
    TelemetryTests::asserts({});
}
