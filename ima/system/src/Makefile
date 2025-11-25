include /vobs/lc-comp/cosmos/environment/make/base.mk

DEST_FILES := \
	$(ARCH_DEST)/sys/NewLotDmd.xml \
	$(ARCH_DEST)/sys/NewLotUnison.xml \

prebuild:: $(DEST_FILES)

$(ARCH_DEST)/include/ima/%: /vobs/ima/system/include/%
	$(copy-file)

$(ARCH_DEST)/sys/%.xml: /vobs/ima/system/sys/%.xml
	$(copy-file)

clean::
	$(RM) -rf $(DEST_FILES)
