include /vobs/lc-comp/cosmos/environment/make/base.mk

LTX_DIR := $(ARCH_DEST)
LTX_EXTM_DIR := $(ARCH_DEST)/extm
TESTSCAPE_DIR := /vobs/testscape
EXTM_DIR := $(TESTSCAPE_DIR)/Extm/extm

FILE_MODE := 0755

EXTM_FILES := \
        $(wildcard $(EXTM_DIR)/ovi/inventory/*) \
	$(wildcard $(EXTM_DIR)/ovi/uic/*) \

DEST_EXTM_FILES := $(subst $(EXTM_DIR),$(LTX_EXTM_DIR),$(EXTM_FILES))



DEST_LINKS := \
              $(LTX_DIR)/help \

DEST_OTHERS := \
            $(LTX_EXTM_DIR)/cx/bin/caldump \
            $(LTX_EXTM_DIR)/cx/bin/set_gpib_addr \
            $(LTX_EXTM_DIR)/cx/bin/SMIQ \
            $(LTX_EXTM_DIR)/cx/bin/rs_ext_ref \
            $(LTX_EXTM_DIR)/cx/cx_data/sys_pwr_up \
            $(LTX_EXTM_DIR)/cx/cx_data/user_config \
            $(LTX_DIR)/sys/extm_ta.lib \


postbuild:: $(DEST_EXTM_FILES) \
            $(DEST_LINKS) \
            $(DEST_OTHERS)

$(LTX_DIR)/sys/extm_ta.lib: extm_ta.lib
	$(copy-file)
	$(CHMOD) $(FILE_MODE) $@

$(LTX_EXTM_DIR)/cx/bin/rs_ext_ref: rs_ext_ref
	$(copy-file)
	$(CHMOD) $(FILE_MODE) $@

$(LTX_EXTM_DIR)/cx/cx_data/sys_pwr_up: sys_pwr_up
	$(copy-file)
	$(CHMOD) $(FILE_MODE) $@

$(LTX_EXTM_DIR)/cx/cx_data/user_config: user_config
	$(copy-file)
	$(CHMOD) $(FILE_MODE) $@

$(LTX_DIR)/help:
	(cd $(LTX_DIR); $(LN) -fs ../common/help .)

$(LTX_EXTM_DIR)/%: $(EXTM_DIR)/%
	$(copy-file)
	$(CHMOD) $(FILE_MODE) $@

