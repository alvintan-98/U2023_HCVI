#include "module.h"
#include <mutex>

template <>
void registerType<std::mutex>(py::module& m)
{
    py::class_<std::mutex> obj(m, "Mutex");

    py::class_<std::lock_guard<std::mutex>> lockObj(m, "MutexLockGuard");

    lockObj
        .def(py::init<std::mutex&>());
}
