#------------------------------------------------------------------------------
#
# Include this makefile if you need to build a python executable.
#
# The TARGET make variable must be set before including this file.
#
# The PYTHON_MAIN_FILE variable is the name of your main script file.
# Defaults to Main.py
#
# The PYTHON_VENV_PATH variable is the path to your pyvenv where pyInstaller
# and the rest of your dependencies are installed
#
#------------------------------------------------------------------------------

# Variables.

ifeq ($(origin PYTHON_MAIN_FILE), undefined)
    PYTHON_MAIN_FILE := Main.py
endif

ifeq ($(origin PYTHON_SOURCES), undefined)
    PYTHON_SOURCES := $(wildcard *.py)
endif

ifeq ($(origin PYINSTALLER), undefined)
    PYINSTALLER := $(PYTHON_VENV_PATH)/bin/pyinstaller
endif

ifeq ($(origin RELEASE_BIN_DEST), undefined)
    RELEASE_BIN_DEST := /vobs/release/$(subst $(TARGET_DEST)/,,$(BIN_DEST))
endif

# Rules.

ifneq "$(TARGET)" ""
executable::   $(BIN_DEST)/$(TARGET)
endif

$(BIN_DEST)/$(TARGET): $(RELEASE_BIN_DEST)/$(TARGET)
	$(copy-file)
	$(CHMOD) g-w $@


CUSTOM_LD_PATH := LD_LIBRARY_PATH=$(PYTHON3_DIR)/lib

$(RELEASE_BIN_DEST)/$(TARGET): $(PYTHON_SOURCES)
	$(MKDIR) -p $(dir $@)
	$(RM) -f $@
	$(CUSTOM_LD_PATH) \
	PYTHONDONTWRITEBYTECODE=1 \
	$(PYINSTALLER) $(PYINSTALLER_OPTIONS) --clean --workpath ./build.$(KERNEL_RELEASE) -F -n $(TARGET) --distpath $(RELEASE_BIN_DEST) $(PYTHON_MAIN_FILE)

