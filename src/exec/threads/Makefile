include /vobs/lc-comp/cosmos/environment/make/base.mk
CSOURCES :=
CPPSOURCES := \
    GetLibraryRevision.cpp \

CXXSOURCES := \
	check_lockfile.cxx \
	init_thread.cxx \
	main_thread.cxx \
	exec_thread.cxx \
	start_threads.cxx \
	terminate_process.cxx \
	thread_logs.cxx \
	partial_powerup_thread.cxx \
	ProfilerThread.cxx \
	dlog_thread.cxx \

CPPDEFS := \
	-DLINUX \
	-DENABLE_DEBUG \
	-DTRIL \
	-DLINUX_TARGET \
	-DENVISION \
	-DENVISION_TC \
	-DPHASE_EXEC_TOOLS \
	-Di686 \
	-DFORCE \
	-DUNIFIED_BUILD \
	-D_POSIX_C_SOURCE=199506L \
	-D__EXTENSIONS__ \
	-DNARROWPROTO \
	-DXTFUNCPROTO \
	-DC_PLUSPLUS \

CPPFLAGS += \
	-fnon-call-exceptions \
	-fmessage-length=0 \

CPPFLAGS += \
	-fPIC \
	-pthread \
	
CPPINCS := \
	-I. \
	-I/vobs/idrivers \
	-I/vobs/src/include \
	-I/vobs/src/include/DNT \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/release/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/ui \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-I/usr/X11R6/include \

LIBS := \
	-lCosmLib \
	-lhss \

TARGET := evtc_thread

WOPTIONS := -Wno-switch -Wno-unknown-pragmas -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

