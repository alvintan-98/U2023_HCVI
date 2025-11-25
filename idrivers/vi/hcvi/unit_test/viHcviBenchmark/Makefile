include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := $(wildcard *Lib.cpp)
COPY_FILES   := $(wildcard *HUT.una) README.txt

LIBPATHS := \
    -L$(ARCH_DEST)/plugins/support/vi/$(IDRIVERS_REVISION)/ \
    -Wl,-rpath=$(ARCH_DEST)/plugins/support/vi/$(IDRIVERS_REVISION) \

UTSO_LIBS += \
    -lsupportViHcviIdriver \
    -lsupportViHcviConfig \

include /vobs/lc-comp/cosmos/environment/make/hut.mk