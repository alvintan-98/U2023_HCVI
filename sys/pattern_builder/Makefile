include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := patBuilder

CPPDEFS := \
	-DLINUX -DENABLE_DEBUG -DTRIL -DLINUX_TARGET -DENVISION \
	-DENVISION_TC -DPHASE_EV_TOOLS -Di686 -DFORCE -DUNIFIED_BUILD \
	-DNARROWPROTO -DXTFUNCPROTO -DC_PLUSPLUS

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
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
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-I/vobs/release/include \

LIBS := \
	-lXm -lXt -lX11 -lXext \
	-lenv_debug -lenvision -lCap -lCosmLib -lltx_main -lev_com \
	-lltx_com -lltx_mtp -levxa -lltx_eal_client_rpc -lltx_eim_proc_client_rpc \
        -lltx_faproc_client_rpc \
	-lltx_evxio_client_rpc -lltx_nicif_client_rpc -lltx_notify_client_rpc \
	-lltx_led_client_rpc -lxclasslib_env -lclasslib -lltx_util -lvars -Bdynamic \
	-lnsl -ldl -lcrypt -lyxx -ll -lm \
	$(LICENSING_LIBRARY_ARGS) \
	-lz -lXpm -lexpat

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

