include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := \
        $(wildcard *LIB.cpp)

CPPDEFS := -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB -DDIAMOND_LINUX

COPY_FILES := $(wildcard *.qfc *.uno *HUT*.una) README.txt

CPPINCS := \
-I /vobs/idrivers/support_lib/include \
-I /vobs/idrivers/support_lib/include/xs \


CPPDEFS := -DC_PLUSPLUS -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB

UTSO_LIBS := \
-l xs_digital_support \
-l xs_pattern_translator \
-l utl_digital \

include /vobs/lc-comp/cosmos/environment/make/hut.mk


