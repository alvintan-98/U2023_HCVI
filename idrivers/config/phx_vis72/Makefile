include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS := -DGCC -DV3 -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/support_lib/include/vis72 \
	-I/vobs/idrivers/XDB/Phoenix/derived/registers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos/ \
	-I/vobs/lc-comp/cosmos/cap \

INFRASTRUCTURE_TYPE:= PHX
INSTRUMENT := pmvix
TARGET:= LTXC_PHX_PMVIx
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(INFRASTRUCTURE_TYPE)/vis72/$(IDRIVERS_REVISION)

LIBS:= -lCosmLib -lCoreLib -lTesterBus -lInstrGeneric \
	-lPhxInfrastruc

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

LDFLAGS += -Wl,--enable-new-dtags -Wl,--no-undefined

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk

# Extra library symbolic links

EXTRA_LIBRARIES := $(patsubst %,$(LIB_DEST)/lib%.so,$(EXTRA_TARGETS))

library:: $(EXTRA_LIBRARIES)

$(LIB_DEST)/%:
	$(RM) -f $@
	ln -s lib$(TARGET).so $@

clean::
	$(RM) -f $(EXTRA_LIBRARIES)

