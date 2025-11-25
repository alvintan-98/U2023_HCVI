include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := \
	digitalExceptionsEUT.cpp \


UTSO_SOURCES := \
	digitalExceptionsLIB.cpp \


COPY_FILES   := \
	digitalExceptions.uno  \
	digitalExceptionsEUT.err  \
	MPatA_UD.uno  \
	MPatB_UD.uno  \
	MPatC_UD.uno  \
	MPatD_UD.uno  \
	tc_device.uno  \
	tc_waveform.uno \
	unison_config.phx


CPPDEFS := -DC_PLUSPLUS -DENVISION_TC -DVX6 -DFORCE -DPHASE_EXEC_LIB
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers/digital/apps \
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


.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
