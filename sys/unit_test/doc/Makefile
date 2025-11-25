include /vobs/lc-comp/cosmos/environment/make/base.mk

HTML_FILES := $(filter-out Introduction.html LibOfUnisonObjects.html,$(wildcard *.html)) UnitTest++Copyright
HTML_DEST  := $(addprefix $(TARGET_DEST)/3pdi/doc/unit_test/,$(HTML_FILES))

doc:: $(HTML_DEST)

$(TARGET_DEST)/3pdi/doc/unit_test/%.html: %.html
	$(MKDIR) -p $(dir $@)
	./strip-internal-doc.pl $< > $@

$(TARGET_DEST)/3pdi/doc/unit_test/%: %
	$(copy-file)

