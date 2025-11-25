include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DC_PLUSPLUS -DDIAMOND_LINUX
CPPINCS := \
	-I/vobs/dmd/system/include \
	-I/vobs/idrivers/config \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/source \
	-isystem $(BOOST_DIR)/include \

INFRASTRUCTURE_TYPE:= DMD
TARGET:= LTXC_$(INFRASTRUCTURE_TYPE)_DIBU
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/dibu/$(IDRIVERS_REVISION)

LIBS:= -lDmdInfrastruc -lDiamondInit

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

WOPTIONS := -Wno-sign-compare -Wno-unused-but-set-variable -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
