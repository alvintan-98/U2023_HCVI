stgcore_uipc_python_CXXFLAGS := -isystem/vobs/build/conan/home/p/stgco1bc5edd628915/p/include -isystem/vobs/build/conan/build/Release/generators/../../../home/p/pybin6c4510a89d30a/p/include -isystem/opt/ltx/python/3.11/include/python3.11 -isystem/vobs/build/conan/build/Release/generators/../../../home/p/rapidf7a3355ba53c4/p/include

stgcore_uipc_python_LDFLAGS :=  -m64  /vobs/build/conan/home/p/stgco1bc5edd628915/p/lib/objects-Release/uipc_python_bindings/Python.cpp.o -L/vobs/build/conan/build/Release/generators/../../../home/p/pybin6c4510a89d30a/p/lib /vobs/build/conan/home/p/stgco1bc5edd628915/p/lib/libstgcore_uipc.so

-include /vobs/build/packages/stgcore_uipc_python-extras.mk
