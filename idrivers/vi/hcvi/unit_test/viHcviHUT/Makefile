include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := $(wildcard *Lib.cpp)
COPY_FILES   := $(wildcard *HUT.una) $(wildcard *HUT.uno) $(wildcard *HUTLib*.err) README.txt

CPPINCS := \
	-I/vobs/lc-comp/core \
	-I/vobs/idrivers \

LIBPATHS := \
    -L$(ARCH_DEST)/plugins/support/vi/$(IDRIVERS_REVISION) \
    -Wl,-rpath=$(ARCH_DEST)/plugins/support/vi/$(IDRIVERS_REVISION) \

UTSO_LIBS += \
    -lsupportViHcviConfig \
    -lsupportViHcviIdriver

include /vobs/lc-comp/cosmos/environment/make/hut.mk
