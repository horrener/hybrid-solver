#include <pybind11/pybind11.h>
#include <chrono>
#include <iostream>

double calc() {
    double sum = 0;
    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
    for (size_t i = 0; i <= 50000000; i++)
        sum += 1;
    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    std::cout << "Time difference = " << std::chrono::duration_cast<std::chrono::milliseconds>(end - begin).count() << std::endl;
    return sum;
}

namespace py = pybind11;

PYBIND11_MODULE(example, m) {
    m.def("calc", &calc);
}