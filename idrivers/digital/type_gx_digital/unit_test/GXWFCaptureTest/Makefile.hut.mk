include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES:= $(wildcard *HUT.cpp)
UTSO_SOURCES:= $(wildcard *LIB.cpp)
COPY_FILES:= $(wildcard *HUT.err *HUT.qfc *HUT.una *unison_config *.uno *.txt)

CPPDEFS:=
CPPINCS:= \

LIBPATHS:= \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/type_gx/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/type_gx/$(IDRIVERS_REVISION) \

UTSO_LIBS:= -ltype_gx_digital

include /vobs/lc-comp/cosmos/environment/make/hut.mk

