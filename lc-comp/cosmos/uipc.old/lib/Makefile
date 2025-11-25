include ../../../../build/make/base.mk

TARGET    := uipc
AR_TARGET := uipc

CPPFLAGS += -Wall -Wextra -Wconversion

LIBS := -Wl,--no-undefined -lpthread

RVOBS := ..\..\..\..
include $(VOBS)/build/make/compile.mk
include $(VOBS)/build/make/library.mk
