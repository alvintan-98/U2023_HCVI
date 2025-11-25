include /vobs/build/make/clang.mk

PYTHON_VERSION := cpython-37m
PYTHON_PATH := /vobs/source/third_party/python/venv/bin/python3

LIB_PREFIX :=
TARGET := pyalltypes.$(PYTHON_VERSION)-x86_64-linux-gnu

IDLINCS := -python

CPPFLAGS := \
	-m64 -fPIC -fvisibility=hidden \
	-I/vobs/lc-comp/cosmos \
	$(shell $(PYTHON_PATH) -m pybind11 --includes)

CPPFLAGS += \
	-Werror -Wall -Wextra

LIBS += -luipc_clang

LIB_DEST := $(ARCH_NAME)

runtest::
	PYTHONDONTWRITEBYTECODE=1 CUSTOMER_DIR=$(ARCH_DEST) $(PYTHON_PATH) server.py

include /vobs/lc-comp/cosmos/environment/make/idl.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

