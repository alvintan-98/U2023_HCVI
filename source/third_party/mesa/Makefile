include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_DEST := $(ARCH_DEST)/vendor/mesa/

$(COPY_DEST): mesa.tbz
	$(MKDIR) -p $(COPY_DEST)
	$(TAR) xf $< -C $(COPY_DEST)
	touch $@

postbuild:: $(COPY_DEST)

.NO_WINK_IN: $(COPY_DEST)
