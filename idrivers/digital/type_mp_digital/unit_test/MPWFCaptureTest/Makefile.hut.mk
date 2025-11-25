include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES:= $(wildcard *HUT.cpp)
UTSO_SOURCES:= $(wildcard *LIB.cpp)
COPY_FILES:= $(wildcard *HUT.err *HUT.qfc *HUT.una *unison_config *.uno *.txt)

CPPDEFS:=

CPPINCS:= \

LIBPATHS:= \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/type_mp/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/type_mp/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \

UTSO_LIBS:= -ltype_mp_digital -lmp_digital_support

include /vobs/lc-comp/cosmos/environment/make/hut.mk
