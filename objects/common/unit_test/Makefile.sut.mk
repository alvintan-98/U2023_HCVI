include /vobs/lc-comp/cosmos/environment/make/base.mk

UNSO_SOURCES := ExecGhostSUTLib.cpp
UNSO_CFLAGS += \
	-I/vobs/sys/include \
	-I/vobs/sys/include/dev \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_mtp \
	-I/vobs/release/include \

LDFLAGS += -rdynamic
LIBS += -ldl

CPPSOURCES := \
	TransactionCounterSUT.cpp \
	ToolCellMatrix.cpp \
	IDESupportTest.cpp \
	TestLTXCLibsLoaded.cpp \
	ExecGhostSUT.cpp

COPY_FILES := ExecGhostSUT.uno ExecGhostSUT.err ilqaAscii.gold

include /vobs/lc-comp/cosmos/environment/make/sut.mk
