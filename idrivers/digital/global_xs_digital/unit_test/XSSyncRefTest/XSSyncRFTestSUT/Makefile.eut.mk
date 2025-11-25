include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_FILES := $(wildcard Patterns/*.uno *.uno *.una *.err)

include /vobs/lc-comp/cosmos/environment/make/eut.mk
