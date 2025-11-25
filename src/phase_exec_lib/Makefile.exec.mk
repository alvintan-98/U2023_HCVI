
include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	GetLibraryRevision.cpp \
	4gl/base/expr/yy_expr_lexer.cpp \
	4gl/base/expr/yy_expr_parser.cpp \
	4gl/class/WaferStorage/WaferStorage.cpp \
	4gl/class/pat_support/PatternBlock.cpp \
	4gl/class/pat_support/EVP_IdDir.cpp \
	4gl/class/generic_access/BlockServant.cpp \
	4gl/class/generic_access/TestProgBlock.cpp \
	4gl/class/generic_access/GenericAccessCap.cpp \
	4gl/object_load/capconnect/ResourceDataCap.cpp \
	primitives/WriteDebugLog.cpp \
	ExpiringLicenseCheck.cpp \

CXXSOURCES := \
	identifyLibExec.cxx \
	4gl/base/SharedString/SharedString.cxx \
	4gl/base/TestId/TestIdTable.cxx \
	4gl/base/array/ArrayExprFuncs.cxx \
	4gl/base/array/ArrayId.cxx \
	4gl/base/array/DataArray.cxx \
	4gl/base/array/evc_ArrayId.cxx \
	4gl/base/expr/Expr.cxx \
	4gl/base/expr/ExprDisplayFormat.cxx \
	4gl/base/expr/ExprTypeConverter.cxx \
	4gl/base/expr/ExprTypeConverterData.cxx \
	4gl/base/expr/FlattenRpn.cxx \
	4gl/base/expr/InstantExpr.cxx \
	4gl/base/expr/PatternLabels.cxx \
	4gl/base/expr/TypeConverterVPtrKludge.cxx \
	4gl/base/expr/evaluate.cxx \
	4gl/base/expr/expr_array.cxx \
	4gl/base/expr/expr_dependents.cxx \
	4gl/base/expr/expr_dlog_text.cxx \
	4gl/base/expr/expr_enum.cxx \
	4gl/base/expr/expr_error.cxx \
	4gl/base/expr/expr_jam.cxx \
	4gl/base/expr/expr_main.cxx \
	4gl/base/expr/expr_print.cxx \
	4gl/base/expr/expr_prompt.cxx \
	4gl/base/expr/expr_type.cxx \
	4gl/base/expr/expr_util.cxx \
	4gl/base/expr/func_array.cxx \
	4gl/base/expr/func_parm_stack.cxx \
	4gl/base/expr/func_table.cxx \
	4gl/base/expr/get_eng_value.cxx \
	4gl/base/expr/parse.cxx \
	4gl/base/expr/symbol.cxx \
	4gl/base/pge/PinGroupExpr.cxx \
	4gl/base/shmptr/VMemory/VMemoryUtil.cxx \
	4gl/base/window_notify/central_msg.cxx \
	4gl/base/window_notify/window_notify.cxx \
	4gl/base/window_notify/wnid.cxx \
	4gl/class/Attributes/EV_Attr.cxx \
	4gl/class/Attributes/TS_Attr.cxx \
	4gl/class/Attributes/Vx6_Attr.cxx \
	4gl/class/Attributes/Vx6_AttrTable.cxx \
	4gl/class/Bin/Bin.cxx \
	4gl/class/Bin/BinMap.cxx \
	4gl/class/CTest/EVCT_Section.cxx \
	4gl/class/CTest/EVCT_Section_Stage3.cxx \
	4gl/class/CTest/EVO_CTest.cxx \
	4gl/class/CTest/EVO_CTest_Stage3.cxx \
	4gl/class/ETest/EVO_ETest.cxx \
	4gl/class/ETest/EVO_ETest_Stage3.cxx \
	4gl/class/ExprContext/EVO_ExprContext.cxx \
	4gl/class/GDT/EVO_GDT.cxx \
	4gl/class/GDT/EVO_GDT_USER.cxx \
	4gl/class/GDT/GDT_Example.cxx \
	4gl/class/GDT/GDT_Instrument.cxx \
	4gl/class/hardware/HWT_Support.cxx \
	4gl/class/hardware/HWT_vptr_kludge.cxx \
	4gl/class/MSD/EVO_Msd.cxx \
	4gl/class/MSD/EVO_Msd_Stage3.cxx \
	4gl/class/MSD/EV_DigitalBase.cxx \
	4gl/class/MSD/MsdSupport.cxx \
	4gl/class/NewFlow/FlowNode.cxx \
	4gl/class/NewFlow/NewFlow.cxx \
	4gl/class/NewFlow/NewFlowWalk.cxx \
	4gl/class/NewFlow/NewFlow_Stage3.cxx \
	4gl/class/NewFlow/NewFlow_TRIL.cxx \
	4gl/class/NewFlow/SubFlow.cxx \
	4gl/class/NewFlow/UNO_TestGroup.cxx \
	4gl/class/NewFlow/UTL_MomentoGroup.cxx \
	4gl/class/PatSetup/PatSetup_Stage3.cxx \
	4gl/class/PatSetup/PatSetup_Exceptions_Stage3.cxx \
	4gl/class/PatternMap/PatternMap.cxx \
	4gl/class/PatternWorkSpace/DNT_WSLevelsFileInterface.cxx \
	4gl/class/PatternWorkSpace/WSFileInterfaces.cxx \
	4gl/class/PatternWorkSpace/WSVectorDataObjects.cxx \
	4gl/class/PatternWorkSpace/WSVectorDataStorage.cxx \
	4gl/class/PatternWorkSpace/WSVectorDataStorage_TRIL.cxx \
	4gl/class/AliasMap/EVO_AliasMapSupport.cxx \
	4gl/class/StoredState/StoredState.cxx \
	4gl/class/StoredState/StoredStateArray.cxx \
	4gl/class/StoredState/StoredState_TRIL.cxx \
	4gl/class/SyncReference/EVO_SyncReference_Stage3.cxx \
	4gl/class/TIPattern/BaseSignalHeaderRec_VPtrKludge.cxx \
	4gl/class/TIPattern/MicroInstrParser.cxx \
	4gl/class/TIPattern/PatternFileInterfaces.cxx \
	4gl/class/TIPattern/PatternLV.cxx \
	4gl/class/TIPattern/PatternLV_Compile.cxx \
	4gl/class/TIPattern/PatternLV_Incremental.cxx \
	4gl/class/TIPattern/PatternLV_Loader.cxx \
	4gl/class/TIPattern/PatternLV_RunTimeSupport.cxx \
	4gl/class/TIPattern/PatternLV_TS_Compile.cxx \
	4gl/class/TIPattern/PatternLV_Support.cxx \
	4gl/class/TIPattern/SignalHeader.cxx \
	4gl/class/TIPattern/TIPattern.cxx \
	4gl/class/TIPattern/TIPattern_Stage3.cxx \
	4gl/class/TIPattern/TIPattern_TRIL.cxx \
	4gl/class/TIPattern/TranslationObj.cxx \
	4gl/class/TranslationTable/WFDescription.cxx \
	4gl/class/UTLObjects/BasicVarInterface.cxx \
	4gl/class/UTLObjects/UDSDiagSupport.cxx \
	4gl/class/UTLObjects/UTLBurstSupport.cxx \
	4gl/class/UTLObjects/UTLFocusFrequencySupport.cxx \
	4gl/class/UTLObjects/UTLRFDSPRecorderSupport.cxx \
	4gl/class/UTLObjects/UTL_GenBurstExec.cxx \
	4gl/class/UTLObjects/UTLLevelsSupport.cxx \
	4gl/class/UTLObjects/UTLModelSupport.cxx \
	4gl/class/UTLObjects/UTLPatSetupSupport.cxx \
	4gl/class/UTLObjects/UTLPatternSupport.cxx \
	4gl/class/UTLObjects/UTLPatternTranslateSupport.cxx \
	4gl/class/UTLObjects/UTLSureTestSupport.cxx \
	4gl/class/UTLObjects/UTLSyncReferenceSupport.cxx \
	4gl/class/UTLObjects/UTLWFCaptureSupport.cxx \
	4gl/class/UTLObjects/UTLWaveformSupport.cxx \
	4gl/class/UTLObjects/UTL_BaseMid.cxx \
	4gl/class/UTLObjects/UTL_FuncCallExecute.cxx \
	4gl/class/UTLObjects/UTL_MidData.cxx \
	4gl/class/UTLObjects/UTL_SerMapIter.cxx \
	4gl/class/UTLObjects/UTLSerMapIterSupport.cxx \
	4gl/class/UTLObjects/UTL_TMBaseExec.cxx \
	4gl/class/UTLObjects/UTL_ResultsProcessingExec.cxx \
	4gl/class/UTLObjects/UTL_UTestExecute.cxx \
	4gl/class/UTLObjects/VerifyPinGroup.cxx \
	4gl/class/UTLObjects/UTL_PlotDefaults.cxx \
	4gl/class/UTLObjects/UTL_SerMapExec.cxx \
	4gl/class/UTLObjects/UTLSerMapIterSupport.cxx \
	4gl/class/UTLObjects/UTLProgramSection.cxx\
	4gl/class/UTLObjects/UTLCommonDigitalSupport.cxx \
	4gl/class/UTLObjects/UNO_ShmooExecute.cxx \
	4gl/class/UTLObjects/UNO_MarginExecute.cxx \
	4gl/class/UTLObjects/UNO_DeviceSetupExecute.cxx \
	4gl/class/UTLObjects/UNO_DeviceSetupResolve.cxx \
	4gl/class/UTLObjects/UUT_BlockBreakpoints.cxx \
	4gl/class/WaferDescriptor/WaferDescriptor.cxx \
	4gl/class/Waveform/WFDataLog.cxx \
	4gl/class/Waveform/WFDataLogFile.cxx \
	4gl/class/Waveform/WFTable.cxx \
	4gl/class/Waveform/WFUtility.cxx \
	4gl/class/axis/Axis.cxx \
	4gl/class/axis/EVO_ExprVariance.cxx \
	4gl/class/axis/EVO_NewVariance.cxx \
	4gl/class/axis/EVO_ParameterVariance.cxx \
	4gl/class/axis/EVO_RelativeVariance.cxx \
	4gl/class/axis/EVO_SpecVariance.cxx \
	4gl/class/axis/EVO_Variance.cxx \
	4gl/class/axis/EVO_VarianceVptr.cxx \
	4gl/class/calibration/Calibration.cxx \
	4gl/class/constraint/PinTypeConstraint.cxx \
	4gl/class/contextStack/contextStack.cxx \
	4gl/class/device/Loadboard_TRIL.cxx \
	4gl/class/device/PT_vptr_kludge.cxx \
	4gl/class/device/Pgid.cxx \
	4gl/class/device/Pin_TRIL.cxx \
	4gl/class/device/PinType.cxx \
	4gl/class/device/PinGroup.cxx \
	4gl/class/device/Setup.cxx \
	4gl/class/dll_method/DLL_Installation.cxx \
	4gl/class/dll_method/dll_Foreman.cxx \
	4gl/class/dll_method/dll_method.cxx \
	4gl/class/dll_method/dll_startup.cxx \
	4gl/class/ghost/GhostExec.cxx \
	4gl/class/levels/Levels.cxx \
	4gl/class/log/Log.cxx \
	4gl/class/lookup/Lookup.cxx \
	4gl/class/mid/ArrayArg.cxx \
	4gl/class/mid/DLMid.cxx \
	4gl/class/mid/DLMidInfo.cxx \
	4gl/class/mid/DLMid_internal.cxx \
	4gl/class/mid/ExtIntfMid.cxx \
	4gl/class/mid/ExtIntfMidInfo.cxx \
	4gl/class/mid/ExtIntfMid_internal.cxx \
	4gl/class/mid/Mid.cxx \
	4gl/class/mid/Mid_internal.cxx \
	4gl/class/mid/TAMidParam_VPtrKludge.cxx \
	4gl/class/mid/TMBaseMid.cxx \
	4gl/class/mid/TMBaseMid_internal.cxx \
	4gl/class/mid/TMMid.cxx \
	4gl/class/mid/TMMidInfo.cxx \
	4gl/class/mid/TMMid_internal.cxx \
	4gl/class/mid/TestArgMidParam.cxx \
	4gl/class/mid/UFMid.cxx \
	4gl/class/mid/UFMidInfo.cxx \
	4gl/class/mid/UFMid_internal.cxx \
	4gl/class/pat_support/CCTSupport.cxx \
	4gl/class/pat_support/DNT_CellTransition.cxx \
	4gl/class/pat_support/EVP_AliasGroupId.cxx \
	4gl/class/pat_support/EVP_GCellId.cxx \
	4gl/class/pat_support/EVP_IdGWID.cxx \
	4gl/class/pat_support/EVP_PSELId.cxx \
	4gl/class/pat_support/EVP_IdGroup.cxx \
	4gl/class/pat_support/EVP_IdLookup.cxx \
	4gl/class/pat_support/EVP_PatternIdObjects.cxx \
	4gl/class/pat_support/EVP_VectorID.cxx \
	4gl/class/pat_support/MSTriggers.cxx \
	4gl/class/pat_support/MemoryBitMap.cxx \
	4gl/class/pat_support/MemoryBitMapFile.cxx \
	4gl/class/pat_support/MemoryDescriptor.cxx \
	4gl/class/pat_support/MemoryPageDescriptor.cxx \
	4gl/class/pat_support/PWTBase_Stage3.cxx \
	4gl/class/pat_support/PatternDebug_Stage3.cxx \
	4gl/class/pat_support/PatternGroupFileInt.cxx \
	4gl/class/pat_support/PatternGroupRuntime.cxx \
	4gl/class/pat_support/Segments_Stage3.cxx \
	4gl/class/pat_support/WFTid_Stage3.cxx \
	4gl/class/pat_support/neu_Redundancy.cxx \
	4gl/class/plot/Plot.cxx \
	4gl/class/plot/Plot_Stage3.cxx \
	4gl/class/plot/TestSpace.cxx \
	4gl/class/plot/TestSpace_TRIL.cxx \
	4gl/class/run_time/RunTimeData.cxx \
	4gl/class/run_time/RunTimeData_Stage3.cxx \
	4gl/class/search/EVO_Search.cxx \
	4gl/class/search/EVO_Search_TRIL.cxx \
	4gl/class/spec/EVO_Parameter.cxx \
	4gl/class/spec/EVO_Spec.cxx \
	4gl/class/spec/EV_BasePeriodSpec.cxx \
	4gl/class/suspend_state/PinState.cxx \
	4gl/class/suspend_state/SuspendState.cxx \
	4gl/class/symtab/PinGroupData.cxx \
	4gl/class/symtab/TestProg.cxx \
	4gl/class/symtab/TestProg_Stage3.cxx \
	4gl/class/symtab/symtab.cxx \
	4gl/class/test/Test.cxx \
	4gl/class/test/Test_Stage3.cxx \
	4gl/class/test/Test_Stage3_vtl.cxx \
	4gl/class/test/Test_TRIL.cxx \
	4gl/class/test_options/EVO_Option.cxx \
	4gl/class/wf_capture/WFCapture_Stage3.cxx \
	4gl/customer_interface/evc_Pgid.cxx \
	4gl/customer_interface/evc_RunTime.cxx \
	4gl/init/MIUConfig.cxx \
	4gl/init/shmem_struct.cxx \
	4gl/init/tester_struct.cxx \
	4gl/object_load/BaseSymbolGenerate.cxx \
	4gl/object_load/EVResource.cxx \
	4gl/object_load/ImportExport.cxx \
	4gl/object_load/UTLResource_EXEC.cxx \
	4gl/object_load/UTLResource_Stage3.cxx \
	4gl/oint/hwoint/MasterCellList.cxx \
	4gl/oint/hwoint/MasterCellList_TRIL.cxx \
	4gl/oint/hwoint/hwoint.cxx \
	MultiSite/Multi_Boolean.cxx \
	MultiSite/Multi_Double.cxx \
	MultiSite/Multi_EV_Pgid.cxx \
	MultiSite/Multi_EV_Plid.cxx \
	MultiSite/Multi_Float.cxx \
	MultiSite/Multi_Int32.cxx \
	MultiSite/Multi_Str.cxx \
	MultiSite/Multi_UnsignedInt.cxx \
	MultiSite/Multi_evS_search_errors.cxx \
	MultiSite/Multi_ev_RTLS_pin_mode.cxx \
	MultiSite/Multi_evc_Pgid.cxx \
	MultiSite/Multi_evc_status.cxx \
	MultiSite/Multisite.cxx \
	exec/ghost/FlowWalk.cxx \
	exec/ghost/Ghost.cxx \
	exec/ghost/GhostExecution.cxx \
	exec/ghost/exec_datalog.cxx \
	exec/ghost/exec_globals.cxx \
	exec/ghost/exec_globals_Stage3.cxx \
	exec/ghost/exec_sys_config.cxx \
	exec/ghost/ghost_output.cxx \
	exec/ghost/ghost_tc.cxx \
	exec/ghost/iu_convert.cxx \
	exec/ghost/qdiag_exec.cxx \
	exec/ghost/UxiNotify.cxx \
	exec/threads/tm_sim_connection.cxx \
	external_interface/primitives/DS_testers/epif_primitives/epif_primitives.cxx \
	external_interface/primitives/DS_testers/glbif_microp/glbif_microp.cxx \
	external_interface/primitives/DS_testers/glbif_primitives/glbif_command.cxx \
	external_interface/primitives/DS_testers/glbif_primitives/glbif_primitives.cxx \
	external_interface/primitives/DS_testers/epif_timer/epif_timer.cxx \
	external_interface/primitives/all_testers/gpib/gpib.cxx \
	external_interface/primitives/all_testers/gpib/gpib_glbif.cxx \
	external_interface/primitives/all_testers/gpib/gpib_sbus.cxx \
	integrity_tests/typedefs_test.cxx \
	ltxzip/ltxzip_obj.cxx \
	ltxzip/lzss.cxx \
	etic/EVe_Sites.cxx \
	etic/MinorId.cxx \
	primitives/BuildId.cxx \
	primitives/PerfReport.cxx \
	primitives/Profiler/AutoProfiler.cxx \
	primitives/TimeStamp.cxx \
	primitives/UTLErrorHandler.cxx \
	primitives/enum_names.cxx \
	primitives/evFifoSync.cxx \
	primitives/ev_GetTime.cxx \
	primitives/ev_timer.cxx \
	primitives/sw_test.cxx \
	primitives/tpa_fail_assert.cxx \
	primitives/tr_error_handler.cxx \
	rtls/pins/load_pin_group.cxx \
	rtls/pins/set_pin_map.cxx \
	rtm/AIOSaves.cxx \
	rtm/ev_tester_init.cxx \
	rtm/evx_commands.cxx \
	rtm/globals.cxx \
	rtm/init_dynamic_config.cxx \
	rtm/init_user_config.cxx \
	rtm/rtm.cxx \
	rtm/sem.cxx \
	rtm/socketop.cxx \
	rtm/sur_main.cxx \
	rtus/cb_strings.cxx \
	rtus/system_configs.cxx \
	rtus/STSupport.cxx \
	tpa_lib/common/ErrorPacket.cxx \
	tpa_lib/common/TPA_ChangeFlag.cxx \
	tpa_lib/common/ev_TM_dsp.cxx \
	tpa_lib/common/ev_hfm_support.cxx \
	tpa_lib/common/fifo.cxx \
	tpa_lib/common/micro_packet.cxx \
	tpa_lib/common/packet.cxx \
	tpa_lib/common/server_vector.cxx \
	tpa_lib/common/sig_sleep.cxx \
	tpa_lib/common/tpa_init.cxx \
	tpa_lib/focus_cal/d_array.cxx \
	tpa_lib/focus_cal/d_list.cxx \
	tpa_lib/focus_cal/ev_bft_VX4.cxx \
	tpa_lib/focus_cal/ev_bft_array.cxx \
	trigger/datalog/DlogFilterExpr.cxx \
	trigger/datalog/DlogTestId.cxx \
	trigger/datalog/DlogTestInfo.cxx \
	trigger/datalog/EV_DlogEnable.cxx \
	trigger/datalog/EV_DlogProgInfo.cxx \
	trigger/datalog/EV_TestBlock.cxx \
	trigger/datalog/EV_TestColDlog.cxx \
	trigger/datalog/EV_TextDlog.cxx \
	trigger/datalog/ev_base_dlog.cxx \
	trigger/datalog/ev_capacitance_dlog.cxx \
	trigger/datalog/ev_char_dlog.cxx \
	trigger/datalog/ev_curPSPat_dlog.cxx \
	trigger/datalog/ev_currentPMU_dlog.cxx \
	trigger/datalog/ev_currentPS_dlog.cxx \
	trigger/datalog/ev_dlog_header_base.cxx \
	trigger/datalog/ev_end_test_dlog.cxx \
	trigger/datalog/ev_exec_end_dlog.cxx \
	trigger/datalog/ev_exec_start_dlog.cxx \
	trigger/datalog/ev_float_dlog.cxx \
	trigger/datalog/ev_frequency_dlog.cxx \
	trigger/datalog/ev_func_dlog.cxx \
	trigger/datalog/ev_int_dlog.cxx \
	trigger/datalog/ev_linearity_dlog.cxx \
	trigger/datalog/ev_param_dlog.cxx \
	trigger/datalog/ev_pats_dlog.cxx \
	trigger/datalog/ev_pins_dlog.cxx \
	trigger/datalog/ev_pseq_dlog.cxx \
	trigger/datalog/ev_redundancy_dlog.cxx \
	trigger/datalog/ev_release_dlog.cxx \
	trigger/datalog/ev_reset_dlog.cxx \
	trigger/datalog/ev_setup_dlog.cxx \
	trigger/datalog/ev_summary_dlog.cxx \
	trigger/datalog/ev_test_dlog.cxx \
	trigger/datalog/ev_voltageAdc_dlog.cxx \
	trigger/datalog/ev_voltagePMU_dlog.cxx \
	trigger/datalog/ev_wafer_dlog.cxx \

