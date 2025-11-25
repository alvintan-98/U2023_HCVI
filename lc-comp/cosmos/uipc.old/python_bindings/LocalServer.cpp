#include "module.h"
#include "uipc/lib/UipcLocalServer.h"

using namespace LTXC::Uipc;
using namespace pybind11::literals;

template <>
void registerType<LocalServer>(py::module& m)
{
    py::class_<LocalServer, std::shared_ptr<LocalServer>> obj(m, "LocalServer");
    obj
        .def(py::init<bool>(), "autoShutdown"_a = false);

    obj
        .def("publishService", &LocalServer::publishService)
        .def("requestShutdown", &LocalServer::requestShutdown)
        .def("waitForShutdown", &LocalServer::waitForShutdown, py::call_guard<py::gil_scoped_release>())
        .def("serve", static_cast<void (LocalServer::*)(std::shared_ptr<Servant> const&)>(&LocalServer::serve))
        .def("serve", static_cast<void (LocalServer::*)(std::shared_ptr<Servant> const&, std::string const&)>(&LocalServer::serve))
        .def("getPort", &LocalServer::getPort)
        .def("getNumConnectedClients", &LocalServer::getNumConnectedClients)
        .def("getNamedObject", &LocalServer::getNamedObject)
        .def("getServant", &LocalServer::getServant);

    obj
        .def_static("requestShutdownAllServers", &LocalServer::requestShutdownAllServers)
        .def_static("waitForShutdownAllServers", &LocalServer::waitForShutdownAllServers);
}
