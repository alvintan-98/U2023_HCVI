include /vobs/lc-comp/cosmos/environment/make/base.mk

CSOURCES := userlib.c
CXXSOURCES :=


AR_TARGET := userlib

CPPFLAGS += -fPIC

CPPINCS = \
  -I../stargen/starfabric/prims \
  -I../include \

LIB_DEST := /vobs/dmd/distribution/stargen_2.6/lib

prebuild::

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
