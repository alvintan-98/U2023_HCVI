include ../../build/make/base.mk
ifeq "$(OSTYPE)" "linux"
RVOBS := /vobs
else
RVOBS := ..\..
endif

TARGET := ubi
ifeq "$(PRODUCT)" "uxi2evxa"
AR_TARGET := ubi
endif

WOPTIONS := -Wextra

-include /vobs/build/packages/stgcore_uipc.mk

CPPINCS := \
	-I. \
	-I/vobs/release/include \
	
LIBS += -Wl,--no-undefined \
	$(stgcore_uipc_LDFLAGS) \

include $(VOBS)/build/make/idl.mk
include $(VOBS)/build/make/compile.mk
include $(VOBS)/build/make/library.mk
