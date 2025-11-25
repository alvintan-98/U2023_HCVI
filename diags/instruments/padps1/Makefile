include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO:= padps1_DCV.so

REGTEST_HEADERS:= PADPS1_RegTest.h
REGTEST_TYPE:= XS

CPPSOURCES:= \
	$(wildcard *.cpp cal/*.cpp check/*.cpp verify/*.cpp common/*.cpp)

CPPDEFS:= $(CPPDEFS) -DEXCLUDE_DATACORE  # for Sba.h ???

CPPINCS:= \
	-I/vobs/diags/instruments/padps1 \
	-I/vobs/diags \
	-I/vobs/idrivers \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys/fftw \
	-I/vobs/ltx_libs/include\
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers\
	-I/vobs/testscape/Source/IDrivers/Inventory\
	-I/vobs/idrivers/XDB/Xseries/derived\
	-I/vobs/testscape/Source/Core/StiUtil\
	-I/vobs/testscape/Source/Core/SolarisPort\
	-I/vobs/src/include\

LIBS:= \
	-lDiagCommonSupport \
	-lDCVDatalog \
	-lDcvApi \

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

UNAFILES:= padps1_cal.una padps1_vrf.una padps1_ck.una connect_ck_padps1.una

DIAGNOSTICS_REVISION := $(PADPS1_REVISION)
WOPTIONS := -Wno-sign-compare -Wno-unused-but-set-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk

$(LOCAL_DEST)/check/Padps1ChkDiagRegisters.o: $(REGTEST_HEADERS)
