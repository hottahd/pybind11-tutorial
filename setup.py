from pybind11.setup_helpers import Pybind11Extension
from setuptools import find_packages, setup

ext_modules = [
    Pybind11Extension(
        "pybind11_tutorial.cpp_util",
        ["pybind11_tutorial/cpp_util/bindings.cpp"],
        cxx_std=20,
        extra_compile_args=["-O3"],
    ),
]

setup(
    name="pybind11_tutorial",
    use_scm_version={
        "root": ".",
        "relative_to": __file__,
    },
    setup_requires=["setuptools_scm"],
    packages=find_packages(
        include=["pybind11_tutorial", "pybind11_tutorial.*"]
    ),  # 対象パッケージを指定
    include_package_data=True,
    zip_safe=False,
    ext_modules=ext_modules,
)
