BUILD_BITS := 64

include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := ui

CPPSOURCES := $(wildcard */*.cpp)

CPPDEFS := \
	-DPHASE_EXEC_LIB \

CPPINCS := \
	-I/vobs/sys/include \
	-I/vobs/ui/include \
	-I/vobs/ui/include/dev \
	-I/vobs/release/include \
	-I/vobs/lc-comp \
	-I/vobs/sys \
	-isystem $(BOOST_DIR)/include

LIBS := \
	-Wl,--no-undefined \
	-lsys \
	-lboost_unison_filesystem \
	-lstgcore_uipc \
	-lCosmLib \
	-lpthread \
	-lrt \
	-lstgcore_comm_utils \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