CPPFLAGS += -Wno-delete-non-virtual-dtor

LIBS := \
	-lDCVDatalog\
	-lDCVLoadboard\
	-lCosmLib\
	-lCap\
	-lplugins \
	-lstgcore_uxi_servants \
	-lstgcore_uxi \
	-lstgcore_uipc \
	-lObjProc \
	-lpthread \
	$(LICENSING_LIBRARY_ARGS) \
	-lGpibWrapper \
	-lyxx \
	-lstgcore_ascii_io \
	-lstgcore_rfa \
	-lstgcore_optionscfg \
	-lstgcore_subflowsync_server \
	-lstgcore_subflowsyncRT \
	-lstgcore_crash_handler \
	$(ENCRYPTION_LIBRARY_ARGS) \


TARGET := exec

i686_linux_2.6.32/4gl/class/symtab/TestProg.o: CPPFLAGS += -fno-access-control

WOPTIONS := -Wno-char-subscripts -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized -Wno-class-memaccess

include /vobs/lc-comp/cosmos/environment/make/envision.mk


#------------------------------------------------------------------------------
# Local targets.
#------------------------------------------------------------------------------

KLUDGE_FILES := 4gl/base/expr/TypeConverterVPtrKludge.hxx 4gl/class/TIPattern/BaseSignalHeaderRec_VPtrKludge.hxx 4gl/class/TIPattern/PatternLV_VPtrKludge.hxx 4gl/class/axis/EVO_VarianceVptr.hxx 4gl/class/device/PT_vptr_kludge.hxx 4gl/class/hardware/HWT_vptr_kludge.hxx 4gl/class/mid/TAMidParam_VPtrKludge.hxx 

