include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO_LIBS:= \

CPPSOURCES:= $(wildcard *HUT.cpp)
UTSO_SOURCES:= $(wildcard *LIB.cpp)

CPPDEFS := -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX
CPPINCS:= \
	-I/vobs/idrivers/digital/type_pd_digital \

COPY_FILES:= $(wildcard *HUT.err *HUT.qfc *HUT.una *unison_config *.uno *.txt)

LIBPATHS:= \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
