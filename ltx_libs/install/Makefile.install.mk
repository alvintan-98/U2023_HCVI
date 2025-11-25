include /vobs/lc-comp/cosmos/environment/make/base.mk

INSTL_FILES := \
	/vobs/ltx_libs/install/Packages/RpmGen \
	/vobs/ltx_libs/install/Components/makeComp \
	/vobs/ltx_libs/install/wsConfig \
	$(RELEASE_NUMBER_FILE) \

COPY_DEST := $(WORKING_DEST)/install
COPY_SOURCES := \
	PackageVersions \
	burn_cd \
	PkgList.$(ARCH_NAME) \
	makeMedia \

prebuild::
	$(MKDIR) -p $(WORKING_DEST)/install
	cleartool catcs > $(WORKING_DEST)/install/ConfigSpec.`date +%Y-%m-%d:%H:%M:%S`
	rsync -a $(INSTL_FILES) $(COPY_DEST)/
	rsync -a wsConfig.sh $(TARGET_DEST)/common/scripts/wsConfig
	echo $(PROJECT) > $(WORKING_DEST)/install/projectName
	echo $(CORE_REVISION) > $(WORKING_DEST)/install/core.version

include /vobs/lc-comp/cosmos/environment/make/copy.mk
