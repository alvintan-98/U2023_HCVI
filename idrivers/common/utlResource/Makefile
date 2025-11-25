include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := utlResource

CPPDEFS := \
	-DC_PLUSPLUS\
	-DEXCLUDE_DATACORE\
	-DPHASE_EXEC_LIB\

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_mtp/mtplib \
	-I/vobs/ltx_ui \
	-I/vobs/objects/include \
	-I/vobs/src/include \
	-I/vobs/source/include \
	-I/vobs/source/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/vars/include/user \
	-isystem $(BOOST_DIR)/include/

LIBS := -lTesterBus

#WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unknown-pragmas -Wno-unused-but-set-variable -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
