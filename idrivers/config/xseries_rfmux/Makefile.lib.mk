include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DGCC -DV3 -DC_PLUSPLUS
CPPINCS:=\
	-I/vobs/idrivers \
	-I/vobs/idrivers/XDB/Xseries/derived \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

TARGET:= LTXC_PORTEXP
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/Xseries/rfmux/$(RF_REVISION)

LIBS:= -lXseriesInfrastruc -lXseriesInit -lRfConfig
LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \


include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
