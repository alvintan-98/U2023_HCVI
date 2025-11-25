#------------------------------------------------------------------------------
#
# Include this makefile if you need to copy and build addon files.
#
# LIB_TYPE and COPY_SOURCES variables must be set before including this file.
#
#------------------------------------------------------------------------------

include /vobs/lc-comp/cosmos/environment/make/base.mk

# Variables
DRIVER_NAME := thor

include /vobs/build/PluginRevs/$(DRIVER_NAME).mk

UNISON_ADDON_DEV := $(TARGET_DEST)/unison_addons
COPY_DEST_REV := $(UNISON_ADDON_DEV)/$(DRIVER_NAME)/$(RELEASE)/$(REVISION)
COPY_DEST := $(COPY_DEST_REV)/$(LIB_TYPE)
CDB_DEST := $(COPY_DEST_REV)/$(ARCH_NAME)

ifneq ($(wildcard Makefile.3pdi), )
COPY_SOURCES += Makefile
endif

include /vobs/lc-comp/cosmos/environment/make/copy.mk

# Rules
ifneq ($(wildcard Makefile.3pdi), )
ifneq (,$(findstring unit_test,$(LIB_TYPE)))
buildtest::
else
postbuild::
endif
	$(MAKE) -C gnu -k CUSTOMER_DIR=$(ARCH_DEST) BUILD_BITS=$(BUILD_BITS) --directory=$(COPY_DEST) clean build

doc::
	$(MAKE) -C gnu -k CUSTOMER_DIR=$(ARCH_DEST) --directory=$(COPY_DEST) doc

#	echo "Doc skipped"

clean::
ifneq (,$(findstring unit_test,$(LIB_TYPE)))
	$(RM) -rf $(COPY_DEST)
else
	$(CP) -rf --remove-destination --preserve=mode Makefile.3pdi $(COPY_DEST)/Makefile
	$(MAKE) -C gnu -k CUSTOMER_DIR=$(ARCH_DEST) BUILD_BITS=$(BUILD_BITS) --directory=$(COPY_DEST) clean
	$(RM) -rf $(COPY_DEST)/Makefile
endif
endif

$(COPY_DEST)/Makefile: Makefile.3pdi
	$(copy-file)

LOG_SRC = $(wildcard $(COPY_DEST)/$(ARCH_NAME)/*.ut-out.txt)
ifneq (,$(LOG_SRC))
LOG_DEST:= $(patsubst $(TARGET_DEST)/%,$(WORKING_DEST)/test_logs/%,$(COPY_DEST))

runtest:: $(LOG_DEST)/$(notdir $(LOG_SRC))

$(LOG_DEST)/%.ut-out.txt: $(LOG_SRC)
	$(RM) -f $(dir $@)
	$(MKDIR) -p $(dir $@)
	ln -s $< $@
endif
