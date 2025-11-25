ifeq "$(OSTYPE)" "linux"
	include /vobs/lc-comp/cosmos/environment/make/siblings.mk
else

ifeq ($(origin MAKEFILES), undefined)
    MAKEFILES := $(wildcard Makefile.*.mk)
endif

build::   $(addsuffix .build,$(MAKEFILES))
test::    $(addsuffix .test,$(MAKEFILES))
clean::   $(addsuffix .clean,$(MAKEFILES))

%.build::
	$(MAKE) -C gnu -k -f $(basename $@) $(subst .,,$(suffix $@))

%.test::
	$(MAKE) -C gnu -k -f $(basename $@) $(subst .,,$(suffix $@))

%.clean::
	$(MAKE) -C gnu -k -f $(basename $@) $(subst .,,$(suffix $@))

endif