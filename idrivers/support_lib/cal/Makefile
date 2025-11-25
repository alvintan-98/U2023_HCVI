include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPDEFS:= -DDEBUG_BUILD -DC_PLUSPLUS -DEXCLUDE_DATACORE

CPPSOURCES := \
	$(wildcard */*.cpp) \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/lc-comp \
	-I/vobs/source/include/user \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_mtp/ \
	-I/vobs/ltx_libs \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/src/include \
	-I/vobs/bifs/include/user \
	-I/vobs/ltx_libs/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/src \

TARGET:= cal_support

LIBPATHS := \
	-Wl,-rpath='$$ORIGIN' \

LIBS := -lCosmLib

WOPTIONS := -Wno-parentheses -Wno-sign-compare

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

