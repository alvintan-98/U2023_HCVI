include /vobs/lc-comp/cosmos/environment/make/base.mk

prebuild:: $(ARCH_DEST)/SiteConfig/options.cfg

$(ARCH_DEST)/SiteConfig/options.cfg: options.cfg
	$(copy-file)
	$(CHMOD) a+w $@

