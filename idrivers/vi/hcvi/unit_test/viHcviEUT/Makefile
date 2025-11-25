include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := $(wildcard *Lib.cpp)
COPY_FILES   := $(wildcard *EUT.err* *EUT.uno device.uno unison_config.*)

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/src/include \
	-I/vobs/sys/include \

LIBPATHS:= \
	-L$(ARCH_DEST)/plugins/support/vi/$(IDRIVERS_REVISION)/ \
    -Wl,-rpath=$(ARCH_DEST)/plugins/support/vi/$(IDRIVERS_REVISION) \

LIBS:= \
	-lTesterBus \
	-lsupportViHcviIdriver \
	-lsupportViHcviConfig \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