prebuild:: $(KLUDGE_FILES)

clean::
	$(RM) -rf $(KLUDGE_FILES)


#------------------------------------------------------------------------------
# Per-file options.
#------------------------------------------------------------------------------

CPPDEFS := -DLINUX -DENABLE_DEBUG -DTRIL -DLINUX_TARGET -DENVISION -DENVISION_TC -DPHASE_EXEC_LIB -Di686 -DFORCE -DUNIFIED_BUILD -D_POSIX_C_SOURCE=199506L -D__EXTENSIONS__ -DNARROWPROTO -DXTFUNCPROTO -DC_PLUSPLUS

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
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/src/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/release/include \
	-isystem $(BOOST_DIR)/include \
	-I/usr/X11R6/include \
	-I/vobs \
	-I/vobs/src/phase_exec_lib/MultiSite \
	-I/vobs/src/phase_exec_lib/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/testerbus \
    -I/vobs/objects \
    -I/vobs/objects/uipc/envision/include \
    -I/vobs/objects/uipc/client_lib \
    -I/vobs/src/exec/threads \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/sys \
	-I/vobs/vars \
	-isystem $(VALGRIND_DIR)/include \
	-I/vobs/ima/system/src/SubflowSync/rt \
	-I. \
	-idirafter /usr/lib/$(ARCH_TYPE)-redhat-linux5E/include \

