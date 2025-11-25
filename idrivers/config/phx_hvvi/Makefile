include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DGCC -DV3 -DC_PLUSPLUS
CPPINCS:=\
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Phoenix/derived \

INFRASTRUCTURE_TYPE:= PHX
INSTRUMENT := hvvi
TARGET:= LTXC_$(INFRASTRUCTURE_TYPE)_HVVI
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/hvvi/$(IDRIVERS_REVISION)

LIBS:= -lPhxAdaptXInfra -lLTXC_HVVI

LIBPATHS:= \
	-L$(ARCH_DEST)/plugins/config/optional/Xseries/hvvi/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../Xseries/hvvi/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
