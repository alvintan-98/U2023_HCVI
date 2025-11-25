include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES := \
    configPhxUcstEUT.cpp

UTSO_SOURCES := \
    configPhxUcstLib.cpp

COPY_FILES := $(wildcard *.err *.uno)

CPPDEFS := \
    -DEXCLUDE_DATACORE

CPPINCS := \
    -I/vobs/source

LIBS := \
    -lInstrGeneric \
    -lUcstConfigSupport \

# Absolute path strings for rpath is okay for unit test, but nowhere else.
LIBPATHS:= \
    -L$(ARCH_DEST)/plugins/support/ucst/$(UCST_REVISION) \
    -Wl,-rpath=$(ARCH_DEST)/plugins/support/ucst/$(UCST_REVISION) \

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
