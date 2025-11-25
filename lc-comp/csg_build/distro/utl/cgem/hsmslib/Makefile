include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := hsms

CPPDEFS := \
	-DTRACEOFF \

CPPINCS := \
	-I/vobs/lc-comp/csg_core/cgem/hsmslib \
	-I/vobs/lc-comp/csg_core/cgem/common \

CPPFLAGS += -Wall -pthread

LIBS := -pthread -ldl -lrt

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
