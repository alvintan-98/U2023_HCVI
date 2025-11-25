include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPINCS := \
	-I/vobs/lc-comp/cosmos/cap/area \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags \
	-I/vobs/diags/include \
	-I/vobs/source/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/idrivers/system/diag \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_libs/include \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \

LIBS := \
	-lCosmLib \
	-lCap \

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

prebuild:: $(UNA_INSTALL_DIR)/$(INSTDIR)/$(DIAGNOSTICS_REVISION)/inventory_ck.una
 
# Special rules for inventory_ck:  Optool / U4.X / Xseries runs inventory
# check from a .una file, and the name must be inventory_ck.una.  Every other
# configuration runs inventory check from the "Utilities" panel in SMC+.
# The following rules create the inventory_ck.una file using utils_una as a
# starting point.
inventory_ck.una: utils_utl.una
	sed -e '1,3 s/utils_utl/inventory_ck/' < $< > $@

$(UNA_INSTALL_DIR)/$(INSTDIR)/$(DIAGNOSTICS_REVISION)/inventory_ck.una: inventory_ck.una
	$(copy-file)  --force --remove-destination --preserve=mode 

