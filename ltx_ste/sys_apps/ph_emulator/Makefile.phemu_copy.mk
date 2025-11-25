include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_DEST := $(ARCH_DEST)/apps_support/ph_emulator
COPY_SOURCES := $(wildcard *.sim) $(wildcard *.wmap)

include /vobs/lc-comp/cosmos/environment/make/copy.mk
