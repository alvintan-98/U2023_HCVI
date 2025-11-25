#include "module.h"
#include <pybind11/operators.h>
#include "uipc/lib/UipcObjectReference.h"

using namespace LTXC::Uipc;

template <>
void registerType<ObjectReference>(py::module& m)
{
    py::class_<ObjectReference, std::shared_ptr<ObjectReference>> obj(m, "ObjectReference");

    obj
        .def(py::self == py::self)
        .def(py::self != py::self)
        .def(py::self < py::self);

    obj
        .def_readonly("ipAddress", &ObjectReference::ipAddress)
        .def_readonly("pid", &ObjectReference::pid)
        .def_readonly("classId", &ObjectReference::classId)
        .def_readonly("objectId", &ObjectReference::objectId);
}
