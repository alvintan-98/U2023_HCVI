include /vobs/lc-comp/cosmos/environment/make/base.mk

MKRPM_FILES := $(notdir Packages/LTXC3rdParty/LTXCgen3rdParty.spec.tmpl Packages/LTXC3rdParty/make3rdPartyrpm Packages/LTXC3rdParty/README.txt)
MKRPM_DEST := $(TARGET_DEST)/3pdi/rpmutils
MKRPM_TARGETS := $(addprefix $(MKRPM_DEST)/,$(MKRPM_FILES))

$(MKRPM_DEST)/%: Packages/LTXC3rdParty/%
	$(MKDIR) -p $(dir $@)
	$(CP) $< $(MKRPM_DEST)/$(<F)
	$(CHMOD) 755 $(MKRPM_DEST)/$(<F)

executable:: $(MKRPM_TARGETS)
