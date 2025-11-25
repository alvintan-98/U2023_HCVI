include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_FILES := $(wildcard *.gold *.una *.uno) unison_config

include /vobs/lc-comp/cosmos/environment/make/eut.mk


