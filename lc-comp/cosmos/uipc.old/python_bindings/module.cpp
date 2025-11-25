#include "module.h"
#include <mutex>

PYBIND11_MODULE(uipc, m)
{
    m.doc() = "Python bindings for Unison IPC";
    registerType<LTXC::Uipc::Comms>(m);
    registerType<LTXC::Uipc::ServerInputComms>(m);
    registerType<LTXC::Uipc::LocalServer>(m);
    registerType<LTXC::Uipc::RemoteServer>(m);
    registerType<LTXC::Uipc::Object>(m);
    registerType<LTXC::Uipc::ObjectReference>(m);
    registerType<LTXC::Uipc::Client>(m);
    registerType<LTXC::Uipc::Servant>(m);
    registerType<std::exception>(m);
    registerType<std::mutex>(m);
}