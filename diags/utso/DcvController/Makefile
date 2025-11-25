include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_DEST := $(ARCH_DEST)/unison/dcv/tasks/common
COPY_SOURCES := \
	DcvController.xml \
	Smc.xml \

CPPSOURCES := \
	DcvController.cpp \
	SmcEventsNotifier.cpp \

CPPDEFS := \
	-DPHASE_EXEC_LIB \

CPPINCS := \
	-I/vobs/bifs/include/user \
	-I/vobs/diags \
	-I/vobs/diags/DCVDatalog \
	-I/vobs/diags/include \
	-I/vobs/diags/include/dev \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/system/diag \
	-I/vobs/sys/include \
	-I/vobs/sys/include/dev \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/source/vars/include \
	-I/vobs/source/objects/include \
	-I/vobs/source/idrivers/include/dev \
	-I/vobs/source/objects/include/dev \
	-I/vobs/source/bifs/include/user \
	-I/vobs/source/idrivers/include/user \
	-I/vobs/source/objects/include/user \
	-I/vobs/source/vars/include/user \
	-I/vobs/src/include \
	-I/vobs/vars/include \
	-I/vobs/vars/include/dev \
	-I/vobs/vars/include/user \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/src \
	-isystem $(BOOST_DIR)/include \

UTSO := DcvController.utso
UTSO_INVOB := /vobs/release/$(ARCH_NAME)/lib/$(UTSO)
UTSO_DEST := $(ARCH_DEST)/unison/dcv/tasklibs/common/$(UTSO)

include /vobs/lc-comp/cosmos/environment/make/compile.mk

library:: $(UTSO_INVOB) $(UTSO_DEST)

LIBPATHS := \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L$(ARCH_DEST)/$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../../../../$(LIB) \

LIBS := \
	-ldiags \
	-lDCVDatalog \
	-lDCVLoadboard \

LDFLAGS += \
	-shared \

$(UTSO_DEST): $(UTSO_INVOB)
	$(copy-file)
	$(CHMOD) g-w $@

$(UTSO_INVOB): $(CPPOBJECTS)
	$(MKDIR) -p $(dir $@)
	$(RM) -f $@
	$(LD) $(LDFLAGS) $? $(LIBPATHS) $(LIBS) -o $@
	$(CHMOD) g-w $@

clean::
	$(RM) -f $(UTSO_DEST) $(UTSO_INVOB)

include /vobs/lc-comp/cosmos/environment/make/copy.mk
