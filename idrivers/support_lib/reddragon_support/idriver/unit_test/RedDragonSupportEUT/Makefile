include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES := $(wildcard *EUT.cpp)
COPY_FILES := $(wildcard *EUT.uno)

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/rf/$(RF_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/rf/$(RF_REVISION) \

LIBS:= \
    -lrfsupport \
    -lRedDragonSupport 

include /vobs/lc-comp/cosmos/environment/make/eut.mk
