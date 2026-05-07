# pybind11-tutorial

pybind11 を用いて、Python から C++ を呼び出す方法を学ぶための最小構成の tutorial repository です。

---

## この repository で学べること

- pybind11 を用いた Python-C++ interface
- Python extension module の作り方
- NumPy 配列を C++ に渡す方法
- C++ class を Python から使う方法
- C++ function を Python から呼び出す方法
- `pip install -e .` を用いた package 開発

---

## Repository structure

```text
pybind11-tutorial/
├── pyproject.toml
├── setup.py
└── pybind11_tutorial/
    ├── __init__.py
    └── cpp_util/
        ├── add.hpp
        ├── multiply.cpp
        ├── bindings.cpp
        └── view_array.hpp
```

### 各ファイルの役割

- `bindings.cpp`
  - pybind11 binding を記述するファイル

- `add.hpp`
  - tutorial 用の簡単な C++ class

- `multiply.cpp`
  - NumPy array 同士の要素積を計算する関数

- `view_array.hpp`
  - NumPy array を C++ から扱う helper

- `setup.py`
  - extension module の build 設定

- `pyproject.toml`
  - Python package build system の設定

---

## 必要環境

- Python >= 3.10
- NumPy
- C++20 compiler
- pip

---

## Installation

repository を clone:

```bash
git clone https://github.com/<your-account>/pybind11-tutorial.git
cd pybind11-tutorial
```

build tool を更新:

```bash
python -m pip install -U pip setuptools wheel
```

editable mode で install:

```bash
python -m pip install -e .
```

`-e` を付けることで、Python 側の変更が reinstall 無しで反映されます。

---

## Quick test

install 後、以下を実行してください。

```python
import numpy as np
from pybind11_tutorial import cpp_util

x = np.array([1.0, 2.0, 3.0])

add = cpp_util.ADD(10.0)
y = add.add_one(x)

print(y)
```

Expected output:

```text
[11. 12. 13.]
```

---

## この example がやっていること

Python で作成した NumPy array:

```python
x = np.array([1.0, 2.0, 3.0])
```

を pybind11 経由で C++ に渡します。

`ADD` class は各要素に定数を加算し、結果を NumPy array として Python に返します。

Python 側:

```python
add = cpp_util.ADD(10.0)
y = add.add_one(x)
```

C++ 側:

```cpp
py::class_<ADD>(m, "ADD")
    .def(py::init<double>())
    .def("add_one", &ADD::add_one);
```

これによって C++ class `ADD` が Python class として利用可能になります。

---

## Function binding example

`multiply.cpp` では、2つの NumPy array の要素積を計算する関数を定義しています。

Python 側:

```python
x = np.array([1.0, 2.0, 3.0])
y = np.array([10.0, 20.0, 30.0])

z = cpp_util.multiply(x, y)

print(z)
```

Expected output:

```text
[10. 40. 90.]
```

C++ 側:

```cpp
py::array_t<double> multiply(...)
```

のように通常の C++ function を定義し、pybind11 を用いて Python から呼び出せるようにします。

---


---

## 開発時の注意

C++ file を変更した場合は再 install が必要です。

```bash
python -m pip install -e .
```

build cache が壊れた場合は:

```bash
rm -rf build *.egg-info
python -m pip install -e .
```

を試してください。

---

## よくある error

### `Cannot import 'setuptools.build_meta'`

build tool を更新してください。

```bash
python -m pip install -U pip setuptools wheel
```

---

### `use of undeclared identifier 'ADD'`

`bindings.cpp` に:

```cpp
#include "add.hpp"
```

が必要です。

---

### Return type mismatch

NumPy array を返す関数は:

```cpp
py::array_t<double>
```

を return type にする必要があります。

---
