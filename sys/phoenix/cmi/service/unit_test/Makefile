include /vobs/lc-comp/cosmos/environment/make/base.mk

#------------------------------------
# Our deliverable:

prebuild:: \
	$(ARCH_DEST)/python/scanCmiLogFile.py \

%/scanCmiLogFile.py: scanCmiLogFile.py
	$(copy-file)

clean::
	$(RM) -f $(ARCH_DEST)/python/scanCmiLogFile.py
