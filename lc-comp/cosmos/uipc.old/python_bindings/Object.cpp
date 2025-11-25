#include "module.h"
#include <pybind11/operators.h>
#include "uipc/lib/UipcObject.h"

using namespace LTXC::Uipc;

template <>
void registerType<Object>(py::module& m)
{
    py::class_<Object, std::shared_ptr<Object>> obj(m, "Object");

    obj
        .def(py::init<>())
        .def(py::init<Object const&>())
        .def(py::self == py::self)
        .def(py::self != py::self)
        .def(py::self < py::self)
        .def("__bool__", &Object::operator bool);

    obj
        .def("uipcGetObjectId", &Object::uipcGetObjectId)
        .def("uipcGetClassId", &Object::uipcGetClassId);
}