CPPINCS_DIAG := -I/vobs/diags/include -I/vobs/lc-comp/core -I/vobs/lc-comp/core/corelib -I/vobs/lc-comp/core -I/vobs/lc-comp/core/instrument_generic -I/vobs/lc-comp/core -I/vobs/lc-comp/core/testerbus -I/vobs/lc-comp/cosmos 

CPPINCS_STAGE1 := $(CPPINCS)
CPPINCS_STAGE3 := $(CPPINCS) -I/vobs/src/include/FX1

CPPINCS_STAGE1_MID  := $(CPPINCS_STAGE1) -I/vobs/src/phase_exec_lib/4gl/class/mid
CPPINCS_STAGE1_HTML := $(CPPINCS_STAGE1) -I/vobs/vendor/XmHTML/include 
CPPINCS_STAGE1_EXPR := $(CPPINCS_STAGE1_HTML) -I/vobs/src/phase_exec_lib/4gl/base/expr

CPPINCS_STAGE3_HTML := $(CPPINCS_STAGE3) -I/vobs/vendor/XmHTML/include
CPPINCS_STAGE3_TESTSCAPE := -I/vobs/ltx_drivers/msd/etic -I/vobs/diags/include -I/vobs/testscape/Source -I/vobs/testscape/Source/IDrivers -I/vobs/testscape/Source/IDrivers/IDrivers -I/vobs/testscape/Source/IDrivers/Inventory -I/vobs/testscape/Source/IDrivers/Sba -I/vobs/testscape/Source/IDrivers/MeterMan -I/vobs/testscape/Source/Core -I/vobs/testscape/Source/Core/StiUtil -I/vobs/testscape/Source/Core/SolarisPort -I/vobs/cx_test_programs/Maintenance/DutSiteCommon $(CPPINCS_STAGE3) -I/vobs/src/diags/x_series/fx_digital/test_methods
CPPINCS3N0 := $(CPPINCS_STAGE3) -I/vobs/src/phase_exec_lib/tpa_lib/rpc -I/vobs/src/phase_exec_lib/4gl/class/device -I/vobs/src/phase_exec_lib/4gl/class/hardware -I/vobs/src/phase_exec_lib/4gl/class/mid -I/vobs/src/phase_exec_lib/4gl/class/pat_support
CPPINCS3N6 := $(CPPINCS_STAGE3_HTML) -I/vobs/src/phase_exec_lib/4gl/base/expr -I/vobs/src/phase_exec_lib/4gl/class/TIPattern
CPPINCS3N9 := -I/vobs/ltx_drivers/msd/etic $(CPPINCS_STAGE3) 

