include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \

CXXSOURCES := \
	allLib/TestHeadSetup.cxx \
	allLib/VFile.cxx \
	allLib/diagOpVar.cxx \
	allLib/ev_calfile_SaveRes.cxx \
	allLib/list.cxx \
	allLib/verilogSim.cxx \
	lib/breakInTest.cxx \
	lib/breakOnFail.cxx \
	lib/diagContextBase.cxx \
	lib/diagDspError.cxx \
	lib/diagFindFile.cxx \
	lib/diagHwAccess.cxx \
	lib/diagrunPatt.cxx \
	patternLoader/diagLoaders.cxx \
	pwtLib/TestScape/FX1/FX1_testScape_obj.cxx \
	pwtLib/TestScape/testScape_obj.cxx \
	pwtLib/TmuUtil.cxx \
	pwtLib/memDiag.cxx \
	pwtLib/memDiagContext.cxx \
	pwtLib/memSelfTest.cxx \
	reporting/UnisonDlog.cxx \
	reporting/checker_dlog.cxx \
	reporting/diagTestOpt.cxx \
	timecal/FXTMU_Calibration.cxx \
	timecal/TMU_CalValues.cxx \
	timecal/timecal_CompAlign.cxx \
	timecal/timecal_Data.cxx \
	timecal/timecal_DriveAlign.cxx \
	timecal/timecal_Files.cxx \
	timecal/timecal_FocusCal.cxx \
	timecal/timecal_GroupOffsets.cxx \
	timecal/timecal_Length.cxx \
	timecal/timecal_PinAttrs.cxx \
	timecal/timecal_Prims.cxx \
	timecal/timecal_Slew.cxx \
	timecal/timecal_TMU.cxx \
	timecal/timecal_TPTCal.cxx \
	timecal/timecal_Vern.cxx \
	timecal/FX1/FX1_timecal_StdCal.cxx \
	timecal/FX1/FX1_timecal_TS.cxx \
	lib/FX1/FX1_diagRunPattern.cxx \
	lib/FX1/FX1_diagPinInfo.cxx \
	lib/FX1/dcvPinFilter.cxx \
	patternParser/FX1/FX1_diagPatParser.cxx \
	patternParser/FX1/FX1_diagPatLex.cxx \
	patternParser/FX1/FX1_diagParser.cxx \
	patternParser/FX1/FX1_diagPatternParser.cxx \
	patternParser/FX1/FX1_diagSequence.cxx \
	patternParser/FX1/HSIO_diagSequence.cxx \
	patternParser/FX1/HSIO_diagPatternParser.cxx \
	patternLoader/FX1/FX1_diagPatternLdr.cxx \
	patternLoader/FX1/FX1_diagTimingLdr.cxx \
	patternLoader/FX1/FX1_diagHwSS.cxx \
	patternLoader/FX1/FX1_diagOverLay.cxx \
	patternLoader/FX1/HSIO_diagPatternLdr.cxx \
	pwtLib/FX1/FX1_GlobalRegister.cxx \
	pwtLib/FX1/FX1_Register.cxx \
	wrappers/FX1/FX1_WriteDutBus.cxx \
	wrappers/FX1/FX1_InitDutSite.cxx \

LIBS := \
	-lDCVDatalog\
	-lDCVLoadboard\
	-lCosmLib\
	-lCap\
	-lplugins \
	-lstgcore_uipc \
	-lpthread \
	-lxs_digital_support \
	-lutl_digital \
	-lxs_pattern_translator \

# Note that -lUTL_DigitalUpcSupport is for Standalone pattern compiler only.
# utl_digital is for Unison run-time.

TARGET := xs_diags

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unknown-pragmas -Wno-unused-variable -Wno-class-memaccess

include /vobs/lc-comp/cosmos/environment/make/envision.mk


#------------------------------------------------------------------------------
# Local targets.
#------------------------------------------------------------------------------

#------------------------------------------------------------------------------
# Per-file options.
#------------------------------------------------------------------------------

