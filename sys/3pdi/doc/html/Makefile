include /vobs/lc-comp/cosmos/environment/make/base.mk

TEMPLATES := $(wildcard *Template.html)
HTMLS     := $(TEMPLATES:%Template.html=%.html)
YEAR      := $(shell date '+%Y')

prebuild::	$(HTMLS)

%.html:	%Template.html
	sed -e "s/TARGET_NAME/$(RELEASE)/" -e "s/THIS_YEAR/$(YEAR)/" $^ > $@

clean::
	$(RM) -rf $(HTMLS)

