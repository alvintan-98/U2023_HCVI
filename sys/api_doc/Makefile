include /vobs/lc-comp/cosmos/environment/make/base.mk

prebuild:: $(ARCH_DEST)/doc $(ARCH_DEST)/unison/ltx/docs

$(ARCH_DEST)/doc:
	$(LN) -s -f ../common/doc $@

$(ARCH_DEST)/unison/ltx/docs:
	$(LN) -s -f ../../../common/unison_doc $@

include /vobs/lc-comp/cosmos/environment/make/siblings.mk
