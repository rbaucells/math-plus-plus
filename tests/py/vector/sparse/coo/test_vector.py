from mathpy import *
import numpy
import pytest

from .simple_coo_sparse_vector_like import SimpleCooSparseVectorLike
from .... import telemetry_tests


def test_CooSparseVector_default_constructor():
    # act
    telemetry_tests.start()
    a = CooSparseVector(numpy.dtypes.Float32DType())
    telemetry_tests.end()
    # assert
    assert a.n() == 0
    assert a.nnz() == 0
    assert a.dtype() == numpy.dtypes.Float32DType()
    assert not a.is_complex()
    telemetry_tests.asserts(TelemetryStats(move_constructs=1))
    # TODO: Check if values and indices are None/nullptr


def test_CooSparseVector_sized_constructor():
    # act
    telemetry_tests.start()
    a = CooSparseVector(numpy.dtypes.Int32DType(), 4)
    telemetry_tests.end()
    # assert
    assert a.n() == 4
    assert a.nnz() == 0
    assert a.dtype() == numpy.dtypes.Int32DType()
    assert not a.is_complex()
    telemetry_tests.asserts(TelemetryStats(move_constructs=1))
    # TODO: Check if values and indices are not None/nullptr

    # act
    telemetry_tests.start()
    b = CooSparseVector(numpy.dtypes.Int32DType(), 4, 3)
    telemetry_tests.end()
    # assert
    assert b.n() == 4
    assert b.nnz() == 3
    assert b.dtype() == numpy.dtypes.Int32DType()
    assert not b.is_complex()
    telemetry_tests.asserts(TelemetryStats(allocations=1, move_constructs=1))
    # TODO: Check if values and indices are not None/nullptr


def test_CooSparseVector_initializer_list_constructor():
    # arrange
    expected = CooSparseVector(numpy.dtypes.Float32DType(), 7)
    expected.set(1, 2)
    expected.set(3, 4)
    expected.set(5, 6)
    # act
    telemetry_tests.start()
    a = CooSparseVector(numpy.dtypes.Float32DType(), 7, [(2, 1), (4, 3), (6, 5)])
    telemetry_tests.end()
    # assert
    assert compare(a, expected)
    telemetry_tests.asserts(TelemetryStats(allocations=1, move_constructs=1))


def test_CooSparseVector_range_constructor():
    # arrange
    rng = [(1.5, 0), (3.5, 2), (5.5, 4)]
    expected = CooSparseVector(numpy.dtypes.Float64DType(), 6)
    expected.set(0, 1.5)
    expected.set(2, 3.5)
    expected.set(4, 5.5)
    # act
    telemetry_tests.start()
    a = CooSparseVector(numpy.dtypes.Float64DType(), 6, rng)
    telemetry_tests.end()
    # assert
    assert compare(a, expected)
    telemetry_tests.asserts(TelemetryStats(allocations=1, move_constructs=1))


def test_CooSparseVector_copy_constructor_from_same_type():
    # arrange
    expected = CooSparseVector(numpy.dtypes.Float32DType(), 6, [(2, 1), (4, 3)])
    # act
    telemetry_tests.start()
    b = CooSparseVector.copy(expected)
    telemetry_tests.end()
    # assert
    assert b.n() == 6
    assert b.nnz() == 2
    assert b.dtype() == numpy.dtypes.Float32DType()
    assert not b.is_complex()
    assert compare(b, expected)
    telemetry_tests.asserts(TelemetryStats(copy_constructs=1, allocations=1, move_constructs=1))


def test_CooSparseVector_copy_constructor_from_diff_type():
    # arrange
    expected = CooSparseVector(numpy.dtypes.Int32DType(), 6, [(2, 1), (4, 3)])
    # act
    telemetry_tests.start()
    b = CooSparseVector.copy(numpy.dtypes.Complex128DType(), expected)
    telemetry_tests.end()
    # assert
    assert b.n() == 6
    assert b.nnz() == 2
    assert b.dtype() == numpy.dtypes.Complex128DType()
    assert b.is_complex()
    assert compare(b, expected)
    telemetry_tests.asserts(TelemetryStats(copy_constructs=1, allocations=1, move_constructs=1))