$(LOCAL_DEST)/4gl/class/contextStack/contextStack.o: OPTIMIZATION_OPTIONS := -O3

$(LOCAL_DEST)/exec/threads/tm_sim_connection.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/exec/ghost/ghost_output.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/exec/ghost/exec_globals.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/primitives/tr_error_handler.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/primitives/UTLErrorHandler.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/primitives/PerfReport.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/primitives/enum_names.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/primitives/ev_GetTime.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/primitives/ev_timer.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/primitives/tpa_fail_assert.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/primitives/TimeStamp.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/primitives/evFifoSync.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/primitives/Profiler/AutoProfiler.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/primitives/dll_method/Source_Selection.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/primitives/dll_method/makefile_creation.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/integrity_tests/typedefs_test.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/object_load/BaseSymbolGenerate.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1) \

$(LOCAL_DEST)/4gl/object_load/ImportExport.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1) \

$(LOCAL_DEST)/4gl/primitives/tm_icon_loader.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/primitives/swo.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/primitives/swo_matrix.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/primitives/ev_motif_common.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/primitives/CommentDialog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/primitives/pin_finder.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/primitives/spec_finder.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/primitives/FlavorFinder.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/primitives/pattern_finder.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/primitives/XdefaultDialog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/primitives/icon_finder.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/primitives/ProgramControlPanel.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/primitives/ProgramValidate.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/primitives/matrix_navigate.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/primitives/ev_object_finder.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/primitives/evm_pattern_finder.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/primitives/sitebar.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/primitives/ev_x_error.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/init/shmem_struct.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/base/shmptr/VMemory/VMemoryUtil.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/base/expr/expr_main.o: CPPDEFS := $(CPPDEFS) -Dyy_assert_disable_
$(LOCAL_DEST)/4gl/base/expr/expr_main.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \
	-I/vobs/vendor/Yacc++/Version2.4/linux/ltx/inc.lnx \

$(LOCAL_DEST)/4gl/base/expr/FlattenRpn.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/Expr.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/parse.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/symbol.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/func_array.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/func_parm_stack.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/get_eng_value.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/expr_jam.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/expr_type.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/ExprTypeConverter.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/TypeConverterVPtrKludge.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/expr_dependents.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/expr_error.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/expr_enum.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/expr_array.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/InstantExpr.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/expr_util.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/expr_print.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/expr_dlog_text.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/expr_prompt.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/ExprTypeConverterData.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/PatternLabels.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/evaluate.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/expr/ExprDisplayFormat.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_EXPR) \

$(LOCAL_DEST)/4gl/base/array/ArrayId.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \
	-I/vobs/src/phase_exec_lib/4gl/base/array \

$(LOCAL_DEST)/4gl/base/array/DataArray.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/base/array/evc_ArrayId.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/base/array/ArrayExprFuncs.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/base/window_notify/window_notify.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/base/window_notify/wnid.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/base/window_notify/central_msg.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/base/pge/PinGroupExpr.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/base/TestId/TestIdTable.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/base/SharedString/SharedString.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/CTest/EVCT_Section.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/CTest/EVO_CTest.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/contextStack/contextStack.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/mid/ArrayArg.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/mid/Mid.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/mid/TestArgMidParam.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/mid/Mid_internal.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/mid/TMBaseMid.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/mid/TMBaseMid_internal.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/mid/TMMid.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/mid/TMMid_internal.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/mid/TMMidInfo.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/mid/UFMid.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/mid/UFMid_internal.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/mid/UFMidInfo.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/mid/DLMid.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/mid/DLMid_internal.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/mid/DLMidInfo.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/mid/ExtIntfMid.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/mid/ExtIntfMid_internal.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/mid/ExtIntfMidInfo.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/mid/CadenceProc.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/test_options/EVO_Option.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/symtab/symtab.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/symtab/TestProg.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/symtab/PinGroupData.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/levels/Levels.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/device/PinGroup.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/device/Pgid.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/device/Setup.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/device/Loadboard.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/suspend_state/SuspendState.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/spec/EVO_Spec.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/spec/EVO_Parameter.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/spec/EV_BasePeriodSpec.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/test/Test.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/test/Test_TRIL.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/ETest/EVO_ETest.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/ghost/GhostExec.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/log/Log.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/StoredState/StoredStateArray.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/StoredState/StoredState.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/StoredState/StoredState_TRIL.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/plot/Plot.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/plot/TestSpace.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/plot/TestSpace_TRIL.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/axis/Axis.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/class/axis/EVO_Variance.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/class/axis/EVO_VarianceVptr.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \
	-I/vobs/src/phase_exec_lib/4gl/class/axis \

