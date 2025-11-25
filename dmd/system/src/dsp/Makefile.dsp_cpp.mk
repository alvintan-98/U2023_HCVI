include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := DMDawt_dsp_cpp

CSOURCES := \
	DspChanged.cpp \
	DspError.cpp \
	DspException.cpp \
	DspMarkers.cpp \
	DspObservable.cpp \
	DspWaveform.cpp \
	DspUtil.cpp \

CSOURCES :=

CPPINCS := \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include/dsp/lib \
	-I/vobs/dmd/system/include/dsp/cpp \
	-I/vobs/dmd/system/include \


CPPDEFS := \
	-ansi \
	-DDIAMOND_LINUX \
	-DDSP_REENTRANT

CPPFLAGS += -Werror -Wall -fnon-call-exceptions

ifeq "$(BUILD_TYPE)" "dbg"
    CPPDEFS += -DDEBUG_MODE
else
    CPPDEFS += -DNDEBUG -DRELEASE_MODE
endif

LIBS := -lDMDawt_dsp

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
