#pragma once
#include <pybind11/stl.h>

namespace py = pybind11;

namespace LTXC { namespace Uipc {
    class Comms;
    class RemoteServer;
    class LocalServer;
    class ServerInputComms;
    class Client;
    class Object;
    struct ObjectReference;
    class Servant;
    class Exception;
}}

template <class T>
void registerType(py::module&);
