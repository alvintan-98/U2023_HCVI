include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := bifs

CPPSOURCES := $(wildcard */*.cpp */internal/*.cpp)

CPPDEFS := \
	-DPHASE_EXEC_LIB \
	-DEIGEN_NO_DEBUG \

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/ui \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/sys/include \
	-I/vobs/src/include \
	-I/vobs/ltx_libs/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/source \
	-I/vobs/src \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/lc-comp/cosmos/cosmlib/thread_support \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp \
	-I/vobs/objects \
	-I/vobs/vars \
	-I/vobs/ima/system/src/SubflowSync \
	-I/vobs/release/include/subflowsync_client/idl \
	-isystem $(BOOST_DIR)/include \
	-isystem $(EIGEN_DIR)/include \

CPPDEFS += -fno-strict-aliasing

WOPTIONS += -Wall

PCH := include/pch.h

LIBS := -lDMDawt_dsp -lCosmLib -lstgcore_fileapi -lstgcore_subflowsyncRT \
	$(ENCRYPTION_LIBRARY_ARGS) \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

