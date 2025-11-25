include /vobs/lc-comp/cosmos/environment/make/base.mk

# We are going to transfer BUILD_BITS to callee make file to control
 # 64 bit specific stuff. We default to 64 bit/
 ifeq ("$(BUILD_BITS)", "")
 BUILD_BITS := 64
 endif

 ifeq ("$(BUILD_BITS)", "64")
# The macro below is not used by CGEM, FLEX_LICENSING is used instead,
# but we keep it here to ease finding licensing disabled things in future
# - we could just search make files containing this macro across entire 
#   project
EXTRA64_ARGS := M64BIT_LICENSING_DISABLED=1 FLEX_LICENSING=false BUILD_BITS=64 MBITS_CURI=64
else
EXTRA64_ARGS :=
endif
#
#

library:: awt_make \

executable:: \
    $(ARCH_DEST)/bin/awt.jar \
    $(ARCH_DEST)/bin/awt \
    $(ARCH_DEST)/bin/AwtCustomizations.properties \
    $(ARCH_DEST)/bin/ComponentRegistry.xml \
    $(ARCH_DEST)/$(LIB)/libawtdsp.so \
    $(ARCH_DEST)/$(LIB)/libdspif.so \


ifeq "$(BUILD_TYPE)" "opt"
CFG := Release
else
CFG := Debug
endif

BUILD_OPTIONS := \
	CFG=$(CFG) \
	CCASE_MAKE_COMPAT=gnu \
	BIN_OUTDIR=/vobs/release/$(ARCH_NAME)/bin \
	LIB_OUTDIR=/vobs/release/$(ARCH_NAME)/$(LIB) \
	AWT_VERSION_INSTALL_PREFIX= \
	AWT_VERSION_DSP_LIBRARY_PATH= \

$(ARCH_DEST)/%: /vobs/release/$(ARCH_NAME)/%
	$(copy-file)

awt_make:
	$(MAKE) $(CGNU) $(JOPT) --directory=/vobs/lc-comp/csg_build/distro/awt $(BUILD_OPTIONS) $(EXTRA64_ARGS)

clean::
	$(MAKE) $(CGNU) $(JOPT) --directory=/vobs/lc-comp/csg_build/distro/awt $(BUILD_OPTIONS) clean

