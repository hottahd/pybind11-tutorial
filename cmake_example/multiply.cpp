#include "view_array.hpp"

py::array_t<double> multiply(const py::array_t<double, py::array::c_style | py::array::forcecast> &x_np, const py::array_t<double, py::array::c_style | py::array::forcecast> &y_np)
{
    auto x = view_array<double>(x_np);
    auto y = view_array<double>(y_np);

    py::array_t<double> z_np = py::array_t<double>(x.size);
    auto z = view_array<double>(z_np);
    for (size_t idx = 0; idx < x.size; idx++)
    {
        z(idx) = x(idx) * y(idx);
    }
    return z_np;
}

PYBIND11_MODULE(cmake_util, m)

{
    m.doc() = "Minimal pybind11 example built with CMake";
    m.def("multiply", &multiply, "Multiply two NumPy arrays");
}