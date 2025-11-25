include /vobs/lc-comp/cosmos/environment/make/base.mk

prebuild:: $(ARCH_DEST)/gdt_support

$(ARCH_DEST)/gdt_support:
	$(MKDIR) -p $(ARCH_DEST)
	$(MKDIR) -p $(TARGET_DEST)/common/gdt_support
	$(LN) -s -f ../common/gdt_support $(ARCH_DEST)/gdt_support

