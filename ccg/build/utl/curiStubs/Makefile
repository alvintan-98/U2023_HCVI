#
# To build directly from here.
# ${dt}/getValueForIfCommand.sh UTL /vobs/ccg/build/utl/curiStubs install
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

curiStubs_options=$(common_options)

ifneq ("$(ARCH_DEST)", "")


CURI_STUBS_LIB_OUTDIR?=$(ARCH_DEST)/lib
curiStubs_options+=LIB_OUTDIR=$(CURI_STUBS_LIB_OUTDIR)

endif

install::
	@(cd /vobs/ccg/build/distro/curi/unison && clearmake -C gnu $(curiStubs_options) curi_stubs )