def test_CooSparseVector_copy_constructor_from_like():
    # arrange
    expected = SimpleCooSparseVectorLike(6, [(2, 1), (4, 3)])
    expected_vector = CooSparseVector(numpy.dtypes.Float32DType(), 6)
    expected_vector.set(1, 2)
    expected_vector.set(3, 4)
    # act
    telemetry_tests.start()
    b = CooSparseVector.copy(expected)
    telemetry_tests.end()
    # assert
    assert b.n() == 6
    assert b.nnz() == 2
    assert compare(b, expected_vector)
    telemetry_tests.asserts(TelemetryStats(copy_constructs=1, allocations=1, move_constructs=1))


def test_CooSparseVector_move_constructor():
    # arrange
    a = CooSparseVector(numpy.dtypes.Float64DType(), 6, [(2, 1), (4, 3)])
    expected = CooSparseVector(numpy.dtypes.Float64DType(), 6, [(2, 1), (4, 3)])
    # act
    telemetry_tests.start()
    b = CooSparseVector.move(a)
    telemetry_tests.end()
    # assert
    assert a.n() == 0
    assert a.nnz() == 0
    # TODO: Assert a.values() and a.indices() are None/nullptr
    assert b.n() == 6
    assert b.nnz() == 2
    assert compare(b, expected)
    telemetry_tests.asserts(TelemetryStats(move_constructs=1))


def test_CooSparseVector_as_type():
    # arrange
    expected = CooSparseVector(numpy.dtypes.Float32DType(), 6, [(numpy.float32(2.5), 1), (numpy.float32(4.21), 3)])
    # act
    telemetry_tests.start()
    result1 = expected.as_type(numpy.dtypes.Float64DType())
    telemetry_tests.end()
    # assert
    assert result1.n() == 6
    assert result1.nnz() == 2
    assert result1.dtype() == numpy.dtypes.Float64DType()
    assert compare(result1, expected)
    telemetry_tests.asserts(TelemetryStats(copy_constructs=1, allocations=1, move_constructs=1))

    # arrange
    a = CooSparseVector(numpy.dtypes.Int32DType(), 6, [(2, 1), (4, 3)])
    expectedA = CooSparseVector(numpy.dtypes.Int16DType(), 6, [(2, 1), (4, 3)])
    # act
    telemetry_tests.start()
    result2 = a.as_type(numpy.dtypes.Int16DType())
    telemetry_tests.end()
    # assert
    assert result2.n() == 6
    assert result2.nnz() == 2
    assert result2.dtype() == numpy.dtypes.Int16DType()
    assert compare(result2, expectedA)
    telemetry_tests.asserts(TelemetryStats(allocations=1, move_constructs=1))

    # arrange
    c = CooSparseVector(numpy.dtypes.Complex128DType(), 6, [(2.4 - 1j, 1), (-5, 3)])
    epectedC = CooSparseVector(numpy.dtypes.Float32DType(), 6, [(numpy.float32(2.4), 1), (-5, 3)])
    # act
    telemetry_tests.start()
    result3 = c.as_type(numpy.dtypes.Float32DType())
    telemetry_tests.end()
    # assert
    assert result3.n() == 6
    assert result3.nnz() == 2
    assert result3.dtype() == numpy.dtypes.Float32DType()
    assert compare(result3, epectedC)
    telemetry_tests.asserts(TelemetryStats(allocations=1, move_constructs=1))

    # arrange
    d = CooSparseVector(numpy.dtypes.Complex128DType(), 6, [(2.4 - 1j, 1), (-5 + 25j, 3)])
    expectedD = CooSparseVector(numpy.dtypes.Complex64DType(), 6, [(numpy.float32(2.4) - 1j, 1), (-5 + 25j, 3)])
    # act
    telemetry_tests.start()
    result4 = d.as_type(numpy.dtypes.Complex64DType())
    telemetry_tests.end()
    # assert
    assert result4.n() == 6
    assert result4.nnz() == 2
    assert result4.dtype() == numpy.dtypes.Complex64DType()
    assert compare(result4, expectedD)
    telemetry_tests.asserts(TelemetryStats(allocations=1, move_constructs=1))


