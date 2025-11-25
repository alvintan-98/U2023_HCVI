include /vobs/lc-comp/cosmos/environment/make/testscape_base.mk

target=linux

HOSTTYPE = UNIX
OEM_SRC = /vobs/testscape
export OEM_SRC
export HOSTTYPE

# instruct the libltxgpib.so library not to search for the native gpib lib (invoked via dltest et al)
LTX_GPIB_NATIVE_API=NONE
export LTX_GPIB_NATIVE_API


EXTM_DIR := $(OEM_SRC)/Extm/extm
DTDEST := $(EXTM_DIR)/ddp/tools
DTSRC := $(SOURCE_PATH)/DdpTools
#QTLIB := $(OEM_SRC)/Lib/Qt/$(target)

EXTM_TARGETS := \
	$(EXTM_DIR)/ppvi/doc/overview.ppvi.hlp \
	$(EXTM_DIR)/hvvi/doc/overview.hvvi.hlp \
	$(EXTM_DIR)/ovi/doc/overview.ovi.hlp \
	$(EXTM_DIR)/dsp/doc/overview.dsp.hlp \
	$(EXTM_DIR)/ddp/doc/overview.ddp.hlp \
	$(EXTM_DIR)/rf/doc/overview.rf.hlp \
	$(EXTM_DIR)/dighs/doc/overview.dighs.hlp \
	$(EXTM_DIR)/awghs/doc/overview.awghs.hlp \
	$(EXTM_DIR)/fcs/doc/overview.fcs.hlp \
	$(EXTM_DIR)/qfvi/doc/overview.qfvi.hlp \
	$(EXTM_DIR)/cx/doc/CXRevisionData

$(EXTM_DIR)/cx/doc/CXRevisionData:
	$(MKDIR) -p $(EXTM_DIR)/cx/doc
	date | paste ../release_version - > $(EXTM_DIR)/cx/doc/CXRevisionData

# since these links point to elements, not derived objects, we need to
# tell clearmake not to behave more link gmake (see .NO_CONFIG_REC: below)

.NO_CONFIG_REC: \
	$(EXTM_DIR)/ppvi/doc/overview.ppvi.hlp \
	$(EXTM_DIR)/hvvi/doc/overview.hvvi.hlp \
	$(EXTM_DIR)/ovi/doc/overview.ovi.hlp \
	$(EXTM_DIR)/dsp/doc/overview.dsp.hlp \
	$(EXTM_DIR)/ddp/doc/overview.ddp.hlp \
	$(EXTM_DIR)/rf/doc/overview.rf.hlp \
	$(EXTM_DIR)/dighs/doc/overview.dighs.hlp \
	$(EXTM_DIR)/awghs/doc/overview.awghs.hlp \
	$(EXTM_DIR)/fcs/doc/overview.fcs.hlp \
	$(EXTM_DIR)/qfvi/doc/overview.qfvi.hlp \


$(EXTM_DIR)/ppvi/doc/overview.ppvi.hlp:
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f $(OEM_SRC)/Doc/overview.ppvi.hlp $@

$(EXTM_DIR)/hvvi/doc/overview.hvvi.hlp:
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f $(OEM_SRC)/Doc/overview.hvvi.hlp $@

$(EXTM_DIR)/ovi/doc/overview.ovi.hlp:
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f $(OEM_SRC)/Doc/overview.ovi.hlp $@

$(EXTM_DIR)/dsp/doc/overview.dsp.hlp:
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f $(OEM_SRC)/Doc/overview.dsp.hlp $@

$(EXTM_DIR)/ddp/doc/overview.ddp.hlp:
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f $(OEM_SRC)/Doc/overview.ddp.hlp $@

$(EXTM_DIR)/rf/doc/overview.rf.hlp:
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f $(OEM_SRC)/Doc/overview.rf.hlp $@

$(EXTM_DIR)/dighs/doc/overview.dighs.hlp:
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f $(OEM_SRC)/Doc/overview.dighs.hlp $@

