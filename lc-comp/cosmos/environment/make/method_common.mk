#------------------------------------------------------------------------------
#
# Include this makefile if you need to build a method library.
#
# The METHOD make variable must be set before including this file.
#
# The other variables may be set before including this file.
#
#------------------------------------------------------------------------------

# Variables.

ifndef METHOD_DIR
	METHOD_DIR := $(ARCH_DEST)/unison/ltx/methods
endif

ifndef COPY_DEST
	COPY_DEST := $(METHOD_DIR)/$(METHOD)
endif

ifeq ($(origin COPY_SOURCES), undefined)
	COPY_SOURCES := $(wildcard *.cpp) $(wildcard *.h)
endif

METHOD_LIB := lib$(METHOD).un.so
LOCAL_DIR := $(LOCAL_DEST)/method

METHOD_LIB_VOBS := $(LOCAL_DIR)/$(ARCH_NAME)/$(METHOD_LIB)
METHOD_LIB_DEST := $(METHOD_DIR)/$(ARCH_NAME)/$(METHOD_LIB)
METHOD_LIB_REL  := $(subst $(TARGET_DEST),/vobs/release,$(METHOD_LIB_DEST))

ifndef CPPSOURCES
	CPPSOURCES := $(wildcard *.cpp)
endif

ifeq "$(BUILD_TYPE)" "opt"
	METHOD_COMPILER_CFLAGS += $(OPTIMIZATION_LEVEL) -DNDEBUG
endif

#------------------------------------------------------------------------------
# Targets
#------------------------------------------------------------------------------

library:: $(METHOD_LIB_DEST) 


#------------------------------------------------------------------------------
# Rules
#------------------------------------------------------------------------------

$(METHOD_LIB_VOBS): $(CPPSOURCES)
	$(MKDIR) -p $(dir $@)
	$(RM) -f $@
	/vobs/release/$(ARCH_NAME)/bin/MethodCompiler -into $(LOCAL_DIR) -mkAll -cflags "$(METHOD_COMPILER_CFLAGS) $(INSTRUMENTATION_CPPFLAGS)" -lflags "$(METHOD_COMPILER_LFLAGS) $(INSTRUMENTATION_LDFLAGS)" $(METHOD_LIB) $^

$(METHOD_LIB_REL): $(METHOD_LIB_VOBS)
	$(copy-file)

$(METHOD_LIB_DEST): $(METHOD_LIB_REL)
	$(copy-file)


ifeq "$(COPY_SRC)" ""
    COPY_SRC := .
endif

ifeq "$(COPY_DEST_FILES)" ""
    COPY_DEST_FILES := $(addprefix $(COPY_DEST)/, $(COPY_SOURCES))
endif

REL_DEST := $(subst $(TARGET_DEST),/vobs/release,$(COPY_DEST))

# Rules.

prebuild:: $(COPY_DEST_FILES)

$(TARGET_DEST)/%: /vobs/release/%
	$(copy-file)

$(REL_DEST)/%: $(COPY_SRC)/%
	$(copy-file)


clean::
	$(RM) -f -r $(LOCAL_DEST)
	$(RM) -f $(METHOD_LIB_REL)
	$(RM) -f $(METHOD_LIB_DEST)
	$(RM) -rf $(COPY_DEST_FILES)
