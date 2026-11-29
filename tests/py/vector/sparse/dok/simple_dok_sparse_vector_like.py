import collections.abc
import typing
from typing import Any

import numpy
from mathpy import *


class SimpleDokSparseVectorLike(DokSparseVectorLike):
    def __init__(self, n: int, data: list[tuple[int, Any]]) -> None:
        super().__init__()
        self.n_ = n
        self.nnz_ = len(data)
        self.map_: dict[int, Any] = {}

        for pair in data:
            self.map_[pair[0]] = pair[1]

        self.dtype_ = detail.get_sequence_info_pairs(data)[0]

    def map(self):
        return self.map_

    def dtype(self) -> numpy.dtype[typing.Any]:
        return self.dtype_

    def get(self, i: typing.SupportsInt | typing.SupportsIndex) -> int | float | complex | numpy.number:
        if i >= self.n_ or i < 0:
            raise IndexError()

        return self.map_.get(i, 0)

    def is_complex(self) -> bool:
        return self.dtype_ == numpy.dtypes.Complex64DType or self.dtype_ == numpy.dtypes.Complex128DType

    def n(self) -> int:
        return self.n_

    def nnz(self) -> int:
        return self.nnz_

    def set(self, i: typing.SupportsInt | typing.SupportsIndex, v: int | float | complex | numpy.number) -> None:
        if i >= self.n_ or i < 0:
            raise IndexError()

        self.map_[i] = v