def test_CooSparseVector_get():
    # arrange
    a = CooSparseVector(numpy.dtypes.Float32DType(), 5, [(2, 1), (4, 3)])
    # act
    telemetry_tests.start()
    val = a.get(3)
    telemetry_tests.end()
    # assert
    assert val == 4
    telemetry_tests.asserts(TelemetryStats())

    # arrange
    b = CooSparseVector(numpy.dtypes.Float32DType(), 5, [(2, 1), (4, 3)])
    # act
    telemetry_tests.start()
    val_zero = b.get(2)
    telemetry_tests.end()
    # assert
    assert val_zero == 0
    telemetry_tests.asserts(TelemetryStats())

    # arrange
    c = CooSparseVector(numpy.dtypes.Float32DType(), 5, [(2, 1), (4, 3)])
    # act / assert
    telemetry_tests.start()
    with pytest.raises(ValueError):
        c.get(5)
    telemetry_tests.end()
    telemetry_tests.asserts(TelemetryStats())


def test_CooSparseVector_set():
    # arrange
    a = CooSparseVector(numpy.dtypes.Float32DType(), 5, [(1, 0), (2, 2), (4, 3)])
    # act
    telemetry_tests.start()
    a.set(3, 67)
    telemetry_tests.end()
    # assert
    assert a.get(3) == 67
    indices = a.indices()
    values = a.values()
    assert indices[0] == 0
    assert indices[1] == 2
    assert indices[2] == 3
    assert values[0] == 1
    assert values[1] == 2
    assert values[2] == 67
    telemetry_tests.asserts(TelemetryStats())

    # arrange
    b = CooSparseVector(numpy.dtypes.Float32DType(), 5, [(2, 1), (4, 3)])
    # act
    telemetry_tests.start()
    b.set(2, 67)
    telemetry_tests.end()
    # assert
    assert b.nnz() == 3
    assert b.get(2) == 67
    indices = b.indices()
    values = b.values()
    assert indices[0] == 1
    assert indices[1] == 2
    assert indices[2] == 3
    assert values[0] == 2
    assert values[1] == 67
    assert values[2] == 4
    telemetry_tests.asserts(TelemetryStats(allocations=2, deallocations=2))

    # arrange
    c = CooSparseVector(numpy.dtypes.Float32DType(), 5, [(1, 0), (2, 1), (4, 3)])
    # act
    telemetry_tests.start()
    c.set(1, 0)
    telemetry_tests.end()
    # assert
    assert c.nnz() == 2
    assert c.get(1) == 0
    indices = c.indices()
    values = c.values()
    assert indices[0] == 0
    assert indices[1] == 3
    assert values[0] == 1
    assert values[1] == 4
    telemetry_tests.asserts(TelemetryStats(allocations=2, deallocations=2))

    # arrange
    d = CooSparseVector(numpy.dtypes.Float32DType(), 5, [(2, 1), (4, 3)])
    # act
    telemetry_tests.start()
    d.set(2, 0)
    telemetry_tests.end()
    # assert
    assert d.nnz() == 2
    indices = d.indices()
    values = d.values()
    assert indices[0] == 1
    assert indices[1] == 3
    assert values[0] == 2
    assert values[1] == 4
    telemetry_tests.asserts(TelemetryStats())

    # arrange
    e = CooSparseVector(numpy.dtypes.Float32DType(), 5)
    # act / assert
    telemetry_tests.start()
    with pytest.raises(ValueError):
        e.set(5, 67)
    telemetry_tests.end()
    telemetry_tests.asserts(TelemetryStats())


