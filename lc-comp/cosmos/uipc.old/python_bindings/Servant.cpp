#include "module.h"
#include "uipc/lib/UipcServerInputComms.h"
#include "uipc/lib/UipcLocalServer.h"

using namespace LTXC::Uipc;

namespace {
    struct PyServant : Servant
    {
        using Servant::Servant;

        virtual std::vector<uint32_t> uipcGetParentClassIds() const override
        {
            py::gil_scoped_acquire acquire;
            PYBIND11_OVERLOAD_PURE(
                std::vector<uint32_t>,
                Servant,
                uipcGetParentClassIds);
        }

        virtual bool uipcDecodeMethodCall(ServerInputComms* client, uint32_t methodId) override
        {
            py::gil_scoped_acquire acquire;
            PYBIND11_OVERLOAD_PURE(
                bool,
                Servant,
                uipcDecodeMethodCall,
                client, methodId);
        }

        virtual void uipcDestroy() override
        {
            py::gil_scoped_acquire acquire;
            PYBIND11_OVERLOAD(
                void,
                Servant,
                uipcDestroy);
        }
    };
}

template <>
void registerType<Servant>(py::module& m)
{
    py::class_<Servant, PyServant, Object, std::shared_ptr<Servant>> obj(m, "Servant");
    obj
        .def(py::init<>());

    obj
        .def("uipcGetParentClassIds", &Servant::uipcGetParentClassIds)
        .def("uipcDecodeMethodCall", &Servant::uipcDecodeMethodCall)
        .def("uipcDestroy", &Servant::uipcDestroy)
        .def("uipcSetServer", &Servant::uipcSetServer)
        .def("uipcGetServer", &Servant::uipcGetServer, py::return_value_policy::reference_internal)
        .def("uipcGetObjectId", &Servant::uipcGetObjectId);
}
