include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := appLibBuilder

CPPDEFS := \
	-DLINUX -DENABLE_DEBUG -DTRIL -DLINUX_TARGET -DENVISION \
	-DENVISION_TC -DPHASE_EV_TOOLS -Di686 -DFORCE -DUNIFIED_BUILD \
	-DNARROWPROTO -DXTFUNCPROTO -DC_PLUSPLUS 

CPPINCS := \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/source/include \
	-I/vobs/sys/include \
	-I/vobs/methods/include \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/source/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/methods/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/src \
	-isystem $(BOOST_DIR)/include

LIBS := \
	-lX11 \
	-lenvision -lltx_main -lev_com \
	-lltx_com -lltx_mtp -levxa \
	-lclasslib -lltx_util -lvars -Bdynamic \
	$(LICENSING_LIBRARY_ARGS) \
	-lsys \
	-lboost_unison_filesystem \
	-lstgcore_restricted_file_access_uipc \
	$(ENCRYPTION_LIBRARY_ARGS) \
	-lCosmLib \
	-lstgcore_comm_utils \

WOPTIONS := -Wno-parentheses -Wno-sign-compare

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
