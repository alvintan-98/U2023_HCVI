# This is a temporyary solution just to prevent build failures unless
# a proper dependency tracked makefile is created. The reason of this
# temporary change was the fact that previous version of makefile was
# not working properly in case of more than one source to copy. 

# must be the 1st target to be the default target
prebuild:: install_bin install_python 

include /vobs/lc-comp/cosmos/environment/make/base.mk

# There are different python definitions, and different bringup scripts, for
# different tester types.
TESTER_TYPE = PHX

INSTALL_BIN_DIR := $(ARCH_DEST)/bin
INSTALL_PYTHON_DIR := $(ARCH_DEST)/../inhouse/python

BIN_SOURCES := phoenix/bin/BringUp phoenix/bin/regTalk
BIN_TARGETS := $(subst phoenix/bin,$(INSTALL_BIN_DIR),$(BIN_SOURCES))
PYTHON_SOURCES := $(wildcard phoenix/python/*) $(wildcard phoenix/python/*/*) $(wildcard phoenix/python/*/*/*) $(wildcard phoenix/python/*/*/*/*)
PYTHON_TARGETS := $(subst phoenix/python,$(INSTALL_PYTHON_DIR),$(PYTHON_SOURCES))

include /vobs/lc-comp/cosmos/environment/make/copy.mk

.PHONY: install_bin install_python

install_bin: $(BIN_TARGETS)

$(INSTALL_BIN_DIR)/%:	phoenix/bin/%
	$(copy-file)

install_python: $(PYTHON_TARGETS)

$(INSTALL_PYTHON_DIR)/%:	phoenix/python/%
	$(copy-file-or-directory)

clean::
	$(RM) -rf $(BIN_TARGETS)
	$(RM) -rf $(PYTHON_TARGETS)
