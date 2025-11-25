include /vobs/lc-comp/cosmos/environment/make/base.mk

#------------------------------------------------------------------------------
# Definitions.
#------------------------------------------------------------------------------

API_GP_PATH := $(TARGET_DEST)/common/UnisonAPIGP
API_GP_BUILD_PATH := /vobs/release/common/UnisonAPIGP
export API_GP_BUILD_PATH

# BEGIN NEW_DOXYGEN
# This section is for use with newer versions of doxygen (tested with 1.9.4)
# if we have to support both older and newer versions of doxygen at the same time
# If the ENABLED_SECTIONS environment variable is set to NEW_DOXY_HIDEREFS_COMMAND_AVAILABLE,
# and the ENABLED_SECTIONS section of UnisonAPIGP.cfg is set to the environment variable,
# we can hide the hiderefs command from older versions of doxygen that do not support it
# in the header files like this:
# @cond NEW_DOXY_HIDEREFS_COMMAND_AVAILABLE
# @hiderefs
# @endcond
# void foo(int x);
# DOXY_VERSION := $(shell $(DOXYGEN) -h | sed 1q | sed 's/Doxygen version \(.*\)/\1/')

# DOXY_MAJOR := $(shell echo $(DOXY_VERSION) | cut -f1 -d.)
# DOXY_MINOR := $(shell echo $(DOXY_VERSION) | cut -f2 -d.)
# DOXY_REV   := $(shell echo $(DOXY_VERSION) | cut -f3 -d.)
# DOXY_VER_TOTAL := $$(( $$(( $(DOXY_MAJOR) * 1000000 )) + $$(( $(DOXY_MINOR) *   1000 )) + $(DOXY_REV)))
# DOXY_HAS_HIDEREF := $(shell [ $(DOXY_VER_TOTAL) -ge  1009004 ] && echo true || echo false )

# ifeq ($(DOXY_HAS_HIDEREF), true)
# ENABLED_SECTIONS := NEW_DOXY_HIDEREFS_COMMAND_AVAILABLE
# else
# ENABLED_SECTIONS :=
# endif
# export ENABLED_SECTIONS
# END NEW_DOXYGEN

# We include the config file to get the definition of $(INPUT)
include inputList.cfg

#------------------------------------------------------------------------------
# Rules.
#------------------------------------------------------------------------------
include AddOns/AddOnsLink.mk # needed to create AddOnsDocLink.dox file seen in $(INPUT)

prebuild:: $(API_GP_BUILD_PATH)/

%/:
	$(MKDIR) -p $@

postbuild::	$(API_GP_PATH)/unison.gpdb

# the reason for the "$(RM) -rf $(API_GP_BUILD_PATH)/*" is to ensure that all
# output from doxygen is re-written so that siblings are nicely grouped and
# can be winked-in by developer views. -brinaldo 2012-04-12

export GPDB_DOXYGEN_PATH := $(DOXYGEN_DIR)/bin/doxygen

$(API_GP_PATH)/unison.gpdb: $(INPUT)
	$(RM) -rf $(API_GP_BUILD_PATH)/*
	$(RM) -f UnisonAPIGP_doxy_warn.log
	$(DOXYGEN_DIR)/bin/doxygen UnisonAPIGP.cfg
	$(CAT) UnisonAPIGP_doxy_warn.log
	$(TEST) ! -s UnisonAPIGP_doxy_warn.log
	$(TEST) -d $(TARGET_DEST)
	$(MKDIR) -p $(API_GP_PATH)
	$(ARCH_DEST)/bin/gp_db_generator -xml $(API_GP_BUILD_PATH)/xml $@
	$(CHMOD) 664 $@


clean::
	$(RM) -rf $(API_GP_BUILD_PATH) $(API_GP_PATH)

