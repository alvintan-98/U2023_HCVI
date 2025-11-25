include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk

install_diags::      diags library
diags::              prebuild $(addsuffix /diags, $(SUB_DIRS))

%/diags::
	/vobs/build/scripts/throttle $(MAKE) -C gnu -k --directory=$(dir $@) $(notdir $@)

