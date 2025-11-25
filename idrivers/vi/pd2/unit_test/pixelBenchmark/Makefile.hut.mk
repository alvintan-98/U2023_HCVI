include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := PixelBenchmarkHUT.cpp
UTSO_SOURCES := PixelBenchmarkLIB.cpp
COPY_FILES := PixelBenchmark.una README.txt

CPPDEFS := -DC_PLUSPLUS

CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
