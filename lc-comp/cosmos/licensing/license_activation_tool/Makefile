include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := licenseActivationTool
PYTHON_MAIN_FILE := main.py
PYTHON_VENV_PATH := /vobs/source/third_party/python/venv
BIN_DEST := $(ARCH_DEST)/bin

runtest::
	$(BIN_DEST)/$(TARGET) -h > /dev/null

include /vobs/lc-comp/cosmos/environment/make/pyinstaller.mk
