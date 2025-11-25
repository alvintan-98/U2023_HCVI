include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO := HsioTasks.utso

UNAFILES := \
	hsio_acfuncvrf_char.una \
	hsio_cal.una \
	hsio_dcdynamic_char.una \
	hsio_vrf.una \
	hsio_acmeasure_char.una \
	hsio_ck.una \
	hsio_inhouse.una \

CPPDEFS:= -DC_PLUSPLUS \
	-DLINUX \
	-DENABLE_DEBUG \
	-DTRIL \
	-DLINUX_TARGET \
	-DENVISION \
	-DEXCLUDE_DATACORE \
	-DENVISION_TC \
	-DPHASE_EXEC_TOOLS \
	-Di686 -DFORCE  -DUNIFIED_BUILD \
	-fPIC -pthread -D_POSIX_C_SOURCE=199506L -D__EXTENSIONS__ -DNARROWPROTO \
	-DXTFUNCPROTO \
	-DC_PLUSPLUS \

CPPINCS := \
	-I. \
	-I/vobs/testscape/Source \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Sba \
	-I/vobs/testscape/Source/IDrivers/MeterMan \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StepDll \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/MathLib \
	-I/vobs/src/include/etic \
	-I/vobs/src/include/VX6 \
	-I/vobs/src/include/IDrivers \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/idrivers/serdes/hsio \
	-I/vobs/idrivers/support_lib/include/xs \
	-I/vobs/idrivers/support_lib/include \
	-idirafter \
	/usr/lib/x86_64-redhat-linux5E/include \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags \
	-I/vobs/diags/include \
	-I/vobs/source/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/src/include \
	-I/vobs/idrivers/system/diag \
	-idirafter /usr/lib/$(ARCH_TYPE)-redhat-linux5E/include \

LIBPATHS:= \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/global_xs/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../idrivers/required/digital/global_xs/$(IDRIVERS_REVISION) \

LIBS:=\
	-lglobal_xs_digital

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

