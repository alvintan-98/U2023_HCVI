include /vobs/lc-comp/cosmos/environment/make/base.mk

UNSO_SOURCES := \
	ObjectTestSource.cpp PerfTestSource.cpp UserFuncSource.cpp SpecSource.cpp UTestSource.cpp MySureTestSource.cpp ResultsProcessing1.cpp ResultsProcessing2.cpp SureTestDebugSource.cpp

UNSO_CFLAGS := -I/vobs/src/include -I/vobs/ltx_mtp -I/vobs/source/include/ -I/vobs/source/include/dev -I/vobs/objects/include/dev

COPY_FILES := $(wildcard *.err* *.uno *.una *.csv)

include /vobs/lc-comp/cosmos/environment/make/sut.mk
