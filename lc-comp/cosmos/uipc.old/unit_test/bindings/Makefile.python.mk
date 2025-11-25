include /vobs/build/make/clang.mk
LIB_DEST := $(LOCAL_DEST)
RELEASE_LIB_DEST := $(LOCAL_DEST)/release
RVOBS := /vobs

# Specify Uxi as the common module (ie. the top level so we don't need to write uxi.Uxi from python)
IDLINCS := -python -pythonCommonModule Demo -pythonHideUipc
IDLC_TYPE := py
IDLC_EXTRA := .pybind

CPPSOURCES := \
	python.cpp \
	alltypes.pybind.cpp

PYTHON_TARGET := alltypes
LIBS += \
	-lssh2 \
	-ldl \
	-lalltypes_clang \
	-luipc_clang \

LIBPATHS += \
	-L$(LOCAL_DEST)/$(LIB) \
	-Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \

WIN_LIBS += uipc.lib
CPPINCS += -I/vobs/lc-comp/cosmos

python.cpp: alltypes.pybind.h

include /vobs/build/make/idl.mk
include /vobs/build/make/pybind.mk
