include /vobs/lc-comp/cosmos/environment/make/testscape_base.mk

DIR_TREE := \
	$(OVI_LIBDIR)/ \
	$(EXTM_DIR)/cx/bin/ \
	$(DTDEST)/editor/ \
	$(DTDEST)/patternmgr/ \
	$(DTDEST)/ddpview/ \
	$(DTDEST)/fxpp/ \
	$(DTDEST)/wv/.libs/ \
	$(DTDEST)/wv/bin/ \
	$(DTDEST)/wv/lib/ \


prebuild:: $(DIR_TREE) $(OVI_LIBDIR)/libhss.so

%/:
	$(MKDIR) -p $@

$(OVI_LIBDIR)/libhss.so: /vobs/ltx_drivers/hss_driver/libhss.so
	$(copy-file)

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
	date | paste release_version - > $(EXTM_DIR)/cx/doc/CXRevisionData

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
	$(LN) -s $(OEM_SRC)/Doc/overview.ppvi.hlp $@

$(EXTM_DIR)/hvvi/doc/overview.hvvi.hlp:
	$(LN) -s $(OEM_SRC)/Doc/overview.hvvi.hlp $@

$(EXTM_DIR)/ovi/doc/overview.ovi.hlp:
	$(LN) -s $(OEM_SRC)/Doc/overview.ovi.hlp $@

$(EXTM_DIR)/dsp/doc/overview.dsp.hlp:
	$(LN) -s $(OEM_SRC)/Doc/overview.dsp.hlp $@

$(EXTM_DIR)/ddp/doc/overview.ddp.hlp:
	$(LN) -s $(OEM_SRC)/Doc/overview.ddp.hlp $@

$(EXTM_DIR)/rf/doc/overview.rf.hlp:
	$(LN) -s $(OEM_SRC)/Doc/overview.rf.hlp $@

$(EXTM_DIR)/dighs/doc/overview.dighs.hlp:
	$(LN) -s $(OEM_SRC)/Doc/overview.dighs.hlp $@

$(EXTM_DIR)/awghs/doc/overview.awghs.hlp:
	$(LN) -s $(OEM_SRC)/Doc/overview.awghs.hlp $@

$(EXTM_DIR)/fcs/doc/overview.fcs.hlp:
	$(LN) -s $(OEM_SRC)/Doc/overview.fcs.hlp $@

$(EXTM_DIR)/qfvi/doc/overview.qfvi.hlp:
	$(LN) -s $(OEM_SRC)/Doc/overview.qfvi.hlp $@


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

PATTERN_MGR := $(DTSRC)/PatternMgr/$(target)/PatternMgr
PATTERN_MGR_TARGET := $(DTDEST)/patternmgr/PatternMgr

$(PATTERN_MGR_TARGET): $(PATTERN_MGR)
	$(copy-file)

DDPVIEW := $(DTSRC)/DdpView/$(target)/DdpView
DDPVIEW_TARGET := $(DTDEST)/ddpview/DdpView

$(DDPVIEW_TARGET): $(DDPVIEW)
	$(copy-file)

FXPP := $(SOURCE_PATH)/FxPP/$(target)/FxPP
FXPP_TARGET := $(DTDEST)/fxpp/FxPP

$(FXPP_TARGET): $(FXPP)
	$(copy-file)

QTMTLIB := $(QTLIB)/libqt-mt.so.3
QTMTLIB_TARGET := $(OVI_LIBDIR)/libqt-mt.so.3

$(QTMTLIB_TARGET): $(QTMTLIB)
	$(copy-file)

SMIQ := $(SOURCE_PATH)/CommonTools/SMIQ/$(target)/SMIQ
SMIQ_TARGET := $(EXTM_DIR)/cx/bin/SMIQ

$(SMIQ_TARGET): $(SMIQ)
	$(copy-file)

DUTEEPROM := $(SOURCE_PATH)/CommonTools/DutEEProm/$(target)/duteeprom
DUTEEPROM_TARGET := $(EXTM_DIR)/cx/bin/duteeprom

$(DUTEEPROM_TARGET): $(DUTEEPROM)
	$(copy-file)

COPY_TARGETS := $(EDITOR_TARGETS) $(NEDIT_DOT_TARGETS) $(WV_TARGETS) $(WV_BIN_TARGETS) $(WV_LIB_TARGETS) $(WV_DLIB_TARGETS) $(COM_TARGETS) $(PATTERN_MGR_TARGET) $(DUTEEPROM_TARGET) $(SMIQ_TARGET) $(QTMTLIB_TARGET) $(FXPP_TARGET) $(DDPVIEW_TARGET)


postbuild:: $(EXTM_TARGETS) $(COPY_TARGETS)

