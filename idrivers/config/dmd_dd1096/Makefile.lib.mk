include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET   := LTXC_DMD_DD1096_32
PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/config/optional/DMD/dd1096/$(IDRIVERS_REVISION)

CPPDEFS := -DC_PLUSPLUS -DDIAMOND_LINUX
CPPINCS := \
	-I/vobs/dmd/system/include \
	-I/vobs/idrivers/config \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/dmd/system/include/services/EEPROM \
	-I/vobs/dmd/system/include/services/CalManager \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/rtlib \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/XDB/DMD/derived \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/vars/include/dev \
	-I/vobs/bldtools/opensource/xerces-c/rhel4/2_7_0/include \
	-I/vobs/src/include \
	-I/vobs/source \
    -isystem $(BOOST_DIR)/include \

LIBS := \
	-lDmdInfrastruc \
	-lDiamondInit \
	-lDMDServices \

LIBPATHS := -Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
