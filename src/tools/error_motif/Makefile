include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	bxutils-c.cpp\
	creation-c.cpp\
	errorLib.cpp\
	callbacks-c.cpp \
	enVisionInit.cpp \
	main-c.cpp \

CPPDEFS := \
	-DLINUX \
	-DENABLE_DEBUG \
	-DTRIL \
	-DLINUX_TARGET \
	-DENVISION \
	-DSTAND_ALONE \
	-DPHASE_SA_TOOLS \
	-Di686 \
	-DFORCE \
	-DUNIFIED_BUILD \
	-DNARROWPROTO \
	-DXTFUNCPROTO   \
	-DC_PLUSPLUS\

CPPINCS := \
	-I. \
	-I/vobs/src/include \
	-I/vobs/src/include/VX6 \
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
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/usr/X11R6/include \
	-I/vobs/src \

CPPFLAGS += \
	-fnon-call-exceptions -fmessage-length=0

LIBPATHS := \
	-L$(ARCH_DEST)/$(LIB) \
	-Wl,--enable-new-dtags \
	-Wl,-z,origin \
	-L/usr/X11R6/lib \

LIBS := \
	-lltx_com \
	-lm \
	-ll \
	-lltx_util \
	-lclasslib \
	-lxclasslib_env \
	-lltx_nicif_client_rpc \
	-lltx_eal_client_rpc \
	-lnsl \
	-ldl \
	-lcrypt \
	-lrt \
	-lXpm \
	-lrt \
	-lXm \
	-lXt \
	-lX11 \
	-lXext\
	-lCosmLib \
	-lyxx \
	-lstgcore_browser_support \

TARGET := errorTool

BITMAPS := \
	smallhand.bm \

BITMAP_DIR := $(ARCH_DEST)/../common/bitmaps
BITMAPS_INSTALLED := $(BITMAPS:%=$(BITMAP_DIR)/%)
ERR_FILE := $(ARCH_DEST)/bin/tr_err_msg.txt

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

FX1_LINK := $(ARCH_DEST)/bin/FX1
VX6_LINK := $(ARCH_DEST)/bin/VX6

prebuild:: $(BIN_DEST) $(FX1_LINK) $(VX6_LINK) $(BITMAPS_INSTALLED) $(ERR_FILE)

clean::
	$(RM) -f $(BITMAPS_INSTALLED)
	$(RM) -f $(ERR_FILE)


$(BITMAP_DIR)/%: %
	$(copy-file)
	
$(ARCH_DEST)/bin/%.txt: %.txt
	$(copy-file)

$(BIN_DEST):
	$(MKDIR) -p $(BIN_DEST)

$(FX1_LINK):
	$(LN) -s -f . $(ARCH_DEST)/bin/FX1

$(VX6_LINK):
	$(LN) -s -f . $(ARCH_DEST)/bin/VX6

