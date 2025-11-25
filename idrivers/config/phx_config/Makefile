include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/embedded/include \

TESTER_NAME:= Phoenix
INFRASTRUCTURE_TYPE:= PHX
TARGET:= $(TESTER_NAME)Config
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/required/PHX/$(PHX_REVISION)

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../$(LIB) \

LIBS:= -lPhxInfrastruc

WOPTIONS := -Wno-sign-compare

COPY_SOURCES := CdbInstrumentDepends.xml  
COPY_DEST := $(TARGET_DEST)/common/fpga/PHX
include /vobs/lc-comp/cosmos/environment/make/copy.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
