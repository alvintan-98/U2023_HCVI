include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS := -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/ima/system/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

TARGET := RackConfig
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/config/required/RACK/$(IDRIVERS_REVISION)

LIBPATHS := \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(LIB)/vendor \

LIBS := -lRackInfrastruc -lRfConfig -loem_g -lusb-1.0

WOPTIONS := -Wno-sign-compare -Wno-unused-variable -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
