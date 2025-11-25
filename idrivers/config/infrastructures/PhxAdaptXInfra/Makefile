include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := PhxAdaptXInfra

# Library section
CPPDEFS:= -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I$(VALGRIND_DIR)/include \
	-I/vobs/lc-comp \

# Provides a top-level place for the X-Adapter which pulls 
#  Phoenix and Xseries Infrastructures together in a common system .so
LIBS:= -lPhxInfrastruc -lXseriesInfrastruc -lCosmLib

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
