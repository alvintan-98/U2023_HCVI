include /vobs/lc-comp/cosmos/environment/make/base.mk

# Note: Should one need to do a doc patch (without running another build), and
# a new directory or book was added to or removed from the unison_help tarball,
# one must rebuild /vobs/ltx_libs/install/Components prebuild phase, then run
# the doc phase or rebuild just the directory needed, for example:
#
# cd /vobs/ltx_libs/install/Components
# clearmake -C gnu clean                # if removing a book/directory
# clearmake -C gnu prebuild
# cd /vobs/doc
# clearmake -C gnu

# The first file in $(HELP_TAR_SRC) will either be the project specific tar file
# or else the default tar file.

PROJECT := $(shell /usr/atria/bin/cleartool lsproj -cview -short)
DOCS_DIR := /user/tools/evx_docs
CURI_DOCS_DIR := /opt/ateTools/curi/unison/doc

## Select the HTML tar file to use. If a tar file name exists that matches
## the software project name, then use it. Otherwise use
## /user/tools/evx_docs/DEFAULT_help.tar.gz

HELP_TAR_SRC := $(wildcard $(DOCS_DIR)/unison_help/$(PROJECT)_help.tar.gz)
ifeq "$(HELP_TAR_SRC)" ""
HELP_TAR_SRC := $(DOCS_DIR)/DEFAULT_help.tar.gz
endif

TAR_STRIP_ARG := --strip-components=1

COMMON := $(TARGET_BASE)/common

## enVision builds put the doc set in $LTXHOME/doc. We put certain files
## there so an old rev of Launcher will find it OK, and so a user who
## wanders there will get to the doc set.
OLD_DOC_DIR := $(COMMON)/doc
DOC_DEST_FILES := \
	$(OLD_DOC_DIR)/APIHelpDir \
	$(OLD_DOC_DIR)/fusion_doc.pdf \
	$(OLD_DOC_DIR)/interface.pdf \
	$(OLD_DOC_DIR)/ReferenceHelpDir

HELP_DEST := $(UNISON_DOC_DEST)

## Files for the doc set DVD, and certain log files not meant for customer
## eyes get put into this build directory.
WCD := $(TARGET_BASE)/working/common/docs
WCD_DEST_FILES := \
	$(WCD)/doc_CD_files.tar.gz \
    $(WCD)/Welcome.pdf \
	$(WCD)/evxdocs_HTML.ConfigSpec \
	$(WCD)/evxdocs.SourceInfo \
	$(WCD)/generate_log.txt \
	$(WCD)/WebWorks_Reports

# Our target.
## This is the total list of stuff that has to get built.
## APIHelpDir, CURIHelpDir, LTXHOME, and AddOnsHelpDir are just links.
## The links are used to resolve hypertext links in the docs.
doc:: $(DOC_DEST_FILES) $(WCD_DEST_FILES) $(HELP_DEST)/API_Help \
      $(HELP_DEST)/APIHelpDir $(HELP_DEST)/CURIHelpDir \
      $(HELP_DEST)/AddOnsHelpDir \
      $(HELP_DEST)/LTXHOME \
      $(ARCH_DEST)/unison/ltx/docs \
	  $(TARGET_DEST)/common/doc

## Do this in prebuild to avoid runtest autocheck failures
prebuild:: $(TARGET_DEST)/ReleaseNotes $(TARGET_DEST)/README.TXT \
           $(TARGET_DEST)/$(ARCH_NAME)/ReleaseNotes $(TARGET_DEST)/$(ARCH_NAME)/ReleaseNotes/README.TXT

## This is where the whole HTML tar file is unpacked to <build>/unison_doc.
## Then non-customer files get removed.
$(HELP_DEST)/API_Help:
	$(MKDIR) -p $(dir $@)
	$(TAR) -xvzf $(HELP_TAR_SRC) -C $(dir $@)
	/vobs/build/scripts/add_build_number.pl $(UTL_TPRA_BUILD_NUMBER) $(dir $@)/Release_Notes
	$(RM) -f $(dir $@)/evxdocs_HTML.ConfigSpec
	$(RM) -f $(dir $@)/evxdocs.SourceInfo
	$(RM) -f $(dir $@)/generate.log
	$(RM) -rf $(dir $@)/WebWorks_Reports
	$(RM) -rf $(dir $@)/Exports
	touch -c $@

## Create the link to the API help.
$(HELP_DEST)/APIHelpDir:
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f UnisonAPI/html $@

## Create the link to the CURI help.
$(HELP_DEST)/CURIHelpDir:
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f $(CURI_DOCS_DIR) $@

## Create the link to the Add-Ons help.
$(HELP_DEST)/AddOnsHelpDir:
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f plugins/doc $@

