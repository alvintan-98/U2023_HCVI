include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	CmiCapDriver.cpp \
	CmiRevInfo.cpp \
	cmiService.cpp

# Library section
CPPDEFS:= -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/idrivers \
	-I/vobs/source/include/user \
	-I/vobs/sys/include

TARGET:= cmiServSup

LIBPATHS += -L$(BOOST_LIB_DIR)

#warning: inverse dependency order is important
LIBS:= -lboost_unison_filesystem -lInfrastrucSupport -lXseriesInfrastruc -lInstrGeneric -lTesterBus -lCoreLib \
	-lCapWorker -lCap -lCosmLib -lsys -lRackInfrastruc -lstgcore_uipc -lstgcore_uxi -lstgcore_comm_utils 

#WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
