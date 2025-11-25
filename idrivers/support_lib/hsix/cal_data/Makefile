include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/hsix/$(HSI1X_REVISION)

CPPDEFS := -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/sys/include \
	-isystem $(BOOST_DIR)/include   

CPPSOURCES:= $(wildcard *.cpp)

TARGET:= HsixCalData

LIBS:= -lTesterBus  

LIBPATHS := -L$(ARCH_DEST)/plugins/support/hsix/$(HSI1X_REVISION) \
	    -Wl,-rpath='$$ORIGIN'/../../../../$(LIB) \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

