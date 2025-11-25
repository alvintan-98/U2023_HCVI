include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := viVi1MultiBoardEUTLIB.cpp
COPY_FILES   := $(wildcard *EUT.err *EUT.uno)

#CPPDEFS := -DDIAMOND_LINUX

CPPINCS := \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/utl_support \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/dmd/system/src/support_lib/vis16/services/include \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/core \
	-I/vobs/src/include \
	-I/vobs/sys/include \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/vi1_vis16/$(VI1_VIS16_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/vi1_vis16/$(VI1_VIS16_REVISION)

LIBS := -lUTLSupport -lVIS16services

include /vobs/lc-comp/cosmos/environment/make/eut.mk
