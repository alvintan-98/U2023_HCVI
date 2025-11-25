include /vobs/lc-comp/cosmos/environment/make/base.mk

# Library section
CPPSOURCES := \
	GX1CalApplicatorSUT.cpp

CPPDEFS:= -DC_PLUSPLUS
CPPINCS := \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/idrivers \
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


COPY_FILES := $(wildcard *.gold *.xml *.err)

#warning: inverse dependency order is important
LIBS:=-lgx_digital_support -lCapWorker -lCap -lCosmLib -lTesterBus
.NOTPARALLEL: %.ut-out.txt
include /vobs/lc-comp/cosmos/environment/make/sut.mk
