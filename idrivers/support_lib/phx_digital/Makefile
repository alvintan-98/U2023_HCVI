include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPDEFS:= -DMP_LINUX

CPPINCS := \
	-I/vobs/idrivers/XDB/Phoenix/derived/ \
	-I/vobs/objects/{include,include/user,include/dev} \
	-I/vobs/{ltx_mtp,ltx_ui,ltx_libs,ltx_libs/include} \
	-I/vobs/sys/{include,include/dev} \
	-I/vobs/vars/{include,include/user,include/dev} \
	-I/vobs/source/{include,include/user,include/dev} \
        -I/vobs/src/include \
	-I/vobs/bifs/{include,include/user,include/dev} \
	-I/vobs/diags/include/dev \
	-I/vobs/idrivers \
	-I/vobs/idrivers/{include,include/user,include/dev} \
	-I/vobs/idrivers/support_lib/include/ \
	-I/vobs/idrivers/support_lib/port_support \
	-I/vobs/idrivers/support_lib/mp_digital/{pattern_support,burst_support,waveform_compiler_support} \
	-I/vobs/idrivers/digital/type_mp_digital \
	-I/vobs/idrivers/config/phx_mp1/ \
	-I/vobs/lc-comp/{cosmos,cosmos/cosmlib,cosmos/cap} \
        -I/vobs/lc-comp/{core,core/testerbus,core/corelib} \
	 -I/vobs/idrivers/XDB/Phoenix/derived/registers \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
        -isystem $(BOOST_DIR)/include \

LIBS:=  -lport_support -lTesterBus -lutl_digital \

TARGET:= phx_digital_support

WOPTIONS := -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

SUB_DIRS := \
	$(wildcard */unit_test/*/Makefile)

include /vobs/lc-comp/cosmos/environment/make/subdirs.mk


