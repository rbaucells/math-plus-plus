from mathpy import *
import numpy
import pytest

from .... import telemetry_tests

def test_DokSparseVectorView_owner_constructor():
    # arrange
    a = DokSparseVector(numpy.dtypes.Float64DType(), 7, [(0, 1), (2, 2), (5, 3)])
    expected = DokSparseVector(numpy.dtypes.Float64DType(), 3, [(1, 2)])
    # act
    telemetry_tests.start()
    view = DokSparseVectorView(a, 3, 1)
    telemetry_tests.end()
    # assert
    assert view.n() == 3
    assert view.offset() == 1
    assert view.owner() is a
    assert compare(view, expected)
    telemetry_tests.asserts(TelemetryStats())


def test_DokSparseVectorView_get_nonzero():
    # arrange
    a = DokSparseVector(numpy.dtypes.Int64DType(), 7, [(0, 1), (2, 2), (5, 3)])
    view = DokSparseVectorView(a, 3, 1)
    # act
    telemetry_tests.start()
    val = view.get(1)
    telemetry_tests.end()
    # assert
    assert val == 2
    a.set(2, 67)
    assert view.get(1) == 67
    telemetry_tests.asserts(TelemetryStats())


def test_DokSparseVectorView_get_zero():
    # arrange
    a = DokSparseVector(numpy.dtypes.Int64DType(), 7, [(0, 1), (2, 2), (5, 3)])
    view = DokSparseVectorView(a, 3, 1)
    # act
    telemetry_tests.start()
    val = view.get(0)
    telemetry_tests.end()
    # assert
    assert val == 0
    telemetry_tests.asserts(TelemetryStats())


def test_DokSparseVectorView_get_invalid_index():
    # arrange
    a = DokSparseVector(numpy.dtypes.Int64DType(), 7, [(0, 1), (2, 2), (5, 3)])
    view = DokSparseVectorView(a, 3, 1)
    # act / assert
    telemetry_tests.start()
    with pytest.raises(ValueError):
        view.get(3)
    telemetry_tests.end()
    telemetry_tests.asserts(TelemetryStats())


def test_DokSparseVectorView_get_invalid_owner_index():
    # arrange
    a = DokSparseVector(numpy.dtypes.Int64DType(), 4, [(0, 1), (2, 2)])
    view = DokSparseVectorView(a, 3, 2)
    # act / assert
    telemetry_tests.start()
    with pytest.raises(ValueError):
        view.get(2)
    telemetry_tests.end()
    telemetry_tests.asserts(TelemetryStats())


def test_DokSparseVectorView_nnz():
    # arrange
    a = DokSparseVector(numpy.dtypes.Int64DType(), 7, [(0, 1), (2, 2), (5, 3)])
    view = DokSparseVectorView(a, 3, 1)
    # act
    telemetry_tests.start()
    nnz = view.nnz()
    telemetry_tests.end()
    # assert
    assert nnz == 1
    telemetry_tests.asserts(TelemetryStats())


def test_DokSparseVectorView_indices():
    # arrange
    a = DokSparseVector(numpy.dtypes.Int64DType(), 8, [(0, 1), (2, 2), (4, 3), (7, 4)])
    view = DokSparseVectorView(a, 4, 1)
    # act
    telemetry_tests.start()
    indices = view.indices()
    telemetry_tests.end()
    # assert
    assert indices[0] == 1
    assert indices[1] == 3

    expected = 1
    for ind in indices:
        assert ind == expected
        expected += 2
    telemetry_tests.asserts(TelemetryStats())


def test_DokSparseVectorView_values():
    # arrange
    a = DokSparseVector(numpy.dtypes.Int64DType(), 8, [(0, 1), (2, 2), (4, 3), (7, 4)])
    view = DokSparseVectorView(a, 4, 1)
    # act
    telemetry_tests.start()
    values = view.values()
    telemetry_tests.end()
    # assert
    assert values[0] == 2
    assert values[1] == 3

    expected = 2
    for val in values:
        assert val == expected
        expected += 1
    telemetry_tests.asserts(TelemetryStats())


def test_DokSparseVectorView_n():
    # arrange
    a = DokSparseVector(numpy.dtypes.Float32DType(), 7, [(0, 1), (2, 2), (5, 3)])
    view = DokSparseVectorView(a, 3, 1)
    # act
    telemetry_tests.start()
    n = view.n()
    telemetry_tests.end()
    # assert
    assert n == 3
    telemetry_tests.asserts(TelemetryStats())


def test_DokSparseVectorView_offset():
    # arrange
    a = DokSparseVector(numpy.dtypes.Float32DType(), 7, [(0, 1), (2, 2), (5, 3)])
    view = DokSparseVectorView(a, 3, 1)
    # act
    telemetry_tests.start()
    offset = view.offset()
    telemetry_tests.end()
    # assert
    assert offset == 1
    telemetry_tests.asserts(TelemetryStats())


def test_DokSparseVectorView_owner():
    # arrange
    a = DokSparseVector(numpy.dtypes.Complex128DType(), 7, [(0, 1 + 0j), (2, 2 + 3j)])
    view = DokSparseVectorView(a, 3, 1)
    # act
    telemetry_tests.start()
    owner = view.owner()
    telemetry_tests.end()
    # assert
    assert owner is a
    a.set(1, 5)
    assert owner.get(1) == 5
    owner.set(2, 6)
    assert a.get(2) == 6
    telemetry_tests.asserts(TelemetryStats())