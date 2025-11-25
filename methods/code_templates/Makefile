include /vobs/lc-comp/cosmos/environment/make/base.mk

SRC_DEST_DIR :=  $(ARCH_DEST)/unison/ltx/code_templates/
SRC_COPY_FILES := $(wildcard *.template)

SOURCES_DEST := $(SRC_COPY_FILES:%=$(SRC_DEST_DIR)/%)


prebuild:: $(SOURCES_DEST)

clean::
	$(RM) -f $(SOURCES_DEST)

$(SRC_DEST_DIR)/%: %
	$(copy-file)
