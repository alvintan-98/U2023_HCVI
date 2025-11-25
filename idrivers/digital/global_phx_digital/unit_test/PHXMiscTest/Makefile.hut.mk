include /vobs/lc-comp/cosmos/environment/make/base.mk

USER_TOOLS_BOOST_DIR        := /user/tools/LINUX/Development/boost/v$(BOOST_VERSION)/$(KERNEL_RELEASE)/gcc-$(GCC_VERSION)

UTSO_LIBS := \
	-ld96_digital_support \
	-Wl,-L$(USER_TOOLS_BOOST_DIR)/$(LIB)/static \
	-Wl,-Bstatic \
	-lboost_unison_timer -lboost_unison_chrono \
	-Wl,-Bdynamic


CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := \
        $(wildcard *LIB.cpp)

CPPDEFS := -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX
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
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I$(XERCES_DIR)/include \
	-I/vobs/dmd/system/include/utl_support \
	-I/vobs/src/include/FX1 \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/include/d96 \
	-I/vobs/idrivers/digital/global_dmd_digital \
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
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
        -I/vobs/idrivers/XDB/DMD/derived    	


COPY_FILES := $(wildcard *LIB.err *.make *.qfc *.uno *.una *.cfg) README.txt

include /vobs/lc-comp/cosmos/environment/make/hut.mk
