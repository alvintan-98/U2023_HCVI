include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPDEFS:=-DGCC -DV3	-DC_PLUSPLUS -DEXCLUDE_DATACORE

CPPINCS:=\
	-I$(RSSGS_DIR)/InstrumentDriver \

BIN_DEST := $(TARGET_DEST)/inhouse/manufacturing/HMM_Loadboard_Cal
TARGET := HMM_Loadboard_Cal

LIBS := -lRssgs -ldl

LIBPATHS := \
	-L/vobs/release/$(ARCH_NAME)/lib \
	-Wl,-rpath='$$ORIGIN'/../../../$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../../../$(ARCH_NAME)/$(LIB)/vendor \

WOPTIONS := -Wno-sign-compare

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
