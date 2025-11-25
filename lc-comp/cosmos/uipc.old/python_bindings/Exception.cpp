#include "module.h"
#include "uipc/lib/UipcException.h"

using namespace LTXC::Uipc;

template <>
void registerType<std::exception>(py::module& m)
{
    py::register_exception<CommsException>(m, "CommsException");
    py::register_exception<NotImplementedException>(m, "NotImplementedException");
    py::register_exception<RemoteException>(m, "RemoteException");
}