include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO_LIBS := -lmp_digital_support -lutl_digital

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := $(wildcard *LIB.cpp)

CPPDEFS :=
CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/idrivers/digital/type_mp_digital \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/lc-comp/core \

COPY_FILES := $(wildcard *EUT.err *una *unison_config *.uno) 

LIBPATHS :=  \
    -L$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \
    -Wl,-rpath=$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
