include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := DcvApiGenericDlogEUT.cpp

UTSO_SOURCES := DcvApiGenericDlogLIB.cpp

COPY_FILES   := \
	DcvApiGenericDlogLIB.utso \
	$(wildcard *.err.* *EUT.uno) \

UNUSED_CPPDEFS := \
	\
	\
	-DC_PLUSPLUS \
	-DENVISION_TC \
	-DDNT \
	-DVX6 \
	-DFORCE \
	-DTESTER_VALUE=FX1 \
	-DPHASE_EXEC_LIB \
	-DEXCLUDE_DATACORE

CPPINCS := \
	-I/vobs/idrivers/system/diag \
	-I/vobs/bifs \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/methods/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-isystem $(BOOST_DIR)/include \

# The -L path is for linking.  The first -rpath is for running from the vobs, and
# the second rpath is for running from the TRILLIUM_DIR.
LIBPATHS := \
	-L$(ARCH_DEST)/plugins/idrivers/required/dmm/diag/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/idrivers/required/system/diag/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/dmm/diag/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/system/diag/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../../../$(ARCH_NAME)/plugins/idrivers/required/dmm/diag/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../../../$(ARCH_NAME)/plugins/idrivers/required/system/diag/$(IDRIVERS_REVISION) \

LIBS := -lDcvApi \
        -ldiags \
        -lsystem \



.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk

clean::
	$(RM) -rf $(TEST_EXES:%.ut=$(LOG_DEST)/%.*)