def test_CooSparseVector_reshape():
    # arrange
    a = CooSparseVector(numpy.dtypes.Float32DType(), 5, [(1, 0), (2, 2), (4, 3)])
    expected1 = CooSparseVector(numpy.dtypes.Float32DType(), 3, [(1, 0), (2, 2)])
    # act
    before_values = a.values()
    before_indices = a.indices()
    telemetry_tests.start()
    a.reshape(3, True)
    telemetry_tests.end()
    # assert
    assert compare(a, expected1)
    telemetry_tests.asserts(TelemetryStats(allocations=2, deallocations=2))
    # arrange
    b = CooSparseVector(numpy.dtypes.Float32DType(), 5, [(1, 0), (2, 2), (4, 3)])
    expected2 = CooSparseVector(numpy.dtypes.Float32DType(), 3, [(1, 0), (2, 2)])
    # act
    before_values = b.values()
    before_indices = b.indices()
    telemetry_tests.start()
    b.reshape(3, False)
    telemetry_tests.end()
    after_values = b.values()
    after_indices = b.indices()
    # assert
    assert compare(b, expected2)
    assert after_values[2] == 4
    assert after_indices[2] == 3
    telemetry_tests.asserts(TelemetryStats())
    # arrange
    c = CooSparseVector(numpy.dtypes.Float32DType(), 5, [(1, 0), (2, 2), (4, 3)])
    expected3 = CooSparseVector(numpy.dtypes.Float32DType(), 7, [(1, 0), (2, 2), (4, 3)])
    # act
    before_values = c.values()
    before_indices = c.indices()
    telemetry_tests.start()
    c.reshape(7, True)
    telemetry_tests.end()
    # assert
    assert compare(c, expected3)
    telemetry_tests.asserts(TelemetryStats())


def test_CooSparseVector_nnz():
    # arrange
    a = CooSparseVector(numpy.dtypes.Float32DType(), 5, [(2, 1), (4, 3)])
    # act
    telemetry_tests.start()
    nnz = a.nnz()
    telemetry_tests.end()
    # assert
    assert nnz == 2
    telemetry_tests.asserts(TelemetryStats())


def test_CooSparseVector_n():
    # arrange
    a = CooSparseVector(numpy.dtypes.Float32DType(), 5, [(2, 1), (4, 3)])
    # act
    telemetry_tests.start()
    n = a.n()
    telemetry_tests.end()
    # assert
    assert n == 5
    telemetry_tests.asserts(TelemetryStats())


def test_CooSparseVector_values():
    # arrange
    a = CooSparseVector(numpy.dtypes.Int32DType(), 5, [(2, 1), (4, 3)])
    # act
    telemetry_tests.start()
    values = a.values()
    telemetry_tests.end()
    # assert
    assert values is not None
    assert values[0] == 2
    values[0] = 67
    assert a.get(1) == 67
    telemetry_tests.asserts(TelemetryStats())


def test_CooSparseVector_indices():
    # arrange
    a = CooSparseVector(numpy.dtypes.Int32DType(), 5, [(2, 1), (4, 3)])
    # act
    telemetry_tests.start()
    indices = a.indices()
    telemetry_tests.end()
    # assert
    assert indices is not None
    assert indices[0] == 1
    indices[0] = 0
    assert a.get(0) == 2
    telemetry_tests.asserts(TelemetryStats())


def test_CooSparseVector_values():
    # arrange
    a = CooSparseVector(numpy.dtypes.Int32DType(), 5, [(2, 1), (4, 3)])
    # act
    telemetry_tests.start()
    values = a.values()
    telemetry_tests.end()
    # assert
    assert values[0] == 2
    assert values[1] == 4
    values[1] = 67
    assert a.get(3) == 67
    telemetry_tests.asserts(TelemetryStats())


def test_CooSparseVector_indices():
    # arrange
    a = CooSparseVector(numpy.dtypes.Int32DType(), 5, [(2, 1), (4, 3)])
    # act
    telemetry_tests.start()
    indices = a.indices()
    telemetry_tests.end()
    # assert
    assert indices[0] == 1
    assert indices[1] == 3
    indices[1] = 67
    assert a.indices()[1] == 67
    telemetry_tests.asserts(TelemetryStats())


def test_CooSparseVector_is_complex():
    # arrange
    a = CooSparseVector(numpy.dtypes.Float32DType(), 3)
    # act
    a_complex = a.is_complex()
    # assert
    assert not a_complex
    # arrange
    b = CooSparseVector(numpy.dtypes.Complex64DType(), 3)
    # act
    b_complex = b.is_complex()
    # assert
    assert b_complex