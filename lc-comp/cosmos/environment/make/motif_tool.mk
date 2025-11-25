#------------------------------------------------------------------------------
#
# Include this makefile if you need to build a motif-based GUI tool.
#
# The TARGET make variable must be set before including this file.
#
#------------------------------------------------------------------------------

CPPDEFS += \
	-DENABLE_DEBUG \
	-DLINUX \
	-DLINUX_TARGET \
	-DPHASE_EV_TOOLS \

CPPINCS += \
	-I. \
	-I/vobs/idrivers \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/src \
	-I/vobs/src/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/source/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core \
	-I/vobs/vendor \
	-I/vobs/vendor/json \
	-I/vobs/vendor/XmHTML/include \
	-I/vobs/ui/include/dev \
	-I/vobs/objects \
	-I/vobs/vars \
	-I/vobs/release/include \
	-isystem $(BOOST_DIR)/include \

LIBS += \
	-lXm \
	-lXt \
	-lX11 \
	-lcommon_motif \
	-lenvision \
	-lltx_main \
	-lev_com \
	-lltx_com \
	-lltx_mtp \
	-levxa \
	-lltx_eal_client_rpc \
	-lltx_eim_proc_client_rpc \
	-lltx_faproc_client_rpc \
	-lltx_evxio_client_rpc \
	-lltx_nicif_client_rpc \
	-lltx_notify_client_rpc \
	-lltx_led_client_rpc \
	-lxclasslib_env \
	-lclasslib \
	-lltx_util \
	-ldebug_vars \
	-lvars \
	-lcrypt \
	-lyxx \
	-lz \
	-lCap \
	-lCosmLib \
	-lXpm \
	-lexpat \
	-lsys \
	-lui \
	-lstgcore_browser_support \
	-lstgcore_crash_handler \
	-Wl,--whole-archive -lencrypt_client_motif -Wl,--no-whole-archive \
	$(ENCRYPTION_LIBRARY_ARGS) \
	$(LICENSING_LIBRARY_ARGS) \


include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

COPY_SOURCES += $(wildcard *.bm *.pm *.xpm)
COPY_DEST    := $(TARGET_DEST)/common/bitmaps

include /vobs/lc-comp/cosmos/environment/make/copy.mk

