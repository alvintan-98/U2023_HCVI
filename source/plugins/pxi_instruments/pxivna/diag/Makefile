include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
include /vobs/build/make/revisions.mk

ADDON := pxivna

UTSO := libpxivna_DCV.so

CPPSOURCES := \
	$(wildcard *.cpp */*.cpp) \

CPPINCS:= \
	-isystem $(BOOST_DIR)/include \
	-I./shared \
	-I/vobs/release/3pdi/include \
	-I/vobs/release/3pdi/include/dev \
	-I/vobs/release/$(ARCH_NAME)/include \
	-I/vobs/release/$(ARCH_NAME)/unison/ltx/include \
	-I/vobs/release/$(ARCH_NAME)/unison/ltx/include/dmm/diag \
	-I../support/ \
	-I../config/ \
	-I../../support/ \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/idrivers/required/rf/pxivna/$(PXIVNA_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../idrivers/required/rf/pxivna/$(PXIVNA_REVISION) \

LIBS := \
	-lTesterBus \
	-lDcvApi \
	-lDCVDatalog \

LDFLAGS += \


# for Plugins there is no subdirectory structure. All DCV items are in PLUGIN_DEST
INSTDIR:= $(ADDON)

UNAFILES := pxivna_brd_chk.una

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk


