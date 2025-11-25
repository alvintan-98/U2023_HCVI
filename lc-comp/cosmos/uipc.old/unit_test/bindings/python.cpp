#include "alltypes.pybind.h"

namespace py = pybind11;
/*
namespace {
    // Do some magic to keep the callback python object alive
    // We increase the python ref count (Py_INCREF)
    // A better solution would also properly do a DECREF while holding the
    // global interpreter lock when the shared_ptr is destroyed.
    // See https://github.com/pybind/pybind11/issues/1389 for details.
    Upi::UnisonSession StartUnisonSessionWrapper(
        std::shared_ptr<Upi::NotificationsCallbackServant> Callback,
        const std::string&                                 Hostname,
        const std::string&                                 Username,
        const std::string&                                 Password)
    {
        if (Callback)
        {
            py::object pyobj = py::cast(Callback);
            PyObject*  pyptr = pyobj.ptr();
            Py_INCREF(pyptr);
        }

        return Upi::StartUnisonSession(Callback, Hostname, Username, Password);
    }
}*/

LTXC::Uipc::RemoteServer& getServer()
{
    static LTXC::Uipc::RemoteServer instance {"", "uipc_unittest_alltypes"};
    return instance;
}

LTXC::Uipc::LocalServer& getLocalServer()
{
    static LTXC::Uipc::LocalServer instance;
    return instance;
}

LTXC::Uipc::RemoteServer& getLocalRemoteServer()
{
    static LTXC::Uipc::RemoteServer instance {"localhost", getLocalServer().getPort()};
    return instance;
}

PYBIND11_MODULE(alltypes, m)
{
    m.doc() = "Python test alltypes";
    PyBindUipc::registerModule(m, PyBindUipc::Tag_alltypes {});

    /*auto ns_v1 = m.def_submodule("v1");
    ns_v1.def(
        "StartUnisonSession",
        PyBindUipc::WrapAsync(&StartUnisonSessionWrapper),
        py::arg("Callback") = nullptr,
        py::arg("Hostname") = "",
        py::arg("Username") = "",
        py::arg("Password") = "");*/

    m.def("getAll", []() {
        auto&     server = getServer();
        Demo::All a {server, "top"};
        return a;
    });

    m.def("localAll", [](std::shared_ptr<Demo::AllServant> const& obj) {
        py::object pyobj = py::cast(obj);
        PyObject*  pyptr = pyobj.ptr();
        Py_INCREF(pyptr);

        getLocalServer().serve(obj, "top");
        Demo::All a {getLocalRemoteServer(), "top"};
        return a;
    });

    // Basic 'override' capability for the NotificationCallback subclasses:
    m.def("override", [](py::function method) {
        py::module  v1    = py::module::import("alltypes");
        py::handle  cbObj = v1.attr("All");
        std::string name  = py::cast<std::string>(method.attr("__name__"));

        if (!py::hasattr(cbObj, name.c_str()))
            throw std::runtime_error("Method not overriden in base class: " + name);
        return method;

        // TODO: Use metaclasses for this.
        // If we generate a meta-class per servant type, they can contain the methods and argument info
        // necessary to both validate the names and number (And maybe type) of arguments.
        // For example, the below style could be used (With the meta class and override methods
        // defined in c++). py::metaclass() can be used to set the metaclass and
        // py::module::import("inspect") can be used to get the parameters.
        /*
            def override(func):
                func.__check_override = True
                return func


            class MyMetaClass(type):
                def __new__(cls, name, bases, attr):
                    print(name)
                    for name, value in attr.items():
                        if not hasattr(value, "__check_override"):
                            continue
                        if not (type(value) is types.FunctionType or type(value) is types.MethodType):
                            continue
                        print(inspect.signature(value))
                        print(name)

                    return super(MyMetaClass, cls).__new__(cls, name, bases, attr)


            class MyNotificationsClass(metaclass=MyMetaClass):
                pass


            class MyChildNotifications(MyNotificationsClass):
                @override
                def ConsoleOutput2(self, Message):
                    pass

                return method;
        */
        // Example inspect in c++:
        /*
            py::function inspect = py::module::import("inspect").attr("signature").cast<py::function>();

            py::function func = functionAttribute.cast<py::function>();
            py::object ret = inspect(func);
            py::object params = ret.attr("parameters");

            std::cout << std::distance(params.begin(), params.end()) << "\n";

            for (auto && param : params)
            {
                std::cout << static_cast<std::string>(py::str(param)) << "\n";
            }
        */
    });
}