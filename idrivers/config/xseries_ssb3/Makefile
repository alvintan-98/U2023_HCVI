include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DC_PLUSPLUS=1
CPPINCS:=\
	-I/vobs/idrivers/config \
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Xseries/derived \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/embedded/include \
	-I/vobs/ltx_drivers/hss_driver \
	-I/vobs/ltx_libs/include \
	-I/vobs/lc-comp \
    -isystem $(BOOST_DIR)/include \

#INFRASTRUCTURE_TYPE:= Xseries
# Testing Only:
INFRASTRUCTURE_TYPE:= Xseries
TARGET:= LTXC_STEPBUSIII
MY_EXTRA_TARGETS:= 

PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/ssb3/$(IDRIVERS_REVISION)

MY_EXTRA_LIBRARIES:= $(patsubst %,$(LIB_DEST)/lib%.so,$(MY_EXTRA_TARGETS))

LIBS:= -lXseriesInfrastruc -lPhxInfrastruc -lPhxAdaptXInfra

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

# this rule must be after the one in library.mk
library:: $(MY_EXTRA_LIBRARIES)

$(MY_EXTRA_LIBRARIES): $(LIB_DEST)/lib$(TARGET).so
	$(RM) -f $@
	$(LN) -s -f  $(notdir $<) $@

clean::
	$(RM) -f $(MY_EXTRA_LIBRARIES)
