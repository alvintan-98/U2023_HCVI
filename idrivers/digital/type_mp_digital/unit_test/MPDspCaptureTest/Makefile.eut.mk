include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SORUCES :=  $(wildcard *EUTLIB.cpp)
COPY_FILES   := $(wildcard *EUT.uno *unison_config *EUT.err *.gold) Pat_A_SE_All.uno Pat_B_SE_All.uno Pat_C1_SE_All.uno Pat_D1_SE_All.uno      
CPPDEFS :=

CPPINCS := \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/objects/include/dev \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/sys/include \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/source/include/dev \
    -I/vobs/src/include \
	-I/vobs/bifs/include \
	-I/vobs/bifs/include/user \
	-I/vobs/bifs/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/port_support \
	-I/vobs/idrivers/support_lib/mp_digital \
	-I/vobs/idrivers/support_lib/mp_digital/pattern_support \
	-I/vobs/idrivers/support_lib/mp_digital/burst_support \
	-I/vobs/idrivers/support_lib/mp_digital/waveform_compiler_support \
	-I/vobs/idrivers/support_lib/mp_digital/dsp_capture_support \
	-I/vobs/idrivers/config/phx_mp1 \

LIBPATHS := \
	-Wl,-rpath='$$ORIGIN'/../../../$(LIB) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/config/optional/PHX/mp1/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \

UTSO_LIBS:=  -lport_support -lTesterBus -lutl_digital -lmp_digital_support \

# Temporarily disabled helgrind for this test case unless
# it is either fixed or permanently removed from helgrind runs 
# (please see SPR 161604)
NO_HELGRIND := yes

include /vobs/lc-comp/cosmos/environment/make/eut.mk
