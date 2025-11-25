include /vobs/lc-comp/cosmos/environment/make/base.mk

CXXSOURCES := \
	identifyLibLtxCom.cxx \
	4gl/customer_interface/AOAErrConversion.cxx \
	4gl/envdebug/ENVDebugOptionData.cxx \
	4gl/primitives/char_list.cxx \
	ltxzip/crc.cxx \
	mtplib/mtp_find_file.cxx \
	primitives/EV_Buf.cxx \
	primitives/EV_NS.cxx \
	primitives/EV_String.cxx \
	primitives/EV_TesterName.cxx \
	primitives/EV_Trie.cxx \
	primitives/ErrorMgmt.cxx \
	primitives/Indent.cxx \
	primitives/KeywordTranslator.cxx \
	primitives/MakefileModification.cxx \
	primitives/MarkErrorLine.cxx \
	primitives/MethodToBeCompiled.cxx \
	primitives/Profiler/AutomateProfiler.cxx \
	primitives/Profiler/Etic_Region_Info.cxx \
	primitives/Profiler/Event_List.cxx \
	primitives/Profiler/Expr_Region_Info.cxx \
	primitives/Profiler/Function_Level.cxx \
	primitives/Profiler/Function_List.cxx \
	primitives/Profiler/PCtrlSkeleton.cxx \
	primitives/Profiler/ProfilerControl.cxx \
	primitives/Profiler/ProfilerNested.cxx \
	primitives/Profiler/ProfilerSetup.cxx \
	primitives/Profiler/ProfilerSummary.cxx \
	primitives/Profiler/ProfilerTimer.cxx \
	primitives/Profiler/PUTMeasurements.cxx \
	primitives/Profiler/PUTSpecifications.cxx \
	primitives/Profiler/RT_List.cxx \
	primitives/Profiler/RT_Timer.cxx \
	primitives/Profiler/Region_Info.cxx \
	primitives/Profiler/Region_Timer.cxx \
	primitives/Profiler/Symbol_Region_Info.cxx \
	primitives/ScatterStore.cxx \
	primitives/StrForFormat.cxx \
	primitives/TargetName.cxx \
	primitives/TargetRoot.cxx \
	primitives/UTLErrorHandlerSA.cxx \
	primitives/VMEBridge.cxx \
	primitives/VirtNamePool.cxx \
	primitives/dll_method/CompileUnderSystem.cxx \
	primitives/dll_method/Source_Selection.cxx \
	primitives/dll_method/evx_arch_name.cxx \
	primitives/dll_method/makefile_creation.cxx \
	primitives/enum_names.cxx \
	primitives/ev_error.cxx \
	primitives/ev_get_file_list.cxx \
	primitives/ev_mktemp.cxx \
	primitives/ev_str_expr.cxx \
	primitives/feng.cxx \
	primitives/filestuff.cxx \
	primitives/find_file.cxx \
	primitives/gettime.cxx \
	primitives/nearly_equal.cxx \
	primitives/newString.cxx \
	primitives/onekey.cxx \
	primitives/pointer_base.cxx \
	primitives/round.cxx \
	primitives/thread_name.cxx \
	primitives/tr_strncpy.cxx \
	rtm/sw_test_var.cxx \
	4gl/class/dll_method/DLLApplication.cxx

CPPSOURCES := \
	primitives/AppLibBuilder.cpp

CPPDEFS := \
	-DENABLE_DEBUG \
	-Di686 \
	-DLINUX \
	-DPHASE_LTX_COM \
	-DSTAND_ALONE \

CPPINCS := \
	-I. \
	-I/vobs \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/vendor/Yacc++/Version2.4/linux/ltx/inc.lnx \
	-I/usr/include/libxml2 \
	-I$(LIBCPUID_DIR)/include/libcpuid \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/sys \
	-I/vobs/src \
	-I/vobs/sys/include \
	-isystem $(BOOST_DIR)/include


LIBS := \
	-lCosmLib \
	-lsys \
	-lstgcore_fileapi \
	-ldl \
	-lxml2 \
	$(LIBCPUID_DIR)/lib/libcpuid.a \
	-lboost_unison_filesystem \


TARGET := ltx_com
AROBJECTS := $(wildcard $(LIBCPUID_DIR)/lib/objects/*.o)

WOPTIONS := -Wno-sign-compare -Wno-switch -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/envision.mk

$(LOCAL_DEST)/4gl/class/dll_method/DLLApplication.o: CPPDEFS += -DGCC_PATH=$(GCC_PATH) -DCXX_STD_VERSION=$(CXX_STD_VERSION) -DOPTIMIZATION_LEVEL=$(OPTIMIZATION_LEVEL) -DOPTIMIZATION_ARCH=$(OPTIMIZATION_ARCH)