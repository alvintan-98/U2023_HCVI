include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := cmiMainServer.cpp

# Library section
CPPDEFS:= -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/idrivers \
	-I/vobs/source/include/user \
	-I/vobs/sys/include

TARGET:= cmiServer

LIBPATHS += -L$(BOOST_LIB_DIR)

#warning: inverse dependency order is important
LIBS:= -lboost_unison_filesystem -lcmiServSup -lTesterBus -lCapWorker -lCap -lCosmLib -lstgcore_comm_utils

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
