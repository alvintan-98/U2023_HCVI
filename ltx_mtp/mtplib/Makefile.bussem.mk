include  /vobs/lc-comp/cosmos/environment/make/base.mk

CXXSOURCES := \
	HWBusSemaphore.cxx \

CPPINCS := \
	-I. \

TARGET := bussem

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include  /vobs/lc-comp/cosmos/environment/make/library.mk
