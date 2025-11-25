#include "alltypes.pybind.h"
#include "server.pybind.h"

PYBIND11_MODULE(pyalltypes, m)
{
    pybind11::module::import("uipc");
    PyBindUipc::registerModule(m, PyBindUipc::Tag_alltypes{});
    PyBindUipc::registerModule(m, PyBindUipc::Tag_server{});
}