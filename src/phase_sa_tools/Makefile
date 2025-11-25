include /vobs/lc-comp/cosmos/environment/make/base.mk

prebuild:: install_wx_libs install_gnuplot install_xsnap install_plplot

VENDOR_DIR := /vobs/vendor
LIB_DEST := $(LIB)/vendor

LTXPLOT_LOCAL := $(VENDOR_DIR)/gnuplot/ltxplot
LTXPLOT_DEST := $(ARCH_DEST)/bin/ltxplot

XSNAP_LOCAL := $(VENDOR_DIR)/xsnap/i686/xsnap
XSNAP_DEST := $(ARCH_DEST)/bin/xsnap

WX_LIBS_LOCAL := $(wildcard $(WX_LIBS_DIR)/libwx*)
WX_LIBS_DEST := $(WX_LIBS_LOCAL:$(WX_LIBS_DIR)/%=$(ARCH_DEST)/$(LIB_DEST)/%)

PLPLOT_LIBS_DIR := $(PLPLOT_DIR)/lib
PLPLOT_LIBS_LOCAL := $(wildcard $(PLPLOT_LIBS_DIR)/lib*)
PLPLOT_LIBS_DEST := $(PLPLOT_LIBS_LOCAL:$(PLPLOT_LIBS_DIR)/%=$(ARCH_DEST)/$(LIB_DEST)/%)

PLPLOT_DRIVERS_DIR := $(PLPLOT_DIR)/lib/plplot5.9.8/driversd
PLPLOT_DRIVERS_LOCAL := $(wildcard $(PLPLOT_DRIVERS_DIR)/*)
PLPLOT_DRIVERS_DEST := $(PLPLOT_DRIVERS_LOCAL:$(PLPLOT_DRIVERS_DIR)/%=$(ARCH_DEST)/$(LIB_DEST)/plplot/%)

PLPLOT_SHARED_DIR := $(PLPLOT_DIR)/share/plplot5.9.8
PLPLOT_SHARED_LOCAL := $(wildcard $(PLPLOT_SHARED_DIR)/*)
PLPLOT_SHARED_DEST := $(PLPLOT_SHARED_LOCAL:$(PLPLOT_SHARED_DIR)/%=$(ARCH_DEST)/$(LIB_DEST)/plplot/%)

install_wx_libs: $(WX_LIBS_DEST)

install_plplot: $(PLPLOT_LIBS_DEST) $(PLPLOT_DRIVERS_DEST) $(PLPLOT_SHARED_DEST)

install_gnuplot: $(LTXPLOT_DEST)

install_xsnap: $(XSNAP_DEST)

clean::
	$(RM) -f $(LTXPLOT_DEST)
	$(RM) -f $(XSNAP_DEST)
	$(RM) -f $(WX_LIBS_DEST)
	$(RM) -f $(PLPLOT_LIBS_DEST)
	$(RM) -f $(PLPLOT_DRIVERS_DEST)
	$(RM) -f $(PLPLOT_SHARED_DEST)
	

$(ARCH_DEST)/$(LIB_DEST)/plplot/%.fnt: $(PLPLOT_SHARED_DIR)/%.fnt
	$(copy-file)

$(ARCH_DEST)/$(LIB_DEST)/plplot/%.pal: $(PLPLOT_SHARED_DIR)/%.pal
	$(copy-file)

$(ARCH_DEST)/$(LIB_DEST)/plplot/%.map: $(PLPLOT_SHARED_DIR)/%.map
	$(copy-file)

$(ARCH_DEST)/$(LIB_DEST)/plplot/%: $(PLPLOT_DRIVERS_DIR)/%
	$(copy-file)

$(ARCH_DEST)/$(LIB_DEST)/libqsastime%:  $(PLPLOT_LIBS_DIR)/libqsastime%
	$(copy-file-or-directory-or-link)	

$(ARCH_DEST)/$(LIB_DEST)/libpl%: $(PLPLOT_LIBS_DIR)/libpl%
	$(copy-file-or-directory-or-link)

$(ARCH_DEST)/$(LIB_DEST)/libwx%: $(WX_LIBS_DIR)/libwx%
	$(copy-file-or-directory-or-link)

$(XSNAP_DEST): $(XSNAP_LOCAL)
	$(copy-file)
	$(CHMOD) 555 $@

$(LTXPLOT_DEST): $(LTXPLOT_LOCAL)
	$(copy-file)
	$(CHMOD) 555 $@

