#
# To build directly from here.
# ${dt}/getValueForIfCommand.sh UTL /vobs/ccg/build/utl/awt install
#

# This turns off loading localBuild.defs in the project directory, these settings are used during debug.
MASTER_BATCH_BUILD?=true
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

TESTER_TYPE?=unison

common_options?=CFG=$(CFG) ARCH_DEST=$(ARCH_DEST) TESTER_TYPE=$(TESTER_TYPE) MASTER_BATCH_BUILD=$(MASTER_BATCH_BUILD)

awt_options=$(common_options)

ifneq ("$(ARCH_DEST)", "")

# As this is a integration build and not an /opt/ateTools build
# we remove the AWT & DSP path structures and let the tester control
# these paths."


AWT_BIN_OUTDIR?=$(ARCH_DEST)/bin
AWT_LIB_OUTDIR?=$(ARCH_DEST)/lib
awt_options+=LIB_OUTDIR=$(AWT_LIB_OUTDIR) BIN_OUTDIR=$(AWT_BIN_OUTDIR) AWT_VERSION_INSTALL_PREFIX= AWT_VERSION_DSP_LIBRARY_PATH=$(AWT_LIB_OUTDIR)


endif

# New build system used exectuable:: instead of install, link the two together, also making this the default build.

executable:: install

clean::
	@(cd /vobs/lc-comp/csg_build/distro/awt && clearmake -C gnu $(awt_options) clean)

install::
	@(cd /vobs/lc-comp/csg_build/distro/awt && clearmake -C gnu $(awt_options))
