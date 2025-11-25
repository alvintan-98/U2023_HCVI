include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES:= $(wildcard *HUT.cpp)
UTSO_SOURCES:= $(wildcard *LIB.cpp)
COPY_FILES:= $(wildcard *HUT.err *HUT.qfc *HUT.una *unison_config *.uno *.txt)

CPPDEFS:=
CPPINCS:= \

LIBPATHS:= \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/global_xs/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/global_xs/$(IDRIVERS_REVISION) \

UTSO_LIBS:= -lglobal_xs_digital

include /vobs/lc-comp/cosmos/environment/make/hut.mk

