include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_DEST := $(ARCH_DEST)/../common/dt
COPY_SOURCES := \
    XKeysymDB \
    profile_template \
    cshrc_template \
    kshrc_template \

include /vobs/lc-comp/cosmos/environment/make/copy.mk

DIR_LINK_SRC := ../common/dt
DIR_LINK_NAME := dt
DIR_LINK_TRG := $(ARCH_DEST)/$(DIR_LINK_NAME)

postbuild:: $(DIR_LINK_TRG)

$(DIR_LINK_TRG):
	(if [[ ! -e $@ ]]; then cd $(dir $@); $(LN) -s -f $(DIR_LINK_SRC) $(DIR_LINK_NAME); fi)
