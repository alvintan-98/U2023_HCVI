stgcore_uxi_CXXFLAGS := -isystem/vobs/build/conan/home/p/stgco37f6eeb3fb40e/p/include -isystem/vobs/build/conan/home/p/stgco37f6eeb3fb40e/p/include/uxi -isystem/vobs/build/conan/home/p/stgco1bc5edd628915/p/include

stgcore_uxi_LDFLAGS :=  -m64   /vobs/build/conan/home/p/stgco37f6eeb3fb40e/p/lib64/libstgcore_uxi.so  /vobs/build/conan/home/p/stgco1bc5edd628915/p/lib/libstgcore_uipc.so

-include /vobs/build/packages/stgcore_uxi-extras.mk
