from mathpy import *
import numpy
import pytest

from .simple_coo_sparse_vector_like import SimpleCooSparseVectorLike
from .... import telemetry_tests


def test_test():
    a = CooSparseVector(numpy.dtypes.Int32DType(), 5, [(2, 1), (4, 3)])
    b = CooSparseVectorView(a, 5, 0)

    c = b.get(0)
    d = b.get(1)
    e = b.get(2)
    f = b.get(3)
    g = b.get(4)

    h = b.indices()
    i = b.values()

    j = h[0]
    k = h[1]
    l = i[0]
    m = i[1]

    for ind in h:
        n = ind

    for val in i:
        o = val