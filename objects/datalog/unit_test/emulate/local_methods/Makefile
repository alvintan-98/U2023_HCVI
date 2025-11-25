include /vobs/lc-comp/cosmos/environment/make/base.mk
METHOD = ut_local_methods
METHOD_LIB = lib$(METHOD).un.so
CPP_SOURCES = $(wildcard *.cpp)
METHOD_LINK_FLAGS = -lLTXCDatalogMethods.un -L$(ARCH_DEST)/customer/unison/ltx/methods/$(ARCH_NAME) -Wl,-rpath=$(ARCH_DEST)/customer/unison/ltx/methods/$(ARCH_NAME)
METHOD_COMP_FLAGS = -I$(ARCH_DEST)/customer/unison/ltx/methods/LTXCDatalogMethods

buildtest::
	/vobs/release/$(ARCH_NAME)/bin/MethodCompiler -force -cflags "$(METHOD_COMP_FLAGS)" -lflags "$(METHOD_LINK_FLAGS)" $(METHOD_LIB) $(CPP_SOURCES)
