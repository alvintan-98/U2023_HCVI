#------------------------------------------------------------------------------
#
# Include this makefile if you need to copy files.
#
# The COPY_SOURCES and COPY_DEST make variable must be set before
# including this file.
#
#------------------------------------------------------------------------------

# Variables.

ifeq "$(COPY_SRC)" ""
    COPY_SRC := .
endif

COPY_SOURCES_CLEAN:= $(filter-out $(wildcard *.contrib*) $(wildcard **/*.contrib*) $(wildcard *.merge*) $(wildcard **/*.merge*) $(wildcard *.keep*) $(wildcard **/*.keep*) ,$(COPY_SOURCES))

ifeq "$(COPY_DEST_FILES)" ""
    COPY_DEST_FILES := $(addprefix $(COPY_DEST)/, $(COPY_SOURCES_CLEAN))
endif

# Rules.

prebuild:: $(COPY_DEST_FILES)

$(COPY_DEST)/%: $(COPY_SRC)/%
	$(copy-file-or-directory-or-link)

clean::
	$(RM) -rf $(COPY_DEST_FILES)

