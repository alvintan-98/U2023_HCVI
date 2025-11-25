include /vobs/lc-comp/cosmos/environment/make/base.mk

UTSO_LIBS := -lgx_digital_support

CPPSOURCES := $(wildcard *HUT.cpp)

UTSO_SOURCES := $(wildcard *HutLIB.cpp)

COPY_FILES := $(wildcard *.make *HUT.qfc *HUT.una) README.txt



CPPDEFS := -DC_PLUSPLUS -DDEBUG_BUILD -DENVISION_TC -DPHASE_EXEC_TOOLS -DDIAMOND_LINUX

include /vobs/lc-comp/cosmos/environment/make/hut.mk