$(LOCAL_DEST)/4gl/class/axis/EVO_NewVariance.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/class/axis/EVO_ParameterVariance.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/class/axis/EVO_SpecVariance.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/class/axis/EVO_ExprVariance.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/class/axis/EVO_RelativeVariance.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/class/search/EVO_Search.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/Attributes/EV_Attr.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/Bin/Bin.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/Bin/BinMap.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/NewFlow/NewFlow.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/NewFlow/SubFlow.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/NewFlow/FlowNode.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/NewFlow/NewFlow_TRIL.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/NewFlow/UNO_TestGroup.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/NewFlow/UTL_MomentoGroup.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/TIPattern/TIPattern.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/class/TIPattern/TranslationObj.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/class/TIPattern/TIPattern_TRIL.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/class/TIPattern/PatternLV.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/class/TIPattern/MicroInstrParser.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/class/TIPattern/PatternLV_Incremental.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/class/pat_support/PatternGroupRuntime.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/pat_support/PatternBlock.o: CPPDEFS := $(CPPDEFS) -I/vobs/vendor/json
$(LOCAL_DEST)/4gl/class/pat_support/PatternBlock.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \
	-I/vobs/vendor/json \

$(LOCAL_DEST)/4gl/class/PatternWorkSpace/WSVectorDataStorage.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/PatternWorkSpace/WSVectorDataObjects.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/PatternWorkSpace/WSVectorDataStorage_TRIL.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/PatternWorkSpace/DNT_WSLevelsFileInterface.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/PatternMap/PatternMap.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/WaferDescriptor/WaferDescriptor.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/ExprContext/EVO_ExprContext.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/dll_method/dll_method.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/dll_method/dll_Foreman.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/dll_method/DLL_Installation.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/dll_method/dll_startup.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/MSD/EV_DigitalBase.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/class/MSD/EVO_Msd.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/class/MSD/MsdSupport.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_HTML) \

$(LOCAL_DEST)/4gl/class/Waveform/WFTable.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/Waveform/WFDataLog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \
	-I/vobs/src/phase_exec_lib/4gl/class/Waveform \

$(LOCAL_DEST)/4gl/class/Waveform/WFDataLogFile.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \
	-I/vobs/src/phase_exec_lib/4gl/class/Waveform \

$(LOCAL_DEST)/4gl/class/hardware/HardwareSupport.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/hardware/HardwareParse.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/Margin/EVO_Margin.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/BasicVarInterface.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTL_BaseMid.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTL_MidData.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTL_TMBaseExec.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTL_ResultsProcessingExec.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTL_UTestExecute.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/Breakpoint.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTL_FuncCallExecute.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTL_GenBurstExec.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTLLevelsSupport.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTLModelSupport.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTLPatternSupport.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTLWaveformSupport.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTLWFCaptureSupport.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTLPatDebugWFCaptureSupport.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/VerifyPinGroup.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTLDSPSupport.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTLPatternTranslateSupport.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UDSDiagSupport.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTL_SerMapIter.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTLFocusFrequencySupport.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \
	
$(LOCAL_DEST)/4gl/class/UTLObjects/UTLRFDSPRecorderSupport.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTLCommonDigitalSupport.o: CPPDEFS := $(CPPDEFS)
$(LOCAL_DEST)/4gl/class/UTLObjects/UTLCommonDigitalSupport.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UNO_ShmooExecute.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UNO_Margin.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/class/run_time/RunTimeData.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/4gl/customer_interface/evc_Pgid.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1) \

$(LOCAL_DEST)/trigger/datalog/DlogTestId.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/DlogFilterExpr.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/DlogTestInfo.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/EV_DlogEnable.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_base_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_param_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_pins_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_float_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_wafer_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_char_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_int_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_summary_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_dlog_header_base.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_exec_start_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_exec_end_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_setup_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_test_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_end_test_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_reset_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_release_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_voltagePMU_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_voltageAdc_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_linearity_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_redundancy_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_frequency_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_currentPMU_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_currentPS_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_curPSPat_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_pats_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_pseq_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/trigger/datalog/ev_capacitance_dlog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/rtm/AIOSaves.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/rtm/sur_main.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/rtm/socketop.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/rtm/evx_commands.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/rtm/sem.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/rtm/rtm.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/MultiSite/Multi_Boolean.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/MultiSite/Multi_Double.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/MultiSite/Multi_EV_Pgid.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/MultiSite/Multi_EV_Plid.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/MultiSite/Multi_Float.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/MultiSite/Multi_Int32.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/MultiSite/Multi_UnsignedInt.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/MultiSite/Multi_ev_RTLS_pin_mode.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/MultiSite/Multi_Str.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/MultiSite/Multisite.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/MultiSite/Multi_evc_Pgid.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/MultiSite/Multi_evc_status.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/MultiSite/Multi_evS_search_errors.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/tpa_lib/focus_cal/d_list.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/tpa_lib/focus_cal/d_array.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/tpa_lib/rpc/evMetricStuff.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE1_MID) \

$(LOCAL_DEST)/exec/ghost/Ghost.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/exec/ghost/GhostExecution.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/exec/ghost/exec_datalog.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/exec/ghost/FlowWalk.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/exec/ghost/qdiag_exec.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/exec/ghost/exec_sys_config.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/exec/ghost/iu_convert.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/exec/ghost/ghost_tc.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/exec/ghost/exec_globals_Stage3.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \

$(LOCAL_DEST)/primitives/BuildId.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/primitives/sw_test.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/rtm/init_user_config.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtm/init_dynamic_config.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtm/ev_tester_init.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtm/globals.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/rtls_MF_callbacks.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/pattern/ev_pt_errors.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/pins/pin_type_mix.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/pins/load_pin_group.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/pins/set_pin_map.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/pins/pin_mode.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/pins/get_pin_mode.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/pins/test_pin_type.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/levels/adc/measure_voltage_adc.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/levels/adc/test_voltage_adc.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/levels/dps/test_current_ps_pattern.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/levels/dps/test_current_ps.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/levels/dps/measure_current_ps.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/levels/dps/measure_current_ps_pattern.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/levels/dps/voltage_ps.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/levels/dps/get_voltage_ps.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/levels/levels/levels.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/levels/levels/get_levels.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/levels/ppmu/voltage_ppmu.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/levels/ppmu/get_voltage_ppmu.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/levels/ppmu/measure_current_ppmu.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/levels/ppmu/test_current_ppmu.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/levels/ppmu/current_ppmu.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/levels/ppmu/get_current_ppmu.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/levels/ppmu/measure_voltage_ppmu.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/levels/ppmu/test_voltage_ppmu.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/logic_wf/3gl/get_set_pins.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/logic_wf/3gl/set_pins.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/parameters/param_check.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/parameters/rtls_dynamic_config.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/parameters/rtls_param_test.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/primitives/block_write.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/primitives/write_int.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/primitives/write_float.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/primitives/read_int.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/primitives/read_float.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/utility/config_to_CM.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/utility/set_default_mode.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/utility/load_sys_type.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/utility/tester_ready.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \
	$(CPPINCS_DIAG) \

