include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
#CPPDEFS := -DGCC -DV3 -DC_PLUSPLUS -DVI100_TRACE_ENABLED
CPPDEFS := -DGCC -DV3 -DC_PLUSPLUS
CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include/ \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/XDB/Phoenix/derived/registers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/src/include \
	-isystem $(BOOST_DIR)/include \

INFRASTRUCTURE_TYPE:= PHX
INSTRUMENT := vi100
TARGET:= LTXC_PHX_VI100_16
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/$(INSTRUMENT)/$(VI100_REVISION)
COMMON_DIR := $(LIB_DEST)/fpga

LIBS:= -lCosmLib -lCapWorker -lCoreLib -lTesterBus -lInstrGeneric \
	-lInfrastrucSupport -lPhxInfrastruc \
	-lVi100ConfigSupport \

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \
	-L$(ARCH_DEST)/plugins/support/$(INSTRUMENT)/$(VI100_REVISION)/ \
	-Wl,-rpath='$$ORIGIN'/../../../../../../plugins/support/$(INSTRUMENT)/$(VI100_REVISION)/ \

LDFLAGS += -Wl,--enable-new-dtags -Wl,--no-undefined

include /vobs/lc-comp/cosmos/environment/make/copy.mk
include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
