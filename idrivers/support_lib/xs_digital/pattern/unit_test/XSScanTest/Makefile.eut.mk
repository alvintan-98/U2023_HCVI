include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := XSScanSetupTestEUT.cpp
UTSO_SOURCES := XSScanSetupTestLIB.cpp 
 
COPY_FILES := $(wildcard *.gold *.una *.uno *.err)
COPY_FILES += unison_config

CPPINCS := \
-I /vobs/idrivers/support_lib/include \
-I /vobs/idrivers/support_lib/include/xs \

CPPDEFS := -DDIAMOND_LINUX -DSTAGE=3 -DENVISION_TC -DPHASE_EXEC_TOOLS=1

LIBS := \
-l xs_digital_support \
-l xs_pattern_translator \
-l utl_digital \


include /vobs/lc-comp/cosmos/environment/make/eut.mk
