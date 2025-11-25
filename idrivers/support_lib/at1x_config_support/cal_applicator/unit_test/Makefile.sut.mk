include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPSOURCES := \
	AT1xCalApplicatorSUT.cpp

CPPDEFS:= -DC_PLUSPLUS
CPPINCS := \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/idrivers \
	-I/vobs/idrivers/support_lib/at1x_digital \
	-I/vobs/sys/include \
	-I/vobs/sys/include/dev \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_mtp \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/methods/include \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-isystem $(BOOST_DIR)/include \

COPY_FILES := $(wildcard *.gold *.xml *unison_config)

#warning: inverse dependency order is important
LIBS:=	\
	-lAT1xConfigSupport \
	-lCapWorker \
	-lCap \
	-lCosmLib \
	-lTesterBus \

LIBPATHS := \
    -L$(ARCH_DEST)/plugins/support/at1x/$(AT1X_REVISION) \
    -Wl,-rpath=$(ARCH_DEST)/plugins/support/at1x/$(AT1X_REVISION) \
    -Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk
