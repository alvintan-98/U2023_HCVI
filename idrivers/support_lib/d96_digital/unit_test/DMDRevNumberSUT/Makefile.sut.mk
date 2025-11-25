include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
    DMDRevNumberSUT.cpp

CPPINCS := \
	-I/vobs/bifs/include/user \
	-I/vobs/bldtools/opensource/xerces-c/rhel4/2_7_0/include \
	-I/vobs/dmd \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \
	-I/vobs/dmd/system/include/device \
	-I/vobs/dmd/system/include/device/regsim \
	-I/vobs/dmd/system/include/services \
	-I/vobs/dmd/system/include/services/DPIN96 \
	-I/vobs/dmd/system/include/rtlib \
	-I/vobs/dmd/system/include/utl_support \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/include/d96 \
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
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-isystem $(BOOST_DIR)/include \



LIBPATHS := \
	-L/vobs/release/$(ARCH_NAME)/plugins/idrivers/required/digital/apps/$(REVISION) \
	-Wl,-rpath=/vobs/release/$(ARCH_NAME)/plugins/idrivers/required/digital/apps/$(REVISION) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L$(XERCES_DIR)/$(LIB) \
	-Wl,-rpath=$(XERCES_DIR)/$(LIB) \

LIBS := \
	-ld96_digital_support -lutl_digital -lxerces-c

COPY_FILES := $(wildcard *.gold* *SUT.err *.uno *.una *unison_config)

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk






