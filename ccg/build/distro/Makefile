#
# To build directly from here.
# ${dt}/getValueForIfCommand.sh UTL /vobs/ccg/build/distro install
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
curiStubs_options=$(common_options)
faproc_options=$(common_options) SKIP_DEPS=true



ifneq ("$(ARCH_DEST)", "")

# As this is a integration build and not an /opt/ateTools build
# we remove the AWT & DSP path structures and let the tester control
# these paths."


AWT_BIN_OUTDIR?=$(ARCH_DEST)/bin
AWT_LIB_OUTDIR?=$(ARCH_DEST)/lib
awt_options+=LIB_OUTDIR=$(AWT_LIB_OUTDIR) BIN_OUTDIR=$(AWT_BIN_OUTDIR) AWT_VERSION_INSTALL_PREFIX= AWT_VERSION_DSP_LIBRARY_PATH=$(AWT_LIB_OUTDIR)


CURI_STUBS_LIB_OUTDIR?=$(ARCH_DEST)/lib
curiStubs_options+=LIB_OUTDIR=$(CURI_STUBS_LIB_OUTDIR)

#
# faproc goes into /ltx/com
# The link dir is where faproc can find libcuri.so during build, not runtime,
# the runtime is handled by the faproc makefile and uses /ltx/lib
# This link dir is actually where the stubs library compiled first can be found.
#
# We SPIP_DEPS as the curi stub is already built as the previous step in install.

FAPROC_BIN_OUTDIR?=$(ARCH_DEST)/com
FAPROC_CURI_LINK_DIR?=$(ARCH_DEST)/lib
EVXA_STATIC_LIB?=$(ARCH_DEST)/lib/libevxa.a

faproc_options+=BIN_OUTDIR=$(FAPROC_BIN_OUTDIR) CURI_LINK_DIR=$(FAPROC_CURI_LINK_DIR) EVXA_STATIC_LIB=$(EVXA_STATIC_LIB)

endif

install::
	@(cd awt && clearmake -C gnu $(awt_options))
	@(cd curi/unison && clearmake -C gnu $(curiStubs_options) curi_stubs )
	@(cd /vobs/ccg/platform/unison/faproc && clearmake -C gnu $(faproc_options))
