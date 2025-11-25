include /vobs/lc-comp/cosmos/environment/make/base.mk

CXXSOURCES := bldt.cxx

CPPDEFS := \
	-DENABLE_DEBUG \
	-DLINUX \
	-DLINUX_TARGET \
	-DPHASE_EV_TOOLS \
	-DENVISION_TC

CPPINCS := \
	-I. \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/src \
	-I/vobs/src/include \
	-I/vobs/sys/include \
	-I/vobs/release/include \

LIBS := \
	-lXm \
	-lenvision \
	-lltx_main \
	-lev_com \
	-lltx_com \
	-lltx_mtp \
	-levxa \
	-lltx_notify_client_rpc \
	-lclasslib \
	-lltx_util \
	-lvars \
	-lyxx \
	-lz \
	-lXpm \
	-lexpat \
	-lsys \
	$(LICENSING_LIBRARY_ARGS) \

LIBPATHS := \
	-L/usr/X11R6/lib \
	-L$(XERCES_DIR)/lib \
	-L/vobs/vendor/Yacc++/Version2.4/linux/ltx/lib.lnx/gcc323 \

TARGET := $(TESTER)/bldt

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
