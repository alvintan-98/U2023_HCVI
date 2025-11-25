#
# To build directly from here.
# ${dt}/getValueForIfCommand.sh UTL /vobs/ccg/build/utl/faproc install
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

faproc_options=$(common_options) SKIP_DEPS=true



ifneq ("$(ARCH_DEST)", "")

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

clean::
	@(cd /vobs/ccg/platform/unison/faproc && clearmake -C gnu $(faproc_options) clean )

install::
	@(cd /vobs/ccg/platform/unison/faproc && clearmake -C gnu $(faproc_options))
