include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_DEST := $(TARGET_DEST)/3pdi/bin
COPY_SOURCES := \
	3pdi_install \

MKRPM_FILES := $(notdir Packages/LTXC3rdParty/rpmgen Packages/LTXC3rdParty/specfile.tmpl Packages/LTXC3rdParty/post-in.tmpl Packages/LTXC3rdParty/post-un.tmpl)
MKRPM_DEST := $(TARGET_DEST)/3pdi/rpmutils
MKRPM_TARGETS := $(addprefix $(MKRPM_DEST)/,$(MKRPM_FILES))

$(MKRPM_DEST)/%: Packages/LTXC3rdParty/%
	$(MKDIR) -p $(dir $@)
	$(CP) $< $(MKRPM_DEST)/$(<F)
	$(CHMOD) 755 $(MKRPM_DEST)/$(<F)

prebuild:: $(MKRPM_TARGETS)

include /vobs/lc-comp/cosmos/environment/make/copy.mk
