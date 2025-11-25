include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := PhxAdaptDInfra

# Library section
CPPDEFS:= -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/embedded/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp \

# Provides a top-level place for the D-Adapter which pulls
#  Phoenix and Diamond Infrastructures together in a common system .so
LIBS:= -lPhxInfrastruc -lDmdInfrastruc -lCosmLib

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

COPY_SOURCES := \
	AdapterCPId.h \
	BIFpga.h \
	CPIdEvents.h \
	DmdRegisterDirector.h \

COPY_DEST := $(TARGET_DEST)/3pdi/include/config/infrastructures/PhxAdaptDInfra

include /vobs/lc-comp/cosmos/environment/make/copy.mk