$(LOCAL_DEST)/rtls/utility/board_ids.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/utility/physical_config.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/utility/tester_config.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/utility/rtls_support.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/utility/tester_init.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/utility/ev_delay.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/utility/synchro_config.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/misc/get_connect.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/misc/connect.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/misc/disconnect.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/misc/test_float.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/misc/get_cbits.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/misc/set_cbits.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/misc/test_int.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtls/misc/measure_voltage_calibrator.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtus/cb_strings.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtus/STSupport.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtus/evConfArrays.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtus/ResetKey.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtus/ret_data_merge.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtus/system_configs.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtus/FailInfoDatabase.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtus/BoardAllocator.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtus/VirtualSegmentAllocator.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/rtus/tc_drivers/tc_driver_comm.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \
	-I/vobs/ltx_drivers/include \

$(LOCAL_DEST)/rtus/tc_drivers/tc_driver_gtom.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3_TESTSCAPE) \
	-I/vobs/ltx_drivers/include \

$(LOCAL_DEST)/4gl/object_load/UTLResource_Stage3.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/object_load/EVResource.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/object_load/UTLResource_EXEC.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/init/tester_struct.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/base/expr/func_table.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/oint/hwoint/MasterCellList.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/oint/hwoint/hwoint.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/oint/hwoint/MasterCellList_TRIL.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/mid/TAMidParam_VPtrKludge.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/lookup/Lookup.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/device/PT_vptr_kludge.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/suspend_state/PinState.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/symtab/TestProg_Stage3.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/NewFlow/NewFlowWalk.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/NewFlow/NewFlow_Stage3.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/Attributes/TS_Attr.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/Attributes/Vx6_Attr.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/Attributes/Vx6_AttrTable.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/constraint/PinTypeConstraint.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/PatSetup/PatSetup_Stage3.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/MSD/EVO_Msd_Stage3.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/GDT/EVO_GDT.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/GDT/GDT_Instrument.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/GDT/EVO_GDT_USER.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/GDT/GDT_Example.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/TranslationTable/WFDescription.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/TIPattern/TIPattern_Stage3.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/TIPattern/PatternLV_TS_Compile.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/TIPattern/PatternLV_Compile.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/TIPattern/PatternLV_Support.o: CPPDEFS := $(CPPDEFS) 
$(LOCAL_DEST)/4gl/class/TIPattern/PatternLV_Support.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/TIPattern/PatternLV_Loader.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/TIPattern/PatternLV_RunTimeSupport.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/TIPattern/PatternLV_VPtrKludge.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/TIPattern/Vx6_PatternLV.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/TIPattern/Vx6_Xn_PatternLV.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/TIPattern/SignalHeader.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/TIPattern/PatternFileInterfaces.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/TIPattern/BaseSignalHeaderRec_VPtrKludge.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/PatternWorkSpace/WSFileInterfaces.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/pat_support/MemoryPageDescriptor.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/pat_support/MemoryDescriptor.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/pat_support/MemoryBitMapFile.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/pat_support/MemoryBitMap.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/pat_support/PatternGroupFileInt.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/pat_support/WFTid_Stage3.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/pat_support/Segments_Stage3.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/pat_support/DNT_CellTransition.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/pat_support/EVP_IdLookup.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/pat_support/EVP_GCellId.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/pat_support/EVP_AliasGroupId.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/pat_support/EVP_IdGWID.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/pat_support/EVP_PatternIdObjects.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/pat_support/EVP_IdGroup.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/pat_support/neu_Redundancy.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/pat_support/EVP_VectorID.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/pat_support/PatternDebug_Stage3.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/pat_support/MSTriggers.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/pat_support/CCTSupport.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/pat_support/PWTBase_Stage3.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/hardware/HardwareControl.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/hardware/HardwareTester.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/hardware/HardwareRtls.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/hardware/EVO_AnalogNState.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/hardware/HWT_Support.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/hardware/HardwareGlobals.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/hardware/HWT_vptr_kludge.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/hardware/HardwareUtil.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/plot/Plot_Stage3.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/Waveform/WFUtility.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/search/EVO_Search_TRIL.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/test/Test_Stage3.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/test/Test_Stage3_vtl.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/ETest/EVO_ETest_Stage3.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/CTest/EVO_CTest_Stage3.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/CTest/EVCT_Section_Stage3.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/wf_capture/WFCapture.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/wf_capture/WFC_ResponseLog.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/wf_capture/WFC_Translate.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/wf_capture/WFC_Util.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/wf_capture/WFC_Execute.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/wf_capture/WFC_Simulate.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/wf_capture/WFC_ScopeLog.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/calibration/Calibration.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/SyncReference/EVO_SyncReference_Stage3.o: CPPINCS \
	:= \
	$(CPPINCS3N9) \
	-I/vobs/ltx_drivers/include \

$(LOCAL_DEST)/4gl/class/generic_access/BlockServant.o: CPPINCS \
	:= \
	$(CPPINCS) \

$(LOCAL_DEST)/4gl/class/generic_access/TestProgBlock.o: CPPINCS \
	:= \
	$(CPPINCS) \
	-I/vobs/vendor/json \

$(LOCAL_DEST)/4gl/class/generic_access/GenericAccessCap.o: CPPINCS \
	:= \
	$(CPPINCS) \
	-I/vobs/vendor/json \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/src/4gl/class/pat_support \

$(LOCAL_DEST)/4gl/class/hsio_support/HSIO_TriggerSupport.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/hsio_support/HSIO_SendWaveform.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/hsio_support/HSIO_CaptureWaveform.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/hsio_support/HSIO_Waveform.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/hsio_support/HSIO_SendSequence.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/hsio_support/HSIO_CaptureSequence.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/hsio_support/HSIO_Sequence.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/hsio_support/HSIO_MemoryManager.o: CPPINCS \
	:= \
	$(CPPINCS3N6) \

