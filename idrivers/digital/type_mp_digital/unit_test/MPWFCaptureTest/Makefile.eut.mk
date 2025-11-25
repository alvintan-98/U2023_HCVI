include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES:= $(wildcard *EUT.cpp)
UTSO_SOURCES:= $(wildcard *LIB.cpp)
COPY_FILES:= $(wildcard *EUT.uno *EUT.err *unison_config *.uno *File.txt)

CPPDEFS:=

CPPINCS:= \

LIBPATHS:= \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/type_mp/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/type_mp/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \

UTSO_LIBS:= -ltype_mp_digital -lmp_digital_support

include /vobs/lc-comp/cosmos/environment/make/eut.mk

