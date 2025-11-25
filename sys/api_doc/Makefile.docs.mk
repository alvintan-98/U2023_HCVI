include /vobs/lc-comp/cosmos/environment/make/base.mk

#------------------------------------------------------------------------------
# Definitions.
#------------------------------------------------------------------------------

DOXYGEN = $(DOXYGEN_DIR)/bin/doxygen # version now set in /vobs/lc-comp/cosmos/environment/make/paths.mk
API_HELP_PATH := $(UNISON_DOC_DEST)/UnisonAPI
API_HELP_BUILD_PATH := /vobs/release/common/unison_doc/UnisonAPI
export API_HELP_BUILD_PATH
FOOTER_HTML := html/UnisonAPIFooter.html
REF_HELP_DIR = ../../../../common/unison_doc
API_GP_PATH := $(TARGET_DEST)/common/UnisonAPIGP
YEAR := $(shell date '+%Y')

# BEGIN NEW_DOXYGEN
# The below section should be uncommented when we move to a newer version of doxygen
# Right now it checks for a version of Doxygen >= 1.9.4
# If the version of doxygen is at least 1.9.4 we will enable the hiderefs command
# Older versions of doxygen do not support this command, so we need to conditionally hide it from them
# The Doxygen config files UnisonAPIDocs.cfg and UnisonAPIGP.cfg must also be updated to move to the new doxygen
# 6/20/2022:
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


# This section should also be uncommented when we move to a new Doxygen, so we don't have .dox files show up in the online help
# INCLUDE_PATHS_TO_HIDE := $(wildcard /vobs/*/include/user) \
# 						 $(wildcard /vobs/idrivers/*/apps) \
# 						 $(wildcard /vobs/methods/*) \
# 						 $(wildcard /vobs/sys/api_doc/*) \
# 						 /vobs/sys/api_doc/shared_docs/idriversPerInstr \
# 						 /vobs/sys/doc/encryption_doc
# export INCLUDE_PATHS_TO_HIDE
# END NEW_DOXYGEN

# We include the config file to get the definition of $(INPUT)
include inputList.cfg

#------------------------------------------------------------------------------
# Rules.
#------------------------------------------------------------------------------
include AddOns/AddOnsLink.mk # needed to create AddOnsDocLink.dox file seen in $(INPUT)

prebuild:: $(API_HELP_BUILD_PATH)/ $(FOOTER_HTML)

postbuild:: $(TARGET_DEST)/common/unison_doc

%/:
	$(MKDIR) -p $@

doc::	$(API_HELP_PATH)/html/ReferenceHelpDir

export GPDB_DOXYGEN_PATH := $(DOXYGEN)

$(API_HELP_PATH)/html/ReferenceHelpDir: build_api_docs $(ARCH_DEST)/bin/gp_db_generator $(API_GP_PATH)/unison.gpdb
	$(TEST) -d $(TARGET_DEST)
	$(MKDIR) -p $(API_HELP_PATH)
	$(CP) --force --remove-destination --preserve=mode --recursive $(API_HELP_BUILD_PATH)/* $(API_HELP_PATH)
	-$(RM) -rf $(API_HELP_PATH)/html/ReferenceHelpDir
	$(LN) -sf $(REF_HELP_DIR) $(API_HELP_PATH)/html/ReferenceHelpDir
	$(ARCH_DEST)/bin/gp_db_generator -html $(API_HELP_BUILD_PATH)/html $(API_GP_PATH)/unison.gpdb

# BEGIN NEW_DOXYGEN
# need to copy all images to a staging area first to change the permissions on the files before having doxygen run
# Without this step, Doxygen 1.9.4 would try to overwrite an already present image file,
# but would fail since it doesn't have write permission on the destination file
# IMAGE_STAGING_AREA must match the IMAGE_PATH variable in UnisonAPIDocs.cfg
# IMAGE_SOURCE_DIRS were all the directories that had previously been in the IMAGE_PATH variable in UnisonAPIDocs.cfg

# IMAGE_SOURCE_DIRS := /vobs/sys/api_doc/img \
# 					 /vobs/sys/api_doc/img/drivers \
# 					 /vobs/sys/api_doc/img/math_bifs \
# 					 /vobs/sys/api_doc/img/SV \
# 					 /vobs/sys/doc/encryption_doc/img

# IMAGE_STAGING_AREA := /vobs/sys/api_doc/imgStagingArea
# export IMAGE_STAGING_AREA
# copy_images_to_staging_area:
# 	$(MKDIR) -m 775 -p $(IMAGE_STAGING_AREA)
# 	for image_dir in $(IMAGE_SOURCE_DIRS); \
# 		do $(FIND) $$image_dir -type f -exec $(CP) -f --target-directory=$(IMAGE_STAGING_AREA) {} + ;\
# 	done

# 	$(FIND) $(IMAGE_STAGING_AREA) -type f -exec $(CHMOD) 644 {} +
# END NEW_DOXYGEN

# the reason for the "$(RM) -rf $(API_HELP_BUILD_PATH)/*" is to ensure that all
# output from doxygen is re-written so that siblings are nicely grouped and
# can be winked-in by developer views. -brinaldo 2012-04-12

# BEGIN NEW_DOXYGEN
#build_api_docs: $(INPUT) $(FOOTER_HTML) copy_images_to_staging_area
#	$(RM) -rf $(API_HELP_BUILD_PATH)/* || true
# END NEW_DOXYGEN
build_api_docs: $(INPUT) $(FOOTER_HTML)
	-$(RM) -rf $(API_HELP_BUILD_PATH)/*
	-$(RM) -f UnisonAPIDocs_doxy_warn.log
	$(DOXYGEN) UnisonAPIDocs.cfg
	$(CP) img/splash.gif $(API_HELP_BUILD_PATH)/html/.
	bin/DoxyMTDetails.ksh -p $(API_HELP_BUILD_PATH)/html 2>> UnisonAPIDocs_doxy_warn.log
	$(CAT) UnisonAPIDocs_doxy_warn.log
	$(TEST) ! -s UnisonAPIDocs_doxy_warn.log
# BEGIN NEW_DOXYGEN
#	$(RM) -rf $(IMAGE_STAGING_AREA)
# END NEW_DOXYGEN
	$(TOUCH) $@

$(ARCH_DEST)/bin/gp_db_generator:
	$(MAKE) -k --directory=/vobs/src/4gl_tools/gp/ executable

$(API_GP_PATH)/unison.gpdb: $(ARCH_DEST)/bin/gp_db_generator
	$(MAKE) -k -f Makefile.gp.mk postbuild
	$(CHMOD) 644 $(API_GP_PATH)/unison.gpdb

$(FOOTER_HTML): html/UnisonAPIFooterTemplate.html
	sed -e "s/TARGET_NAME/$(RELEASE)/" -e "s/THIS_YEAR/$(YEAR)/" $^ > $@

$(TARGET_DEST)/common/unison_doc: 
	-$(RM) -f $@
	$(LN) -s ../../../common/unison_doc $@

clean::
# BEGIN NEW_DOXYGEN
#	$(RM) -rf build_api_docs $(FOOTER_HTML) $(API_HELP_BUILD_PATH) $(API_HELP_PATH) $(IMAGE_STAGING_AREA)
# END NEW_DOXYGEN
	-$(RM) -rf build_api_docs $(FOOTER_HTML) $(API_HELP_BUILD_PATH) $(API_HELP_PATH)