$(LOCAL_DEST)/4gl/class/MicroFlow/MicroFlow_stage3.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTLBurstSupport.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTLPatSetupSupport.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTLSyncReferenceSupport.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/UTLObjects/UTLSystemSupport.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/run_time/RunTimeData_Stage3.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/trigger/rtls_id/rtls_id.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/trigger/datalog/ev_func_dlog.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/trigger/datalog/EV_TestBlock.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/trigger/datalog/EV_TestColDlog.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/trigger/datalog/EV_DlogProgInfo.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/trigger/datalog/EV_TextDlog.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/etic/EVe_Sites.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/etic/MinorId.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tpa_lib/common/TPA_ChangeFlag.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tpa_lib/common/server_vector.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tpa_lib/common/ErrorPacket.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tpa_lib/common/fifo.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tpa_lib/common/tpa_init.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tpa_lib/common/packet.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tpa_lib/common/sig_sleep.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tpa_lib/common/micro_packet.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tpa_lib/common/ev_TM_dsp.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tpa_lib/common/ev_hfm_support.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tpa_lib/common/evIterator.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tpa_lib/focus_cal/ev_bft_VX4.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tpa_lib/focus_cal/ev_bft_array.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tpa_lib/rpc/evFStream.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tpa_lib/rpc/evStreamPacket.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tpa_lib/rpc/cxt_set.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tpa_lib/rpc/cxt_init.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tpa_lib/rpc/tpa_echo.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tpa_lib/rpc/cxt_del.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tpa_lib/rpc/tpa_quit.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tpa_lib/vx6/memDiagTpaPort.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/external_interface/primitives/DS_testers/epif_primitives/epif_primitives.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/external_interface/primitives/DS_testers/glbif_microp/glbif_microp.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/external_interface/primitives/DS_testers/glbif_primitives/glbif_primitives.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/external_interface/primitives/DS_testers/glbif_primitives/glbif_command.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/external_interface/primitives/all_testers/gpib/gpib.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3) \
	-I$(GPIB_DIR) \

$(LOCAL_DEST)/external_interface/primitives/all_testers/gpib/gpib_sbus.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3) \
	-I$(GPIB_DIR) \
	-I/vobs/ltx_drivers/ltxgpib \
	-I/vobs/ltx_libs/genutil \
	-I$(GPIB_DIR) \

$(LOCAL_DEST)/external_interface/primitives/all_testers/gpib/gpib_glbif.o: CPPINCS \
	:= \
	$(CPPINCS_STAGE3) \
	-I$(GPIB_DIR) \

$(LOCAL_DEST)/external_interface/primitives/DS_testers/epif_timer/epif_timer.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tms/tms/base/DLList.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/4gl/class/pat_support/EVP_PSELId.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tms/tms/base/TMSPacket.o: CPPDEFS := $(CPPDEFS) -DTMS_ALL
$(LOCAL_DEST)/tms/tms/base/TMSPacket.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tms/tms/base/TMSSocket.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tms/tms/base/TMSFunctionPackets.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tms/tms/base/TMSTransport.o: CPPDEFS := $(CPPDEFS) -DTMS_ALL
$(LOCAL_DEST)/tms/tms/base/TMSTransport.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/tms/tms/base/TMSsim.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/ltxzip/ltxzip_obj.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/ltxzip/lzss.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \

$(LOCAL_DEST)/hw_primitives/tpa_primitives/reg_check.o: CPPINCS \
	:= \
	$(CPPINCS3N0) \


$(LOCAL_DEST)/4gl/base/expr/yy_expr_lexer.o: CPPINCS \
	:= \
	-I/vobs/vendor/Yacc++/Version2.4/linux/ltx/inc.lnx \
	-I/vobs/vendor/XmHTML/include \
	$(CPPINCS) \
	-I/vobs/src/include/DNT \
	-I/vobs/src/phase_exec_lib/4gl/base/expr \
	-I/vobs/ltx_ui \

$(LOCAL_DEST)/4gl/base/expr/yy_expr_parser.o: CPPINCS \
	:= \
	-I/vobs/vendor/Yacc++/Version2.4/linux/ltx/inc.lnx \
	-I/vobs/vendor/XmHTML/include \
	$(CPPINCS) \
	-I/vobs/src/include/DNT \
	-I/vobs/src/phase_exec_lib/4gl/base/expr \
	-I/vobs/ltx_ui \

# UIPC support for BaseSymbol events - CHAR. Also see ev_com and ev_lib Makefiles.
UIPC_INCLUDE_PATHS := -I/vobs/objects/uipc/client_lib -I/vobs/objects/uipc/envision/include
$(LOCAL_DEST)/4gl/class/test/Test.o: CPPINCS += $(UIPC_INCLUDE_PATHS)
$(LOCAL_DEST)/4gl/class/symtab/symtab.o: CPPINCS += $(UIPC_INCLUDE_PATHS)
$(LOCAL_DEST)/4gl/base/expr/Expr.o: CPPINCS += $(UIPC_INCLUDE_PATHS)
$(LOCAL_DEST)/4gl/class/axis/Axis.o: CPPINCS += $(UIPC_INCLUDE_PATHS)
$(LOCAL_DEST)/4gl/class/axis/EVO_ExprVariance.o: CPPINCS += $(UIPC_INCLUDE_PATHS)
$(LOCAL_DEST)/4gl/class/levels/Levels.o: CPPINCS += $(UIPC_INCLUDE_PATHS)
$(LOCAL_DEST)/4gl/class/spec/EVO_Spec.o: CPPINCS += $(UIPC_INCLUDE_PATHS)
$(LOCAL_DEST)/4gl/class/spec/EVO_Parameter.o: CPPINCS += $(UIPC_INCLUDE_PATHS)
$(LOCAL_DEST)/4gl/class/NewFlow/NewFlow.o: CPPINCS += $(UIPC_INCLUDE_PATHS)
$(LOCAL_DEST)/4gl/class/NewFlow/FlowNode.o: CPPINCS += $(UIPC_INCLUDE_PATHS)
$(LOCAL_DEST)/4gl/class/NewFlow/SubFlow.o: CPPINCS += $(UIPC_INCLUDE_PATHS)
$(LOCAL_DEST)/4gl/class/Bin/BinMap.o: CPPINCS += $(UIPC_INCLUDE_PATHS)
$(LOCAL_DEST)/4gl/class/Bin/Bin.o: CPPINCS += $(UIPC_INCLUDE_PATHS)

$(LOCAL_DEST)/4gl/class/symtab/TestProg.o: CPPINCS += -I/vobs/source/plugins/include
$(LOCAL_DEST)/exec/ghost/Ghost.o: CPPINCS += -I/vobs/src -I/vobs/ui
$(LOCAL_DEST)/exec/ghost/exec_datalog.o: CPPINCS += -I/vobs/src -I/vobs/ui