CPPDEFS := \
  -DLINUX \
  -DENABLE_DEBUG \
  -DTRIL \
  -DLINUX_TARGET \
  -DENVISION \
  -DPHASE_EXEC_LIB \
  -Di686 \
  -DFORCE \
  -DUNIFIED_BUILD \
  -D_POSIX_C_SOURCE=199506L \
  -D__EXTENSIONS__ \
  -DNARROWPROTO \
  -DXTFUNCPROTO \
  -DC_PLUSPLUS \


CPPINCS := \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_drivers \
	-I/vobs/src/include \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/bifs \
	-I/vobs/idrivers \
	-I/vobs/idrivers/support_lib/include/xs \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/IDrivers/Sba \
	-I/vobs/testscape/Source/IDrivers/MeterMan \
	-I/vobs/testscape/Source/Core \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/ltx_drivers/msd/etic \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/diags \
	-I/vobs/diags/include \
	-I/vobs/bifs/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/src/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/src/include/VX6 \
	-I/vobs/src/diags/x_series/fx_digital/test_methods \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp/cosmos \
	-I/usr/X11R6/include \
	-I/vobs \
	-I/vobs/lc \
	-I/vobs/src/phase_exec_lib/MultiSite \
	-I/vobs/src/phase_exec_lib/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/ui/include \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-I/vobs/lc-comp \
	-I. \
	-I/vobs/vendor/Yacc++/Version2.4/linux/ltx/inc.lnx \
    -isystem $(BOOST_DIR)/include \
	-idirafter /usr/lib/$(ARCH_TYPE)-redhat-linux5E/include

CPPINCS_DIAG := -I/vobs/diags/include -I/vobs/lc-comp/core -I/vobs/lc-comp/core/corelib -I/vobs/lc-comp/core -I/vobs/lc-comp/core/instrument_generic -I/vobs/lc-comp/core -I/vobs/lc-comp/core/testerbus -I/vobs/lc-comp/cosmos 


CPPINCS_STAGE1 := $(CPPINCS) -I/vobs/src/include/DNT
CPPINCS_STAGE3 := $(CPPINCS) -I/vobs/src/include/VX6

CPPINCS_STAGE1_MID  := $(CPPINCS_STAGE1) -I/vobs/src/phase_exec_lib/4gl/class/mid
CPPINCS_STAGE1_HTML := $(CPPINCS_STAGE1) -I/vobs/vendor/XmHTML/include 
CPPINCS_STAGE1_EXPR := $(CPPINCS_STAGE1_HTML) -I/vobs/src/phase_exec_lib/4gl/base/expr

CPPINCS_STAGE3_HTML := $(CPPINCS_STAGE3) -I/vobs/vendor/XmHTML/include
CPPINCS_STAGE3_TESTSCAPE := -I/vobs/ltx_drivers/msd/etic -I/vobs/diags/include -I/vobs/testscape/Source -I/vobs/testscape/Source/IDrivers -I/vobs/testscape/Source/IDrivers/IDrivers -I/vobs/testscape/Source/IDrivers/Inventory -I/vobs/testscape/Source/IDrivers/Sba -I/vobs/testscape/Source/IDrivers/MeterMan -I/vobs/testscape/Source/Core -I/vobs/testscape/Source/Core/StiUtil -I/vobs/testscape/Source/Core/SolarisPort -I/vobs/cx_test_programs/Maintenance/DutSiteCommon $(CPPINCS_STAGE3) -I/vobs/src/diags/x_series/fx_digital/test_methods
CPPINCS3N0 := $(CPPINCS_STAGE3) -I/vobs/src/phase_exec_lib/tpa_lib/rpc -I/vobs/src/phase_exec_lib/4gl/class/TranslationTable -I/vobs/src/phase_exec_lib/4gl/class/device -I/vobs/src/phase_exec_lib/4gl/class/hardware -I/vobs/src/phase_exec_lib/4gl/class/mid -I/vobs/src/phase_exec_lib/4gl/class/pat_support
CPPINCS3N6 := $(CPPINCS_STAGE3_HTML) -I/vobs/src/phase_exec_lib/4gl/base/expr -I/vobs/src/phase_exec_lib/4gl/class/TIPattern
CPPINCS3N9 := -I/vobs/ltx_drivers/msd/etic $(CPPINCS_STAGE3) 

