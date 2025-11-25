include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO_LIBS := -lmp_digital_support

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := $(wildcard *LIB.cpp)

CPPDEFS := -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX

COPY_FILES := $(wildcard *.qfc *.uno *.una) README.txt

LIBPATHS :=  \
    -L$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \
    -Wl,-rpath=$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
