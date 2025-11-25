include /vobs/lc-comp/cosmos/environment/make/base.mk

# Special handling for xerces stuff

# XERCES stuff is copied from /vobs/source/third_party/xerces
# Commenting out related stuff from  this make file to avoid
# double copies and/or conflicts

#XERCES_LIBS := libxerces-c.so libxerces-c.so.27 libxerces-c.so.27.0
#XERCES_SRC := $(XERCES_LIBS:%=$(XERCES_DIR)/lib/%)
#XERCES_VOB := $(XERCES_LIBS:%=/vobs/release/$(ARCH_NAME)/$(LIB)/%)
#XERCES_TRG := $(XERCES_LIBS:%=$(ARCH_DEST)/$(LIB)/%)

COPY_SOURCES := \
	libRFAPI.so \
	libRFAPI.so.0 \
	libRFTools.so \
	libRFTools.so.0 \

COPY_SRC  := /vobs/release/$(ARCH_NAME)/$(LIB)
COPY_DEST := $(ARCH_DEST)/$(LIB)

# prebuild:: $(XERCES_TRG)

include /vobs/lc-comp/cosmos/environment/make/copy.mk

# We don't use copy-file-or-directory-or-link because we
# don't want to preserve symbolic links.

/vobs/release/$(ARCH_NAME)/$(LIB)/%: %
	$(copy-file)

#/vobs/release/$(ARCH_NAME)/$(LIB)/libxcerces%: $(XERCES_DIR)/lib/libxerces%
#	$(copy-file-or-link)

#$(ARCH_DEST)/$(LIB)/libxerces%: /vobs/release/$(ARCH_NAME)/$(LIB)/libxcerces%
#	$(copy-file-or-link)

#clean::
#	$(RM) -f $(XERCES_TRG)
#	$(RM) -f $(XERCES_VOB)