$(LOCAL_DEST)/allLib/diagOpVar.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \
	$(CPPINCS_DIAG) \

$(LOCAL_DEST)/allLib/ev_calfile_SaveRes.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \
	$(CPPINCS_DIAG) \

$(LOCAL_DEST)/allLib/list.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \
	$(CPPINCS_DIAG) \

$(LOCAL_DEST)/allLib/TestHeadSetup.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/allLib/verilogSim.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \
	$(CPPINCS_DIAG) \

$(LOCAL_DEST)/allLib/VFile.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/reporting/checker_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/reporting/UnisonDlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \
	$(CPPINCS_DIAG) \

$(LOCAL_DEST)/reporting/diagTestOpt.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/lib/breakInTest.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3) \
	$(CPPINCS_DIAG) \

$(LOCAL_DEST)/lib/breakOnFail.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3) \
	$(CPPINCS_DIAG) \

$(LOCAL_DEST)/lib/diagContextBase.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3) \

$(LOCAL_DEST)/lib/diagDspError.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3) \

$(LOCAL_DEST)/lib/diagExecMicroFlow.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3) \

$(LOCAL_DEST)/lib/diagFindFile.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3) \

$(LOCAL_DEST)/lib/diagHwAccess.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3) \

$(LOCAL_DEST)/lib/diagrunPatt.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3) \
	$(CPPINCS_DIAG) \

$(LOCAL_DEST)/timecal/timecal_CompAlign.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/timecal/timecal_Data.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/timecal/timecal_DriveAlign.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/timecal/timecal_Files.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/timecal/timecal_FocusCal.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/timecal/timecal_GroupOffsets.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/timecal/timecal_Length.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/timecal/timecal_PinAttrs.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/timecal/timecal_Prims.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/timecal/timecal_Slew.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/timecal/timecal_TMU.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/timecal/timecal_TPTCal.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/timecal/timecal_Vern.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/timecal/FXTMU_Calibration.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \
	$(CPPINCS_DIAG) \

$(LOCAL_DEST)/timecal/TMU_CalValues.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/patternLoader/diagLoaders.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/pwtLib/ApgDiag.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/pwtLib/DiagContext.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/pwtLib/DigitalSend.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/pwtLib/eyeTest.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/pwtLib/HwSSTest.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/pwtLib/MicroInstructions.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/pwtLib/PeriodSwitch.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/pwtLib/memDiagContext.o: CPPDEFS := $(CPPDEFS) -DEXCLUDE_DATACORE
$(LOCAL_DEST)/pwtLib/memDiagContext.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \
	$(CPPINCS_DIAG) \

$(LOCAL_DEST)/pwtLib/memDiag.o: CPPDEFS := $(CPPDEFS) -DEXCLUDE_DATACORE
$(LOCAL_DEST)/pwtLib/memDiag.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \
	$(CPPINCS_DIAG) \

$(LOCAL_DEST)/pwtLib/memSelfTest.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/pwtLib/normalExecution.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/pwtLib/ObjectBase.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/pwtLib/OverLayTest.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/pwtLib/PatternLog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/pwtLib/pwtLoadTiming.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/pwtLib/SequentialMatch.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/pwtLib/SyncClock.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/pwtLib/TmuUtil.o: CPPDEFS := $(CPPDEFS) -DEXCLUDE_DATACORE
$(LOCAL_DEST)/pwtLib/TmuUtil.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/pwtLib/vx6DiagContext.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/pwtLib/vx6DiagTestObjectBase.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/pwtLib/TestScape/testScape_obj.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \
	-I/vobs/ltx_drivers/include \
	-I/vobs/ltx_libs/include \
	$(CPPINCS_DIAG) \

$(LOCAL_DEST)/pwtLib/TestScape/FX1/FX1_testScape_obj.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \
	-I/vobs/ltx_drivers/include \
	-I/vobs/ltx_libs/include \
	$(CPPINCS_DIAG) \

$(LOCAL_DEST)/patternParser/FX1/FX1_diagPatLex.o: CPPFLAGS += -w
