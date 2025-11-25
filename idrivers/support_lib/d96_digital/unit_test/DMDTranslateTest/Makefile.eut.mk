include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	$(wildcard *EUT.cpp)

UTSO_SOURCES := \
	$(wildcard *EUTLIB.cpp)

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/bifs/include/user \
	-I$(XERCES_DIR)/include \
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
	-I/vobs/ltx_libs \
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


CPPDEFS := -DTC -DFORCE -DPHASE_EXEC_LIB  

LIBS := -lUTLSupport -lTesterBus -ld96_digital_support 

COPY_FILES := $(wildcard *EUT.err *.uno *.una *.gold) unison_config \

.NOTPARALLEL: %.ut-out.txt
include /vobs/lc-comp/cosmos/environment/make/eut.mk









