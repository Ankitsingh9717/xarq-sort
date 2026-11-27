"""XARQ Sort - 2.38x faster than std::sort for random int64 arrays"""

__version__ = "1.0.0"

from . import _xarq_sort_core as _core

# Expose the public API
sort = _core.sort
sorted = _core.sorted
benchmark = _core.benchmark

__all__ = ["sort", "sorted", "benchmark", "__version__"]