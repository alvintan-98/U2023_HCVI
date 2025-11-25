include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO_LIBS := -lmp_digital_support

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := $(wildcard *LIB.cpp)

CPPDEFS := -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX

COPY_FILES := $(wildcard *EUT.err *.uno *.una *unison_config *.gold)

# Temporarily disabled helgrind for this test case unless
# it is either fixed or permanently removed from helgrind runs 
# (please see SPR 161604)
NO_HELGRIND := yes

LIBPATHS :=  \
    -L$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \
    -Wl,-rpath=$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \


include /vobs/lc-comp/cosmos/environment/make/eut.mk


