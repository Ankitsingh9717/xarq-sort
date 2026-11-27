class XarqSort < Formula
  desc "High-performance radix sort for int64_t arrays - 2.38x faster than std::sort"
  homepage "https://github.com/ankitsingh/xarq-sort"
  url "https://github.com/ankitsingh/xarq-sort/archive/refs/tags/v1.0.0.tar.gz"
  sha256 "replace_with_actual_sha256_after_first_release"
  license "MIT"
  head "https://github.com/ankitsingh/xarq-sort.git"

  depends_on "cmake" => :build
  depends_on "python@3.14" => :recommended

  def install
    system "cmake", ".", *std_cmake_args
    system "make", "install"
    
    # Build and install Python bindings
    venv = virtualenv_create(libexec, "python3")
    venv.pip_install dependencies + ["numpy"]
    venv.pip_install "."
  end

  test do
    (testpath/"test.cpp").write <<~EOS
      #include <iostream>
      #include "xarq_sort.h"

      int main() {
        int64_t data[] = {5, 2, 9, 1, 5, 6};
        xarq_sort::sort(data, 6);
        
        for (int i = 0; i < 6; i++) {
          if (data[i] != (i < 3 ? i + 1 : i + 2)) return 1;
        }
        std::cout << "Verification: PASS" << std::endl;
        return 0;
      }
    EOS

    system "clang++", "-std=c++17", "-I#{prefix}/include", 
           "test.cpp", "-o", "test"
    system "./test"
  end
end