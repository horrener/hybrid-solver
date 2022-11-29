#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "../core/analyze.cpp"

#include <chrono>
#include <iostream>

namespace py = pybind11;

PYBIND11_MODULE(py_hybrid_solver, m) {
    m.def("analyze_ft", &core::analyze_ft);
    m.def("analyze_et", &core::analyze_et);
}