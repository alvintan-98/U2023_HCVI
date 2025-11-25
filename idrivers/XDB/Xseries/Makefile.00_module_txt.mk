include /vobs/lc-comp/cosmos/environment/make/base.mk
include include.mk

# This is the first Makefile executed.
#
# Phase "prebuild" generates "Module/*.txt" files
# which are needed by subsequent Makefiles.

#------------------------------------
# This make rule will remove the unwanted derived object only if
# it is an eclipsed file.
.PHONY: always_clean
always_clean:
	$(RM) -f RDBU.xml
	@echo "Checking for obsolete derived objects:"
	for file in $(ALWAYS_CLEAN_LIST); do \
		echo "Deleting obsolete derived object: rm -rf $$file" ; \
		$(RM) -rf $$file ; \
	done

#------------------------------------
clean::
	$(RM) -f 00_module_txt.done
	$(RM) -f $(DOC_XMLS) 00_module_txtfiles.done
	$(RM) -fr Module
	$(RM) -f $(patsubst %,%.txt,$(DOC_PATHS))
	$(RM) -f $(patsubst %,%.err,$(DOC_PATHS))
	$(RM) -fr Downloads
	$(RM) -fr $(ANTIWORD_TXT)

#------------------------------------
prebuild:: Downloads 00_module_txt.done

# The actual target (Module/*.txt) filenames are not known until after this command runs.
00_module_txt.done:
	$(RdbuGen) -i $(RDBUDIR) -o Module
	wc -l Module/*.txt > $@

#------------------------------------
# Download fresh copies of the "doc" files, and see if they are new
# txt_diffs has are no build order requirements.  It can be done at any time
# by a developer or script (but NOT the build).

update_check:   txt_diffs

WGET = /usr/bin/wget

Downloads:
	mkdir -p Downloads

Downloads/DIGHSB.doc:	Downloads
	$(WGET) --output-document=$@ --output-file=$(@:%.doc=%.log) $(DIGHSB.pdeng)

Downloads/AWGHSB.doc:	Downloads
	$(WGET) --output-document=$@ --output-file=$(@:%.doc=%.log) $(AWGHSB.pdeng)

Downloads/QFVI.doc:	Downloads
	$(WGET) --output-document=$@ --output-file=$(@:%.doc=%.log) $(QFVI.pdeng)

$(ANTIWORD_TXT):
	ANTIWORDHOME=../Phoenix/antiword ../Phoenix/antiword/antiword -w 100 $(@:%.txt=%.doc) > $@

$(TXT_DIFFS):	FuncSpec/$(@:%_diffs=%) Downloads/$(@:%_diffs=%)
	diff FuncSpec/$(@:%_diffs=%) Downloads/$(@:%_diffs=%) > Downloads/$@ || (echo Info: A new $(@:%.txt_diffs=%.doc) XDB file is available for cgmake $(@:.txt_diffs=.doc_update) ; sed -n -e 1d -e 3d -e '1,4s/^/Info: /p' Downloads/$@)

txt_diffs: $(DOWNLOADS) $(ANTIWORD_TXT) $(TXT_DIFFS)

