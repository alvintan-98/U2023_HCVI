include /vobs/lc-comp/cosmos/environment/make/base.mk

TVVERS := 2022.2.30

TVDIR := $(ARCH_DEST)/vendor
TVSRC := /user/sw-opt/LTXCpkgs/totalview/totalview.$(TVVERS)
TVLNK := toolworks/totalview.$(TVVERS)
TV_INSTALL_ARGS :=  -nosymlink -install totalview-ltx -directory $(TVDIR)

# We got rid of 32 bit with 2016.05.01
TV_INSTALL_ARGS += -platform linux-x86-64

postbuild::	$(ARCH_DEST)/vendor/totalview

$(ARCH_DEST)/vendor/totalview:
	cd $(TVSRC);\
	./Install $(TV_INSTALL_ARGS)
	$(MKDIR) -p $(ARCH_DEST)/vendor
	cd $(ARCH_DEST)/vendor;\
	$(LN) -fs $(TVLNK) totalview


tvclean::
	rm -rf $(ARCH_DEST)/vendor/totalview $(ARCH_DEST)/vendor/toolworks
