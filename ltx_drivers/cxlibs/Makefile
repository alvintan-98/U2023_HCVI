include /vobs/lc-comp/cosmos/environment/make/base.mk

library:: cxlibs

TESTSCAPE_DIR := /vobs/testscape

cxlibs:
	$(MAKE) -C gnu -k --directory=$(TESTSCAPE_DIR) garbage
	$(MAKE) -C gnu -k --directory=$(TESTSCAPE_DIR) oemlib

$(ARCH_DEST)/$(COPY_SRC)/%: $(COPY_SRC)/%
	$(copy-file)

clean::
	$(MAKE) -C gnu -k --directory=$(TESTSCAPE_DIR) clean
	$(RM) -rf $(COPY_DEST_FILES)
