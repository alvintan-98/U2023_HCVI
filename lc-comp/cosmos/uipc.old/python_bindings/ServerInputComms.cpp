#include "module.h"
#include "uipc/lib/UipcServerInputComms.h"

using namespace LTXC::Uipc;

template <>
void registerType<ServerInputComms>(py::module& m)
{
    py::class_<ServerInputComms, Comms, std::shared_ptr<ServerInputComms>> obj(m, "ServerInputComms");

    obj
        .def("serviceLoop", &ServerInputComms::serviceLoop);
}