## Create the link to the LTX OS tree, used when linking to a source
## file in the OS.
$(HELP_DEST)/LTXHOME:
	$(LN) -s -f ../../$(ARCH_NAME) $@


# We use $< below to ensure that we only extract from the first file in
# $(HELP_TAR_SRC). We then need to touch the file to make sure that the file's
# creation date is after the date of the tar file. (Normally it is the
# other way around and causes the rule to constantly retrigger.)

## Create the tar file used for the doc set DVD.
$(WCD)/doc_CD_files.tar.gz: $(WCD)/Welcome.pdf $(WCD)/doc_CD_autorun_files.tar.gz
	gunzip -c $(WCD)/doc_CD_autorun_files.tar.gz > ${@:.gz=}
	tar uf ${@:.gz=} -C $(dir $@) Welcome.pdf
	gzip -f ${@:.gz=}

## Get the source files used for the doc set DVD from the HTML tar file.
$(WCD)/Welcome.pdf $(WCD)/doc_CD_autorun_files.tar.gz: $(HELP_TAR_SRC)
	$(MKDIR) -p $(dir $@)
	$(TAR) -xvzf $< -C $(dir $@) $(TAR_STRIP_ARG) Exports/$(notdir $@)
	touch -c $@

## Get the log files from the DOCS-* build. These are the records for
## the source used for the WebWorks build.
$(WCD)/evxdocs.SourceInfo $(WCD)/evxdocs_HTML.ConfigSpec: $(HELP_TAR_SRC)
	$(MKDIR) -p $(dir $@)
	$(TAR) -xvzf $< -C $(dir $@) $(notdir $@)
	touch -c $@

## Get the log file produced by WebWorks from the HTML tar file.
$(WCD)/generate_log.txt: $(HELP_TAR_SRC)
	$(MKDIR) -p $(dir $@)
	$(TAR) -xvzf $< -C $(dir $@) generate.log
	mv $(dir $@)/generate.log $@
	dos2unix $@
	touch -c $@

## Get the Reports files produced by WebWorks from the HTML tar file.
$(WCD)/WebWorks_Reports: $(HELP_TAR_SRC)
	$(MKDIR) -p $(dir $@)
	$(TAR) -xvzf $< -C $(dir $@) $(notdir $@)
	touch -c $@

## Create the link from $LTXHOME/doc to the API help.
$(OLD_DOC_DIR)/APIHelpDir:
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f ../unison_doc/UnisonAPI/html $@

## Create the link from $LTXHOME/doc to the reference help.
$(OLD_DOC_DIR)/ReferenceHelpDir:
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f ../unison_doc $@

## Create the link from fusion_doc.pdf to interface.pdf.
$(OLD_DOC_DIR)/fusion_doc.pdf:
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f interface.pdf $@

## Get the $LTXHOME/doc/interface.pdf file from the HTML tar file.
$(OLD_DOC_DIR)/interface.pdf: $(HELP_TAR_SRC)
	$(MKDIR) -p $(dir $@)
	$(TAR) -xvzf $< -C $(dir $@) $(TAR_STRIP_ARG) Exports/$(notdir $@)
	touch -c $@

## Get the README.TXT release notes from the HTML tar file.
## The README.TXT get put in the top build directory.
## In Deconstruction, just link to the $(ARCH_NAME)/README.TXT file
$(TARGET_DEST)/README.TXT:
	$(RM) -rf $@
	$(LN) -s $(ARCH_NAME)/ReleaseNotes/README.TXT $@

## Get the component and plugin release notes from the HTML tar file.
## They get put in the top build directory
## In Deconstruction, just link to the $(ARCH_NAME)/ReleaseNotes dir
$(TARGET_DEST)/ReleaseNotes:
	$(RM) -rf $@
	$(LN) -s $(ARCH_NAME)/ReleaseNotes $@

$(TARGET_DEST)/$(ARCH_NAME)/ReleaseNotes:	$(HELP_TAR_SRC)
	$(MKDIR) -p $@

$(TARGET_DEST)/$(ARCH_NAME)/ReleaseNotes/README.TXT:	$(HELP_TAR_SRC)
	$(MKDIR) -p $(dir $@)
	$(TAR) -xvzf $< -C $(dir $@) $(TAR_STRIP_ARG) Exports/$(notdir $@)
	$(FIND) $@ -type f -exec /vobs/ltx_libs/install/Components/addversion.pl '{}' \;
	touch -c $@

$(ARCH_DEST)/unison/ltx/docs:
	$(MKDIR) -p $(dir $@)
	$(LN) -s -f ../../../common/doc $@

$(TARGET_DEST)/common/doc: 
	$(RM) -f $@
	$(LN) -s -f ../../../common/doc $@

## Delete the listed files when running a clean build.
clean::
	$(RM) -rf $(DOC_DEST_FILES) $(WCD_DEST_FILES) $(HELP_DEST)

