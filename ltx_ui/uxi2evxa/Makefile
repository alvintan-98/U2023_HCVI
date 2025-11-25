include /vobs/lc-comp/cosmos/environment/make/base.mk
IDLSOURCES := ProgramEvents.idl ProgramEventsData.idl
include /vobs/lc-comp/cosmos/environment/make/idl.mk

-include /vobs/build/packages/stgcore_uxi_idl.mk
-include /vobs/build/packages/stgcore_comm_utils.mk
-include /vobs/build/packages/stgcore_tpra.mk
-include /vobs/build/packages/stgcore_crash_handler.mk
-include /vobs/build/packages/stgcore_restart_tester.mk

TARGET := uxi2evxa
BIN_DEST := $(LOCAL_DEST)/bin

CPPDEFS := -DUNISON_RELEASE=1909 
MALLOC_LIBS :=   

CPPSOURCES := $(wildcard *.cpp)

CPPINCS := \
	-I/vobs/release/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp \
	-I/vobs/ui \
	-I/vobs/src/include \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	$(stgcore_uxi_idl_CXXFLAGS) \
	$(stgcore_tpra_CXXFLAGS) \
	$(stgcore_comm_utils_CXXFLAGS) \
	$(stgcore_crash_handler_CXXFLAGS) \
	$(stgcore_restart_tester_CXXFLAGS) \
	-isystem $(BOOST_DIR)/include

WOPTIONS += -Wall

LOCAL_BOOST_DIR := /user/tools/LINUX/Development/boost/v$(BOOST_VERSION)/$(KERNEL_RELEASE)/gcc-$(GCC_VERSION)
LIBPATHS := \
	-L$(LOCAL_BOOST_DIR)/$(LIB)/static \
	-L$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath-link=$(ARCH_NAME)/$(LIB)

LIBS := \
	-Wl,-Bstatic \
	-lubi \
	-levxa \
	-levxaSingle \
	-lltx_mtp_sun \
	-lclasslib \
	-lltx_util \
	-lCap \
	-lCosmLib \
	-Wl,-Bdynamic \
	$(stgcore_uxi_idl_LDFLAGS) \
	$(stgcore_comm_utils_LDFLAGS) \
	$(stgcore_tpra_LDFLAGS) \
	$(stgcore_crash_handler_LDFLAGS) \
	$(stgcore_restart_tester_LDFLAGS) \
	/vobs/release/x86_64_linux_3.10.0/lib64/vendor/libboost_unison_filesystem.a \
	-lnsl \
	-lxml2 \


include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
