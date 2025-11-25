include /vobs/lc-comp/cosmos/environment/make/base.mk

CGEM_BASE := /vobs/lc-comp/csg_core/cgem

TARGET := fademo
BIN_DEST := $(TARGET_DEST)/sqa_tests/$(ARCH_NAME)/bin

CPPSOURCES := \
    fademoApp.cpp \
    fademoFrm.cpp \
    LogFiltersDlg.cpp \
    SMLSendRecvDlg.cpp \
    NewLotDlg.cpp \
    NoteAlarmReportWX.cpp \
    NoteEstabCommWX.cpp \
    NoteEventReportWX.cpp \
    NoteSendRecvWX.cpp \
    NoteTerminalMsgWX.cpp \
    NoteS9ErrorWX.cpp \
    NoteUpdateUIWX.cpp \
    SECSHelper2.cpp \
    WxCustomLogger.cpp \
    WxMsg.cpp \
    UserMsg.cpp \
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

CPPDEFS := \
        -DTRIL \
        -DENVISION  \
        -Di686 \
        -DFORCE \
        -DUNIFIED_BUILD  \
        -DNARROWPROTO \
        -DC_PLUSPLUS \
        -DXTFUNCPROTO \
        -DXTHREADS \
        -D_REENTRANT \
        -DXUSE_MTSAFE_API \
        -D__WXGTK__ \
        -DGTK_NO_CHECK_CASTS  \
        -D_FILE_OFFSET_BITS=64 \
        -D_LARGE_FILES \
        -D_LARGEFILE_SOURCE \


CPPINCS = \
        -I. \
        -I../common \
        -I../hsmslib \
        -I../secsapi \
        -isystem $(WX_DIR)/include/wx-2.8 \
        -isystem $(WX_DIR)/lib/wx/include/gtk2-ansi-release-2.8 \
        -isystem /usr/include/libxml2 \

LIBPATHS := \
        -L/vobs/compilers/gcc-4.1.2-test/$(LIB) \
        -L/vobs/compilers/gcc-4.1.2-test/lib/gcc-lib/i386-redhat-linux/4.1.2 \
        -L$(WX_LIBS_DIR) \
	-Wl,-rpath='$$ORIGIN'/../lib \
	-Wl,-rpath=$(TARGET_DEST)/sqa_tests/$(ARCH_NAME)/lib \
        -Wl,-rpath=$(WX_LIBS_DIR) \
        -Wl,-rpath=$(JEMALLOC_DIR)/lib \

LIBS := \
        -lsecsapi \
        -lhsms \
        -lxml2 \
        -lwx_gtk2_sheet-2.8 \
        -lwx_gtk2_propgrid-2.8 \
        -lwx_gtk2-2.8 \
        -lwx_gtk2_stc-2.8 \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

