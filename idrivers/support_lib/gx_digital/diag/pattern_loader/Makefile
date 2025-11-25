include /vobs/lc-comp/cosmos/environment/make/base.mk

# Library section
CPPDEFS:= -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Phoenix/derived/ \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/objects/include/dev \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/source/include/dev \
	-I/vobs/src/include \
	-I/vobs/bifs/include \
	-I/vobs/bifs/include/user \
	-I/vobs/bifs/include/dev \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \

TARGET:= GX1DiagPatternLoader

LIBS:=-lCapWorker \
  -lCap \
	-lCosmLib \
	-lGX1DiagPatternParser \
	-lphx_digital_support \

CPPSOURCES := $(wildcard *.cpp */*.cpp)

WOPTIONS := -Wno-sign-compare -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
