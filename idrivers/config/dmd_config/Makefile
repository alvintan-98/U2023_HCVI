include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/dmd/distribution/stargen_2.6/lib \
	-I/vobs/idrivers \
	-I/vobs/ima/system/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp \

INFRASTRUCTURE_NAME:= Diamond
TARGET:= $(INFRASTRUCTURE_NAME)Config
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/required/DMD/$(IDRIVERS_REVISION)

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(LIB) \

# Directly reference the pre-built StarGen userApp.
LIBS:= -lDmdInfrastruc \
	/vobs/dmd/distribution/stargen_2.6/lib/libuserlib.a

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
