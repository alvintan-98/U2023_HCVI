include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/embedded/include \

TARGET:= IndendentCPIConfig
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/required/ICPI/$(PHX_REVISION)

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(LIB) \

LIBS:= -lPhxInfrastruc

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
