include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPDEFS:= -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/idrivers \

TARGET:= GX1DiagPatternParser

LIBS:=-lCapWorker -lCap -lCosmLib
CPPSOURCES := $(wildcard *.cpp */*.cpp)

WOPTIONS := -Wno-parentheses -Wno-sign-compare

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
