#include "module.h"
#include "uipc/lib/UipcRemoteServer.h"

using namespace LTXC::Uipc;

template <>
void registerType<RemoteServer>(py::module& m)
{
    py::class_<RemoteServer, Comms, std::shared_ptr<RemoteServer>> obj(m, "RemoteServer");

    obj
        .def(py::init<>())
        .def(py::init<std::string const&>())
        .def(py::init<std::string const&, std::string const&>())
        .def(py::init<std::string const&, uint16_t>())
        .def(py::init<RemoteServer const&>());

    obj
        .def("getNamedObject", &RemoteServer::getNamedObject)
        .def("writeMethodCall", &RemoteServer::writeMethodCall)
        .def("destroyObject", &RemoteServer::destroyObject)
        .def("checkExceptions", &RemoteServer::checkExceptions)
        .def("resetBuffers", &RemoteServer::resetBuffers);
}
