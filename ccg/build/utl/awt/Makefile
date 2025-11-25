#
# To build directly from here.
# ${dt}/getValueForIfCommand.sh UTL /vobs/ccg/build/utl/awt install
#
#
# If base.mk does not exist, this makefile will still work as long as ARCH_DEST is defined.
-include /vobs/lc-comp/cosmos/environment/make/base.mk

ifneq ("$(CADENCE_DIR)", "")
ARCH_DEST?=$(CADENCE_DIR)
endif

ifeq ("$(BUILD_TYPE)", "opt")
CFG?=Release
endif

CFG?=Debug

common_options?=CFG=$(CFG)

awt_options=$(common_options)

ifneq ("$(ARCH_DEST)", "")

# As this is a integration build and not an /opt/ateTools build
# we remove the AWT & DSP path structures and let the tester control
# these paths."


AWT_BIN_OUTDIR?=$(ARCH_DEST)/bin
AWT_LIB_OUTDIR?=$(ARCH_DEST)/lib
awt_options+=LIB_OUTDIR=$(AWT_LIB_OUTDIR) BIN_OUTDIR=$(AWT_BIN_OUTDIR) AWT_VERSION_INSTALL_PREFIX= AWT_VERSION_DSP_LIBRARY_PATH=$(AWT_LIB_OUTDIR)


endif

clean::
	@(cd /vobs/ccg/build/utl/distro/awt && clearmake -C gnu $(awt_options) clean)

install::
	@(cd /vobs/ccg/build/utl/distro/awt && clearmake -C gnu $(awt_options))
