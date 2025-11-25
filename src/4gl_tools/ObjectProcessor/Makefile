include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET   := ObjProc

CPPDEFS := \
	-DLINUX \
	-DENABLE_DEBUG \
	-DTRIL \
	-DLINUX_TARGET \
	-DENVISION \
	-DENVISION_TC \
	-DPHASE_EV_TOOLS \
	-Di686 \
	-DFORCE \
	-DUNIFIED_BUILD \
	-DNARROWPROTO \
	-DXTFUNCPROTO \
	-DC_PLUSPLUS \

CPPINCS := \
	-I/vobs/release/include \
	-I/vobs/idrivers \
	-I/vobs/src/4gl/object_load \
	-I/vobs/src/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \

LIBS :=  \
	-Bsymbolic \
	-lboost_unison_filesystem \
	-lstgcore_ascii_io \
	-lstgcore_program_data \
	-lTestProgramUtils \
	$(ENCRYPTION_LIBRARY_ARGS) \
	-lltx_com


WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unknown-pragmas -Wno-unused-variable -Wno-maybe-uninitialized -Wno-class-memaccess

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

