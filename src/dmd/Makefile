include /vobs/lc-comp/cosmos/environment/make/base.mk

SITE_CONFIG := $(wildcard /vobs/dmd/system/sys/* /vobs/dmd/system/sys/*/* /vobs/dmd/system/sys/*/*/*)
SITE_CONFIG_DEST := $(SITE_CONFIG:/vobs/dmd/system/%=$(ARCH_DEST)/SiteConfig/%)

postbuild:: $(SITE_CONFIG_DEST)

$(ARCH_DEST)/SiteConfig/sys/%: /vobs/dmd/system/sys/%
	$(copy-file-or-directory)
