import collections.abc
import typing
from typing import Any

import numpy
from mathpy import *


class SimpleCooSparseVectorLike(CooSparseVectorLike):
    def __init__(self, n: int, data: list[tuple[int, Any]]) -> None:
        super().__init__()
        self.n_ = n
        self.nnz_ = len(data)
        self.values_: list[Any] = [value for _, value in data]
        self.indices_: list[int] = [index for index, _ in data]
        self.dtype_ = detail.get_sequence_info_pairs(data)[0]

    def dtype(self) -> numpy.dtype[typing.Any]:
        return self.dtype_

    def get(self, i: typing.SupportsInt | typing.SupportsIndex) -> int | float | complex | numpy.number:
        if i >= self.n_ or i < 0:
            raise IndexError()

        for j in range(self.nnz_):
            if self.indices_[j] == i:
                return self.values_[j]

        return 0

    def indices(self) -> collections.abc.Sequence:
        return self.indices_

    def is_complex(self) -> bool:
        return self.dtype_ == numpy.dtypes.Complex64DType or self.dtype_ == numpy.dtypes.Complex128DType

    def n(self) -> int:
        return self.n_

    def nnz(self) -> int:
        return self.nnz_

    def set(self, i: typing.SupportsInt | typing.SupportsIndex, v: int | float | complex | numpy.number) -> None:
        if i >= self.n_ or i < 0:
            raise IndexError()

        for j in range(self.nnz_):
            if self.indices_[j] == i:
                if compare(v, 0):
                    del self.indices_[j]
                    del self.values_[j]
                    self.nnz_ -= 1
                else:
                    self.values_[j] = v
                return

        if not compare(v, 0):
            self.indices_.append(i)
            self.values_.append(v)
            self.nnz_ += 1

    def values(self) -> collections.abc.Sequence:
        return self.values_