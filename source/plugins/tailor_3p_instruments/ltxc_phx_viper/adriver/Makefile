include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Workaround for an incorrect compiler warning
CPPFLAGS += -fno-strict-aliasing

CPPDEFS := -DC_PLUSPLUS=1
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers/XDB/Phoenix/derived/registers \
    -I/vobs/idrivers \
-I/vobs/testscape/Source/IDrivers \
-I/vobs/testscape/Source/IDrivers/Inventory \
-I/vobs/testscape/Source/Core/StiUtil\
-I/vobs/testscape/Source/Core/SolarisPort\
    -I/vobs/lc-comp/core \
    -I/vobs/lc-comp/cosmos/ \
    -I/vobs/source/include/user/ \
    -I/vobs/vars/include/user/ \
    -I/vobs/idrivers/include/user/ \
    -I/vobs/bifs/include/user \
    -I/vobs/idrivers \
    -I/vobs/idrivers/include \
    -I/vobs/idrivers/include/dev \
    -I/vobs/idrivers/include/user \
    -I/vobs/lc-comp/core \
    -I/vobs/lc-comp/cosmos \
    -I/vobs/ltx_mtp \
    -I/vobs/ltx_ui \
    -I/vobs/objects/include \
    -I/vobs/objects/include/dev \
    -I/vobs/objects/include/user \
    -I/vobs/source/include \
    -I/vobs/source/include/user \
    -I/vobs/src/include \
    -I/vobs/vars/include \
    -I/vobs/vars/include/dev \
    -I/vobs/vars/include/user \
    -I/vobs/source/plugins/include \




# copy XDB register definition files to unison_addons
COPY_SRC_DIR := /vobs/idrivers/XDB/Phoenix/derived/registers
COPY_DEST_DIR := /vobs/source/plugins/tailor_3p_instruments/ltxc_phx_viper/adriver

3PDI_SRC := $(COPY_SRC_DIR)/PHX_RF32_ADAPTER.h $(COPY_SRC_DIR)/PHX_VIPER_TOPHAT.h 
3PDI_CP:= $(patsubst $(COPY_SRC_DIR)/%.h,$(COPY_DEST_DIR)/include/%.h,$(3PDI_SRC))


# Rules
library:: $(3PDI_CP)

$(COPY_DEST_DIR)/include/%.h: $(3PDI_SRC)
	$(MKDIR) -p $(COPY_DEST_DIR)/include
	$(CP) $(3PDI_SRC) $(COPY_DEST_DIR)/include

clean::
	$(RM) -rf $(3PDI_CP)








TARGET:= viper
PROJECT_NAME := viper
LIB_DEST:= $(ARCH_DEST)/plugins/generic/required/viper/$(VIPER_REVISION)


LIBS:= -lplugins
LIBPATHS:= \
    -L/vobs/release/$(ARCH_NAME)/$(LIB) \
    -Wl,-rpath='$$ORIGIN'/../../../../../$(LIB) \

LDFLAGS +=

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

prebuild:: $(ARCH_DEST)/plugins/generic/required/viper/$(VIPER_REVISION)/include/Viper.h

$(ARCH_DEST)/plugins/generic/required/viper/$(VIPER_REVISION)/include/Viper.h: /vobs/release/$(ARCH_NAME)/plugins/generic/required/viper/$(VIPER_REVISION)/include/Viper.h
	$(copy-file)

/vobs/release/$(ARCH_NAME)/plugins/generic/required/viper/$(VIPER_REVISION)/include/Viper.h: include/Viper.h
	$(copy-file-without-doxygen)

DOC_REVISION := $(VIPER_REVISION)
include /vobs/lc-comp/cosmos/environment/make/driver_doc.mk

#-----------------------------------------------------------------------------dd
# Rules to clean up.
#------------------------------------------------------------------------------
clean::
	$(RM) -rf $(DOC_DEST) $(LIB_DEST)

include /vobs/lc-comp/cosmos/environment/make/subdirs.mk

