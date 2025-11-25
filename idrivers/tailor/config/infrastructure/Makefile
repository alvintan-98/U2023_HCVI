include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := PhxTailorInfra

# Library section
CPPDEFS := -DC_PLUSPLUS=1
CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp \
	-isystem $(BOOST_DIR)/include \

LIBS:= -lPhxInfrastruc -lCosmLib

WOPTIONS := -Wno-sign-compare -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

COPY_SOURCES := \
	TailorFactoryItf.h \
	TailorInstrModule.h \
	TailorHwInterface.h \
	TailorSpi.h \

COPY_DEST := $(TARGET_DEST)/3pdi/include/tailor/config/infrastructure

include /vobs/lc-comp/cosmos/environment/make/copy-header.mk
