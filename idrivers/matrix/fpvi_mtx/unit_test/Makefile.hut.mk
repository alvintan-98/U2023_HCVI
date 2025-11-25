include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := $(wildcard *Lib.cpp)
COPY_FILES   := $(wildcard *.una) README.txt

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/bifs \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/sys/include \
	-I/vobs/sys/include/dev \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include \
	-I/vobs/vars/include/dev \
	-I/vobs/vars/include/user \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
