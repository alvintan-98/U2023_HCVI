ifeq "$(OSTYPE)" "linux"
RVOBS := /vobs

ifndef PYTHON_CONFIG_PATH
PYTHON_CONFIG_PATH := /user/tools/linux/Development/python/2.6.32/python-3.7.2/bin/python3-config
endif

PYTHON_EXT_SUFFIX := $(shell $(PYTHON_CONFIG_PATH) --extension-suffix)
PYTHON_INC_PATHS := $(shell $(PYTHON_CONFIG_PATH) --includes)
else
PYTHON_EXT_SUFFIX := $(shell $(PYTHON_DIR)\python.exe -c "from distutils import sysconfig as s; print(s.get_config_var('EXT_SUFFIX'))")
PYTHON_INC_PATHS += -I$(shell $(PYTHON_DIR)\python.exe -c "from distutils import sysconfig as s; print(s.get_python_inc(plat_specific=True))")
PYTHON_INC_PATHS += -I$(shell $(PYTHON_DIR)\python.exe -c "from distutils import sysconfig as s; print(s.get_python_lib(plat_specific=True))")
PYTHON_PREFIX := $(shell $(PYTHON_DIR)\python.exe -c "from distutils import sys; print(sys.prefix)")
PYTHON_VERSION := $(shell $(PYTHON_DIR)\python.exe -c "from distutils import sysconfig as s; print(s.get_config_var('LDVERSION') or s.get_config_var('VERSION'))")
WIN_LIBS += $(PYTHON_PREFIX)\libs\Python$(PYTHON_VERSION).lib
WIN_CPPDEFS += /GL /bigobj
WIN_LINKOPTS += /LTCG
endif

LIB_PREFIX :=

ifndef TARGET
# Remove the .so from the extension suffix so we don't end up with .so.so due to library.mk
TARGET := $(patsubst %.so,%,$(PYTHON_TARGET)$(PYTHON_EXT_SUFFIX))
endif

CPPFLAGS += \
	-m64 -fPIC -fvisibility=hidden \

CPPINCS += \
	-I$(RVOBS)/source/third_party/python \
	$(PYTHON_INC_PATHS)

WOPTIONS := \
	-Werror -Wall -Wextra

include $(VOBS)/build/make/compile.mk
include $(VOBS)/build/make/library.mk
