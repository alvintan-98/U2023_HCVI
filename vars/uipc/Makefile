include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	Deserialize.cpp \
	Serialize.cpp \
	SVs.cpp \
	TestToolInterface.cpp \

TARGET := sv_uipc

CPPINCS := -isystem $(BOOST_DIR)/include \
           -I/vobs/lc-comp/cosmos \
	-I/vobs/vars \
           -I/vobs/vars/include \
           -I/vobs/vars/include/user \
           -I/vobs/vars/include/dev \
           -I/vobs/objects/include/user \
           -I/vobs/objects/include/dev \
           -I/vobs/source/include/user \
           -I/vobs/source/include/dev \
           -I/vobs/ltx_mtp \
           -I/vobs/ltx_ui \
           -I/vobs/ltx_libs \
           -I/vobs/idrivers \
           -I/vobs/idrivers/include \
           -I/vobs/idrivers/include/user \
           -I/vobs/bifs/include/user \
           -I/vobs/bifs/include/dev \
           -I/vobs/source/include \
           -I/vobs/src/include \
           -I/vobs/lc-comp/core \
           -I/vobs/src \


LIBS += -lvars

Serialize.cpp: SVs.h

WOPTIONS := -Wno-sign-compare

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/idl.mk

dumpy::
	echo $(CPPFLAGS)
