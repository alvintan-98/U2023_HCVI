include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/support/xseries_utils/$(DIAGNOSTICS_REVISION)

TARGET := xs_diag_utils

CPPDEFS := \
	-DPHASE_EXEC_LIB \
	-DUNISON \
	-DEXCLUDE_DATACORE \

CPPINCS := \
	-I/vobs/bifs/include/user \
	-I/vobs/diags/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/objects/include/dev \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/testscape \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/idrivers/required/tmu/apps/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../idrivers/required/tmu/apps/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../../../../$(LIB) \

LIBS:= \
	-lTesterBus \
	-ltmu \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

