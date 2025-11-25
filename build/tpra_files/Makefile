include /vobs/lc-comp/cosmos/environment/make/base.mk

TPRA_DIR := $(TARGET_BASE)/tpra_files

$(TPRA_DIR)/$(UTL_TPRA_BUILD_NUMBER).tpra: tpra.template
	$(MKDIR) -p $(dir $@)
	sed -e "s/RELEASE/$(TARGET_NAME)/" -e "s/BUILDNUMBER/$(UTL_TPRA_BUILD_NUMBER)/g" $< > $@

$(TPRA_DIR)/LatestBuild.tpra: $(TPRA_DIR)/$(UTL_TPRA_BUILD_NUMBER).tpra
	$(copy-file)

prebuild:: $(TPRA_DIR)/LatestBuild.tpra

clean::
	$(RM) -rf $(TPRA_DIR)/$(UTL_TPRA_BUILD_NUMBER).tpra
	$(RM) -rf $(TPRA_DIR)/LatestBuild.tpra
