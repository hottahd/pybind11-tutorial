#pragma once

#include "view_array.hpp"

struct ADD
{
  double add_constant;

  ADD(double add_constant_ = 0.0) : add_constant(add_constant_) {};

  py::array_t<double> add_one(const py::array_t<double, py::array::c_style | py::array::forcecast> &x_np)
  {
    auto x = view_array<double>(x_np);

    py::array_t<double> y_np = py::array_t<double>(x.size);
    auto y = view_array<double>(y_np);
    for (size_t idx = 0; idx < x.size; idx++)
    {
      y(idx) = x(idx) + add_constant;
    }
    return y_np;
  }
};