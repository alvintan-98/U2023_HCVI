include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
        Patterns/PatternSupport.uno \
        Patterns/PatSetupMaster.uno \
        Patterns/PatternSupport/PatSetupInherited.uno \
        Patterns/PatternSource/CompPat1.uno \
        Patterns/PatternSource/CompPat2.uno \
        Patterns/PatternSource/CompPat3.uno \
	$(wildcard *EUT.cpp)


UTSO_SOURCES := \
	$(wildcard *EUTLIB.cpp)

CPPINCS := \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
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
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/gx_digital/burst_support \
	-I/vobs/idrivers/support_lib/gx_digital/pattern \
	-I/vobs/idrivers/support_lib/gx_digital/waveform_compile \
	-I/vobs/idrivers \
	-I/vobs/methods/include \
	-I/vobs/diags/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-isystem $(BOOST_DIR)/include \


CPPDEFS := -DFORCE -DPHASE_EXEC_LIB  

LIBS := -lUTLSupport -lTesterBus -lgx_digital_support 

COPY_FILES := $(wildcard *EUT.err *.gold *.uno *.uno.gz *.una) unison_config \

.NOTPARALLEL: %.ut-out.txt
include /vobs/lc-comp/cosmos/environment/make/eut.mk









