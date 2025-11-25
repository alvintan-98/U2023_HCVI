include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SRC := inhouse
COPY_SOURCES := $(subst inhouse,,$(wildcard inhouse/*.py inhouse/*.txt))

PWD := $(shell pwd)
COPY_DEST := $(subst /vobs,$(TARGET_DEST)/inhouse/python,$(PWD))

include /vobs/lc-comp/cosmos/environment/make/copy.mk

