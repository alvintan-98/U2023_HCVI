include /vobs/lc-comp/cosmos/environment/make/base.mk

CGEM_BASE := /vobs/lc-comp/csg_core/cgem
UT_NAME := FADemoTest.ut

# SERIALTEST_PHASE := YES

CPPSOURCES := \
    fademo.cpp \
    FAdemoFixture.cpp \
    FAdemoSendRecv.cpp \
    ErrorCallback.cpp \
    FAdemoAlarmReport.cpp \
    FAdemoEventReport.cpp \
    GemCallback.cpp \
    GemStateNotification.cpp \
    $(CGEM_BASE)/fademo/SECSHelper2.cpp \
    $(CGEM_BASE)/common/EquipInfo.cpp \
    $(CGEM_BASE)/common/DefMsg.cpp \
    $(CGEM_BASE)/common/HostApp.cpp \
    $(CGEM_BASE)/common/HostCfg.cpp \
    $(CGEM_BASE)/common/HostCfgItem.cpp \
    $(CGEM_BASE)/common/HostCntl.cpp \
    $(CGEM_BASE)/common/HostDrvMgr.cpp \
    $(CGEM_BASE)/common/Logger.cpp \
    $(CGEM_BASE)/common/MsgParam.cpp \
    $(CGEM_BASE)/common/SysCfgItem.cpp \
    $(CGEM_BASE)/common/SMLCfg.cpp \
    $(CGEM_BASE)/common/SMLCfgItem.cpp \
    $(CGEM_BASE)/common/strMisc.cpp \
    $(CGEM_BASE)/common/Threads.cpp \
#    $(CGEM_BASE)/secsapi/SMLMsg.cpp \
#    $(CGEM_BASE)/secsapi/secsapi.cpp \


CPPINCS := \
	-I/vobs/releases \
	-I../. \
	-I../../common \
	-I../../hsmslib \
	-I../../secsapi \
        -I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_libs \
        -isystem $(BOOST_DIR)/include \
	-isystem /usr/include/libxml2 \

LIBPATHS += \
        -L$(BOOST_DIR)/$(LIB) \
	-L/vobs/release/$(ARCH_NAME)/lib64 -Wl,-rpath=/vobs/release/$(ARCH_NAME)/lib64

LIBS := \
	-lCosmLib \
	-levxa \
	-lstgcore_uxi \
	-lstgcore_uipc \
	-lstgcore_tpra \
	-lstgcore_comm_utils \
	-lsecsapi \
	-lhsms \
	-lxml2 \
        -lboost_unison_filesystem \
        -lboost_unison_program_options \
	-lstgcore_uxi \
	-lstgcore_uipc \

COPY_SOURCES := /vobs/lc-comp/csg_core/cgem/hcfg/hostcfg.xml  /vobs/lc-comp/csg_core/cgem/hcfg/smlmsg.xml BinChecker BinCheckerBadLoad BinCheckerNoLoad BinCheckerRunTimeError

COPY_DEST := ./$(ARCH_NAME)_$(BUILD_BITS)

$(LOCAL_DEST)/BinChecker:
	cp -r $(LOCAL_DEST)/../BinChecker/ $(LOCAL_DEST)/BinChecker/

$(LOCAL_DEST)/BinCheckerBadLoad:
	cp -r $(LOCAL_DEST)/../BinCheckerBadLoad $(LOCAL_DEST)/BinCheckerBadLoad/

$(LOCAL_DEST)/BinCheckerNoLoad:
	cp -r $(LOCAL_DEST)/../BinCheckerNoLoad $(LOCAL_DEST)/BinCheckerNoLoad/

$(LOCAL_DEST)/BinCheckerRunTimeError:
	cp -r $(LOCAL_DEST)/../BinCheckerRunTimeError $(LOCAL_DEST)/BinCheckerRunTimeError/

$(LOCAL_DEST)/BinChecker/Libraries/AppsLib/$(ARCH_NAME)/lib%AppLib.un.so: $(LOCAL_DEST)/BinChecker
	$(RM) -f $@
	$(ARCH_DEST)/bin/MethodCompiler -f $(LOCAL_DEST)/BinChecker/Program/BinChecker.una

$(LOCAL_DEST)/BinCheckerBadLoad/Libraries/AppsLib/$(ARCH_NAME)/lib%AppLib.un.so: $(LOCAL_DEST)/BinCheckerBadLoad
	$(RM) -f $@
	$(ARCH_DEST)/bin/MethodCompiler -f $(LOCAL_DEST)/BinCheckerBadLoad/Program/BinCheckerBadLoad.una

$(LOCAL_DEST)/BinCheckerRunTimeError/Libraries/AppsLib/$(ARCH_NAME)/lib%AppLib.un.so: $(LOCAL_DEST)/BinCheckerRunTimeError
	$(RM) -f $@
	$(ARCH_DEST)/bin/MethodCompiler -f $(LOCAL_DEST)/BinCheckerRunTimeError/Program/BinCheckerRunTimeError.una


include /vobs/lc-comp/cosmos/environment/make/copy.mk
include /vobs/lc-comp/cosmos/environment/make/unittest.mk

buildtest:: \
            $(LOCAL_DEST)/BinChecker/Libraries/AppsLib/$(ARCH_NAME)/libBinCheckerAppLib.un.so \
            $(LOCAL_DEST)/BinCheckerBadLoad/Libraries/AppsLib/$(ARCH_NAME)/libBinCheckerAppLib.un.so \
            $(LOCAL_DEST)/BinCheckerRunTimeError/Libraries/AppsLib/$(ARCH_NAME)/libBinCheckerAppLib.un.so

