include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO_LIBS := -lmp_digital_support

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := $(wildcard *LIB.cpp)
COPY_FILES := $(wildcard *.uno *EUT.una *.err)

CPPINCS := \
	-I/vobs/idrivers/support_lib/include \

LIBPATHS :=  \
    -L$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \
    -Wl,-rpath=$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \

include /vobs/lc-comp/cosmos/environment/make/eut.mk


