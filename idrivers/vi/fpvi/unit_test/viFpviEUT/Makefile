include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := $(wildcard *Lib.cpp)
COPY_FILES   := $(wildcard *EUT.err* *EUT.uno device.uno unison_config.*)

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include \
	-I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include/user \
	-I/vobs/source/{idrivers,objects,sys,vars}/include/dev \
	-I/vobs/src/include \
	-I/vobs/sys/include \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
