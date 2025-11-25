ifneq "$(OSTYPE)" "linux"

# This actually only copies files, but it used by copy.mk
define copy-file-or-directory-or-link
	if not exist $(call slash,$(dir $@)) md $(call slash,$(dir $@))
	copy $(call slash,$<) $(call slash,$@)
endef

build::	prebuild

endif

include $(VOBS)/lc-comp/cosmos/environment/make/copy.mk
