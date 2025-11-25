#------------------------------------------------------------------------------
#
# Include this makefile if you need to strip doxygen documentation while
# copying header files.
#
# The COPY_SOURCES and COPY_DEST make variable must be set before
# including this file.
#
#------------------------------------------------------------------------------

# Variables.

ifeq "$(COPY_SRC)" ""
    COPY_SRC := .
endif

ifeq "$(COPY_DEST_FILES)" ""
    COPY_DEST_FILES := $(addprefix $(COPY_DEST)/, $(COPY_SOURCES))
endif

REL_DEST := $(subst $(TARGET_DEST),/vobs/release,$(COPY_DEST))

# Rules.

prebuild:: $(COPY_DEST_FILES)

# When PLUGIN_LIB_DEST is set, link directly to the build area avoiding /vobs/release
# so plugin revision directories do not build up in the view and also so that no
# derived objects are created which would potentially blow up VOB DO pools with
# an infinite number of derived objects...ask SETI for details -brinaldo 2019-07-09

ifneq ($(origin PLUGIN_LIB_DEST), undefined)
$(PLUGIN_LIB_DEST)/%.h: $(COPY_SRC)/%.h
	$(copy-file-without-doxygen)

$(PLUGIN_LIB_DEST)/%.xml: $(COPY_SRC)/%.xml
	$(copy-file)
else
$(TARGET_DEST)/%: /vobs/release/%
	$(copy-file)

$(REL_DEST)/%.h: $(COPY_SRC)/%.h
	$(copy-file-without-doxygen)

$(REL_DEST)/%.xml: $(COPY_SRC)/%.xml
	$(copy-file)
endif

clean::
	$(RM) -rf $(COPY_DEST_FILES)

