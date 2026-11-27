#!/usr/bin/env python3
"""
XARQ Sort - Setup script for pip install
"""

from setuptools import setup, Extension
from pybind11.setup_helpers import Pybind11Extension, build_ext
import pybind11
import os

# Get directory containing xarq_sort.h
PROJECT_ROOT = os.path.dirname(os.path.abspath(__file__))

ext_modules = [
    Pybind11Extension(
        "xarq_sort._xarq_sort_core",
        ["python/xarq_sort_bindings.cpp"],
        include_dirs=[PROJECT_ROOT],
        extra_compile_args=["-O3", "-std=c++17", "-march=native", "-pthread"],
        language="c++",
    ),
]

setup(
    name="xarq-sort",
    version="1.0.0",
    author="Ankit Singh",
    author_email="ankit@example.com",
    description="XARQ Sort - 2.38x faster than std::sort for random int64 arrays",
    url="https://github.com/ankitsingh/xarq-sort",
    license="MIT",
    python_requires=">=3.8",
    install_requires=["numpy"],
    ext_modules=ext_modules,
    packages=["xarq_sort"],
    package_dir={"": "python"},
    cmdclass={"build_ext": build_ext},
    zip_safe=False,
    classifiers=[
        "Development Status :: 4 - Beta",
        "Intended Audience :: Developers",
        "Operating System :: OS Independent",
        "Programming Language :: C++",
        "Programming Language :: Python :: 3",
        "Programming Language :: Python :: 3.8",
        "Programming Language :: Python :: 3.9",
        "Programming Language :: Python :: 3.10",
        "Programming Language :: Python :: 3.11",
        "Programming Language :: Python :: 3.12",
        "Programming Language :: Python :: Implementation :: CPython",
        "Topic :: Scientific/Engineering",
        "Topic :: Software Development :: Libraries :: Python Modules",
    ],
)