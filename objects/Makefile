include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	$(wildcard object_access/*/*.cpp) \
	application_library/UTL_ApplicationLibrary.cpp \
	data_analysis/DAServerMessages.cpp \
	data_analysis/DASyntaxMode.cpp \
	parallel_search/UTL_ParSearch.cpp \
	datalog/DatalogAttribute.cpp \
	datalog/DatalogData.cpp \
	datalog/DatalogManager.cpp \
	datalog/DatalogLimitPair.cpp \
	datalog/DatalogMethod.cpp \
	datalog/StdfServer.cpp \
	datalog/ritdb/RITdbSQLWriter.cpp \
	datalog/ritdb/RITdbMQTTWriter.cpp \
	datalog/ritdb/RITdbRows.cpp \
	datalog/ritdb/WriterBase.cpp \
	device/UnisonConfigGen.cpp \
	diag_support/DiagAdapterBoardGen.cpp \
	diag_support/UDIAGS_ControlLayer.cpp \
	diag_support/UDSTask.cpp \
	diag_support/UTL_UDSParser.cpp \
	fixture_cal_support/UTLFixtureCalSupport.cpp \
	method_interface/MethodInterface.cpp \
	method_interface/SaveException.cpp \
	method_interface/SureTestFamily.cpp \
	method_interface/TMFamily.cpp \
	method_interface/evUserCallBreakpointHook.cpp \
	models/UTLCreateSignalResMap.cpp \
	models/UTLModelInterface.cpp \
	models/UTLPinType.cpp \
	models/vm_model_objects/UTL_PatBurst.cpp \
	models/model_objects/UTL_UserFunctionContextSetup.cpp \
	pat_setup/UTL_TimingResolver.cpp \
	pat_setup/UTL_BurstLoader.cpp \
	pat_setup/PWTResolver.cpp \
	test_interface_support/CallbackFunction.cpp \
	test_interface_support/Profiler.cpp \
	test_interface_support/RestoreActiveSites.cpp \
	$(wildcard unit_test_utils/*.cpp) \
	common/RunTimeMutex.cpp 

CPPDEFS := \
	-DPHASE_EXEC_LIB \
	-DLEGACY_BOOLEAN \
	-DENABLE_DEBUG \

CPPINCS := \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/support_lib/phx_digital \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/source/plugins/include \
	-I/vobs/source/plugins/include/dev \
	-I/vobs/source/third_party/SQLiteCpp/include \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/lc-comp \
	-I/vobs/release/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core \
	-I/vobs/idrivers \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/diags \
	-I/vobs/objects \
	-I/vobs/source \
	-I/vobs/src \
	-I/vobs/vars \
	-I/vobs/releases/include \
	-I/usr/include/libxml2 \
	-isystem $(BOOST_DIR)/include \
	-isystem $(PAHO_C_DIR)/include \
	-isystem $(PAHO_CPP_DIR)/include \
	-isystem /usr/include/qt5 \
	-I/vobs/ima/system/src/SubflowSync \
	-I/vobs/release/include/subflowsync_client/idl \

TARGET := objects

# LIBPATHS += \
#         -L$(QT_DIR)/lib -Wl,-R$(QT_DIR)/lib

LIBS := \
	-lQt5Core \
	-lQt5Xml \
	-lltxc_sqlitecpp \
	-Bsymbolic \
	$(PAHO_C_DIR)/$(LIB)/libpaho-mqtt3a-static.a \
	$(PAHO_CPP_DIR)/$(LIB)/libpaho-mqttpp3.a \
	-Wl,--exclude-libs,libpaho-mqttpp3.a:libpaho-mqtt3a-static.a \
	$(LICENSING_LIBRARY_ARGS)

WOPTIONS := -Wno-sign-compare -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
