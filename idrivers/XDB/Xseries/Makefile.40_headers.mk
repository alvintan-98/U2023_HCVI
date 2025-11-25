include /vobs/lc-comp/cosmos/environment/make/base.mk
include include.mk

# This must be the last Makefile.sibling in this directory.
# It is dependent on all of the other Makefile's

# prebuild generates derived header files
# so they can be used by the other parts of the build.

prebuild:: $(CPPLIST) 40_headers.done

# This phase creates python and html files,
# and delivers them into the build target
# These can be done in any phase, but must be after $(CPPLIST)

# NO_WINK_IN
# do not wink-in in developer views since winking in take twice as long
# as actually building, there is no point to attempt wink-in
.NO_WINK_IN: $(PYTLIST) $(XSLIST) $(HILIST) $(INDEX_FILES)

doc:: $(PYTLIST) $(XSLIST) $(HILIST) $(INDEX_FILES)

HTML_DIR := derived/html
HTML_DSTDIR := $(TARGET_DEST)/inhouse/XDB/html/$(TESTER_TYPE)

PY_SRCDIR := derived/python
PY_DSTDIR := $(TARGET_DEST)/inhouse/python/$(TESTER_TYPE)

PY_TARGETS := $(patsubst %.xml,$(PY_DSTDIR)/%.py,$(INSTLIST))

# Moving these to the doc phase means that users can avoid building this
# by skipping the doc phase (as many already do).  It also moves this to
# a phase after postbuild allowing the build to be usable sooner.
# -brinaldo 2015-03-26

doc:: $(HTML_DSTDIR) $(PY_TARGETS)

$(HTML_DSTDIR): $(HTML_DIR)
	$(RM) -rf $@
	$(MKDIR) -p $@
	$(RSYNC) -lrpgo $</ $@/

$(PY_DSTDIR)/%.py: $(PY_SRCDIR)/%.py
	$(copy-file)


clean::
	$(RM) -f    40_headers.done
	$(RM) -fr   derived/registers
	$(RM) -fr   derived/python
	$(RM) -fr   derived/html
	$(RM) -fr   $(PY_DSTDIR)
	$(RM) -fr   $(HTML_DSTDIR)
#------------------------------------

# This rule makes $(CPPLIST), one at a time
derived/registers/%.h: %.xml
	$(RM) -f $@
	$(MKDIR) -p $(@D)
	$(CppGen) -i $< -o $@

40_headers.done:
	wc -l derived/registers/*.h > $@

#------------------------------------
# This rule makes $(INDEX_FILES), all at once
$(INDEX_FILES) : $(XSLIST) $(HILIST)
	$(RM) -f $(INDEX_FILES) HtmMergeLog.txt
	$(HtmMerge) -i derived/html

#------------------------------------

# This rule makes $(PYTLIST), one at a time
derived/python/%.py: %.xml
	$(RM) -f $@
	$(MKDIR) -p $(@D)
	$(PytGen) -i $< -o $@

# This rule makes $(HILIST), one at a time
derived/html/%/index.htm: %.xml $(XSLIST) 
	$(RM) -fr $(@D)
	$(MKDIR) -p $(@D)
	$(HtmGen) -i $(patsubst derived/html/%/index.htm,%.xml,$@) -o $(@D)
