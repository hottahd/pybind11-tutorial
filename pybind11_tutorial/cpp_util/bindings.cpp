#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>
#include "add.hpp"
#include "multiply.hpp"
#include <string>

namespace py = pybind11;

PYBIND11_MODULE(cpp_util, m)
{
    // clang-format off
  py::class_<ADD>(m, "ADD", R"doc(
  ADD class for adding a constant to an array.

  Parameters
  ----------
  add_constant : double
      The constant to add to the array.
    )doc")
      .def(py::init<double>())
      .def("add_one", &ADD::add_one, R"doc(
      Add the constant to each element of the input array.

      Parameters
      ----------
      x_np : numpy.ndarray
          The input array.

      Returns
      -------
      numpy.ndarray
          The array with the constant added to each element.
      )doc");
    // clang-format on

    m.def("multiply", &multiply, R"doc(
    Multiply two arrays element-wise.
    Parameters
    ----------
    x_np : numpy.ndarray
        The first input array.
    y_np : numpy.ndarray
        The second input array.
    Returns
    -------
    numpy.ndarray
        The element-wise product of the two input arrays.
    )doc");
}