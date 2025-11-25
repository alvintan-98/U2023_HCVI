#
# To build directly from here.
# clearmake -C gnu prebuild
# clearmake -C gnu executable
#
# This turns off loading localBuild.defs in the project directory, these settings are used during debug.
MASTER_BATCH_BUILD?=true

MAKE_CMD?=clearmake -C gnu

# If base.mk does not exist, this makefile will still work as long as ARCH_DEST is defined.
-include /vobs/lc-comp/cosmos/environment/make/base.mk

# Defines some base CSG locations.
include /vobs/lc-comp/csg_build/makeTemplates/makefile.baseLocations

ifneq ("$(CADENCE_DIR)", "")
ARCH_DEST?=$(CADENCE_DIR)
endif

ifeq ("$(BUILD_TYPE)", "opt")
CFG?=Release
endif

CFG?=Debug

ifneq ("$(ARCH_DEST)", "")

DIST_OUTDIR?=$(shell cd `readlink -f $(ARCH_DEST)` ; cd ../common ; pwd)

BUILD_TO?=$(ARCH_DEST)

LIB_OUTDIR?=$(BUILD_TO)/lib

utl_options+=LIB_OUTDIR=$(LIB_OUTDIR) DIST_OUTDIR=$(DIST_OUTDIR)

endif

TESTER_TYPE?=unison


# We do not build curiStubs on enVision, so lets point the includes to the vobs
ifeq ("$(TESTER_TYPE)", "enVision")
utl_options+=INC_OUTDIR=$(CSG_CORE)/curi/controller/common/native
endif

utl_options+=CFG=$(CFG) TESTER_TYPE=$(TESTER_TYPE) ARCH_DEST=$(ARCH_DEST) MASTER_BATCH_BUILD=$(MASTER_BATCH_BUILD) SKIP_DEPS=true


# Targets

# We must make with the vobs makefile as CURI may not be installed on the
# system, and prebuild created a makefile link to CURI outside the vobs.
executable::
	@(cd $(DIST_OUTDIR)/evxaDemo && $(MAKE_CMD) -f $(CSG_BUILD)/makeTemplates/curi_project.makefile $(utl_options))

prebuild::
	@(cd $(CSG_PLATFORM)/unison/evxaDemo && $(MAKE_CMD) $(utl_options) project_distribution)
	@(cd $(ARCH_DEST) && if [ ! -e evxaDemo ] ; then ln -s ../common/evxaDemo . ; fi )

clean::
	(cd $(CSG_PLATFORM)/unison/evxaDemo && $(MAKE_CMD) $(cgem_options) clean )
	(cd $(CSG_PLATFORM)/unison/evxaDemo && $(MAKE_CMD) $(cgem_options) clean_project_distribution )