$(EXTM_DIR)/awghs/doc/overview.awghs.hlp:
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f $(OEM_SRC)/Doc/overview.awghs.hlp $@

$(EXTM_DIR)/fcs/doc/overview.fcs.hlp:
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f $(OEM_SRC)/Doc/overview.fcs.hlp $@

$(EXTM_DIR)/qfvi/doc/overview.qfvi.hlp:
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f $(OEM_SRC)/Doc/overview.qfvi.hlp $@


EDITOR_FILES := $(wildcard $(DTSRC)/Editor/$(target)/*)
EDITOR_TARGETS := $(subst $(DTSRC)/Editor/$(target)/,$(DTDEST)/editor/,$(EDITOR_FILES))

NEDIT_DOT_FILES := $(wildcard $(DTSRC)/Editor/$(target)/.nedit*)
NEDIT_DOT_TARGETS := $(subst $(DTSRC)/Editor/$(target)/,$(DTDEST)/editor/,$(NEDIT_DOT_FILES))

WV_BIN_FILES := $(wildcard $(DTSRC)/WaveViewer/gtkwave/$(target)/bin/*)
WV_BIN_TARGETS := $(subst $(DTSRC)/WaveViewer/gtkwave/$(target)/bin/,$(DTDEST)/wv/bin/,$(WV_BIN_FILES))

WV_LIB_FILES := $(wildcard $(DTSRC)/WaveViewer/gtkwave/$(target)/lib/*)
WV_LIB_TARGETS := $(subst $(DTSRC)/WaveViewer/gtkwave/$(target)/lib/,$(DTDEST)/wv/lib/,$(WV_LIB_FILES))

WV_DLIB_FILES := $(wildcard $(DTSRC)/WaveViewer/gtkwave/$(target)/.libs/*)
WV_DLIB_TARGETS := $(subst $(DTSRC)/WaveViewer/gtkwave/$(target)/.libs/,$(DTDEST)/wv/lib/,$(WV_DLIB_FILES))

$(DTDEST)/editor/.nedit%: $(DTSRC)/Editor/$(target)/.nedit%
	$(copy-file)

$(DTDEST)/editor/%: $(DTSRC)/Editor/$(target)/%
	$(copy-file)
	$(CHMOD) +x $@

$(DTDEST)/wv/lib/%: $(DTSRC)/WaveViewer/gtkwave/$(target)/.libs/%
	$(copy-file)

$(DTDEST)/wv/%: $(DTSRC)/WaveViewer/gtkwave/$(target)/%
	$(copy-file)

COM_FILES := $(wildcard $(DTSRC)/com/*)
COM_TARGETS := $(subst $(DTSRC)/com/,$(DTDEST)/com/,$(COM_FILES))

$(DTDEST)/com/%: $(DTSRC)/com/%
	$(copy-file)

#QTMTLIB := $(QTLIB)/libqt-mt.so.3
#QTMTLIB_TARGET := $(ARCH_DEST)/lib/libqt-mt.so.3
#
#$(QTMTLIB_TARGET): $(QTMTLIB)
#	$(copy-file)
#	$(CHMOD) 0755 $@

SMIQ := $(SOURCE_PATH)/CommonTools/SMIQ/$(target)/SMIQ
SMIQ_TARGET := $(EXTM_DIR)/cx/bin/SMIQ

$(SMIQ_TARGET): $(SMIQ)
	$(copy-file)

COPY_TARGETS := $(EDITOR_TARGETS) $(NEDIT_DOT_TARGETS) $(WV_TARGETS) $(WV_BIN_TARGETS) $(WV_LIB_TARGETS) $(WV_DLIB_TARGETS) $(COM_TARGETS) $(DUTEEPROM_TARGET) $(SMIQ_TARGET) $(FXPP_TARGET)


postbuild:: $(EXTM_TARGETS) $(COPY_TARGETS)
