#include "module.h"
#include "uipc/lib/UipcClient.h"

using namespace LTXC::Uipc;

template <>
void registerType<Client>(py::module& m)
{
    py::class_<Client, Object, std::shared_ptr<Client>> obj(m, "Client");

    obj
        .def(py::init<>())
        .def(py::init<Object const&>())
        .def(py::init<Client const&>());

    obj
        .def("uipcDestroy", &Client::uipcDestroy)
        .def("uipcPing", &Client::uipcPing)
        .def("uipcGetInterfaceMethods", &Client::uipcGetInterfaceMethods);
}
