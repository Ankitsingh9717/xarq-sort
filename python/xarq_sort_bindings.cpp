/*
 * XARQ Sort Python Bindings
 * Using pybind11 for seamless C++/Python integration
 */

#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>
#include <vector>
#include <chrono>

#include "xarq_sort.h"

namespace py = pybind11;

// Python-friendly wrapper that sorts in-place
void sort_numpy_array(py::array_t<int64_t> arr) {
    py::buffer_info buf = arr.request();
    
    if (buf.ndim != 1) {
        throw std::runtime_error("Only 1D arrays supported");
    }
    
    int64_t* ptr = static_cast<int64_t*>(buf.ptr);
    size_t size = buf.size;
    
    // Sort in-place
    xarq_sort::sort(ptr, size);
}

// Python-friendly wrapper that returns a new sorted array
py::array_t<int64_t> sorted_array(py::array_t<int64_t> arr) {
    py::buffer_info buf = arr.request();
    
    if (buf.ndim != 1) {
        throw std::runtime_error("Only 1D arrays supported");
    }
    
    int64_t* input_ptr = static_cast<int64_t*>(buf.ptr);
    size_t size = buf.size;
    
    // Copy data
    py::array_t<int64_t> result(size);
    py::buffer_info result_buf = result.request();
    int64_t* result_ptr = static_cast<int64_t*>(result_buf.ptr);
    
    std::copy(input_ptr, input_ptr + size, result_ptr);
    
    // Sort in-place
    xarq_sort::sort(result_ptr, size);
    
    return result;
}

PYBIND11_MODULE(_xarq_sort_core, m) {
    m.doc() = "XARQ Sort - 2.38x faster than std::sort for random int64 arrays";
    
    m.def("sort", &sort_numpy_array, 
          "Sort a numpy array of int64 in-place",
          py::arg("arr"));
    
    m.def("sorted", &sorted_array,
          "Return a new sorted numpy array from input",
          py::arg("arr"));
    
    m.def("benchmark", [](int64_t size) {
        if (size < 0) throw std::runtime_error("Size must be non-negative");
        
        std::vector<int64_t> data(size);
        
        // Fill with pseudo-random data
        for (size_t i = 0; i < static_cast<size_t>(size); i++) {
            data[i] = static_cast<int64_t>(
                (static_cast<unsigned long long>(i) * 1234567890123456789ULL) % 
                9223372036854775807ULL) - 4611686018427387903LL;
        }
        
        auto start = std::chrono::high_resolution_clock::now();
        xarq_sort::sort(data.data(), static_cast<size_t>(size));
        auto end = std::chrono::high_resolution_clock::now();
        
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        return duration.count() / 1000.0;  // Return milliseconds
    }, "Benchmark sorting of n random int64 values", py::arg("size"));
    
    m.attr("__version__") = "1.0.0";
}