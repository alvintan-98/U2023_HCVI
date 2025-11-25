include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_DEST := $(TARGET_DEST)/common/scripts

COPY_SOURCES := \
    bt.gdb \
    collectUnisonData.sh \
    evx_arch_name \
    linperf \
    pkgUtil \
    postinstall \
    which_ltx \
    AL91_golden_rpms.lst \

COPY_DEST_FILES := $(addprefix $(COPY_DEST)/, $(COPY_SOURCES))

prebuild::  $(COPY_DEST_FILES)
	rsync -a /vobs/ltx_libs/install/wsConfig.sh $(COPY_DEST)/wsConfig

$(COPY_DEST)/%: /vobs/release/common/scripts/%
	$(copy-file-or-directory)

/vobs/release/common/scripts/%: %
	$(copy-file-or-directory)

clean::
	$(RM) -rf $(COPY_DEST_FILES)

