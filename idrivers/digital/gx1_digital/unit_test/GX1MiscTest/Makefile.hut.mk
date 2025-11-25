include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := $(wildcard *HUT.cpp)

UTSO_LIBS := -lgx_digital_support
UTSO_SOURCES := $(wildcard *HutLIB.cpp)

COPY_FILES := $(wildcard *.make *HUT.qfc *HUT.una) GX1MiscTestHUT.una README.txt


CPPDEFS := -DC_PLUSPLUS -DDEBUG_BUILD -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/ltx_libs \
	-I/vobs/src/include \
	-I/vobs/ltx_libs/include \
	-I$(XERCES_DIR)/include \
	-I/vobs/idrivers/digital/gx1_digital \
	-I/vobs/idrivers \
	-I/vobs/methods/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/methods/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/diags/include \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/idrivers/XDB/Phoenix/derived/registers \


include /vobs/lc-comp/cosmos/environment/make/hut.mk
