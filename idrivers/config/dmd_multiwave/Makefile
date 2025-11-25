include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DC_PLUSPLUS -DDIAMOND_LINUX
CPPINCS := \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/dmd/system/src/multiWaveEight \
	-I/vobs/dmd/system/src/multiWaveEight/registerLogicSimulation \
	-I/vobs/dmd/system/src/multiWaveEight/independent \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/bldtools/opensource/xerces-c/rhel4/2_7_0/include \

INFRASTRUCTURE_TYPE:= DMD
TARGET:= LTXC_$(INFRASTRUCTURE_TYPE)_MULTIWAVE
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/multiwave/$(IDRIVERS_REVISION)

LIBS:= -lDmdInfrastruc -lDiamondInit

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

WOPTIONS := -Wno-sign-compare -Wno-unused-but-set-variable -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
