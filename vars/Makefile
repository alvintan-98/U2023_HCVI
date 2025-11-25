include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := $(wildcard common/*.cpp env_to_uni/*.cpp impl/*.cpp operators/*.cpp pin/*.cpp)

CPPDEFS := \
	-DPHASE_EXEC_LIB \

CPPINCS := \
	-I/vobs/idrivers \
	-isystem $(BOOST_DIR)/include \
	-I$(TBB_INCLUDE) \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/source/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/sys \
	-I/vobs/vars \
	-I/vobs/vars/totalview_support_lib \
	-I/vobs/src \

PCH := include/PCH.h

LIBS := \
	-pthread \
    -ltbb \
	-lboost_unison_serialization \
	-lCosmLib \
	-lTesterBus \
	-lutlResource \
    -lsys

TARGET := vars

ifeq "$(MBITS)" "-m64"
TBB_LIBDIR := $(TBB_LIB64)
else
TBB_LIBDIR := $(TBB_LIB32)
endif

LIBPATHS:= -L$(BOOST_LIB_DIR) -L$(TBB_LIBDIR)

WOPTIONS := -Wno-sign-compare -Wno-unknown-pragmas -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

$(LOCAL_DEST)/common/TVViewDebug.o: OPTIMIZATION_OPTIONS := -g
$(LOCAL_DEST)/common/TVViewDebug.o: PCHINC :=
$(LOCAL_DEST)/impl/Deprecated.o: PCHINC :=


$(GCH): OPTIMIZATION_OPTIONS := $(OPTIMIZATION_OPTIONS)


