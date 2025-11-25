include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET 		:= launcher
BIN_DEST := $(ARCH_DEST)/com

CPPSOURCES := \
	launcher.cpp \

CPPINCS	:= \
	-I. \
	-I/vobs/release/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I.. \
	-I/vobs/lc-comp/core/testerbus \
	-I./include \
	-I./linux \
	-I/vobs/lc-comp/cosmos/cap/area \
	-I/vobs/lc-comp/cosmos \
	-I/usr/include/libxml2 \
	-I/vobs/sys \
	-I/vobs/sys/tpra \
	-I/vobs/src \
	-isystem $(BOOST_DIR)/include \

CPPFLAGS += \
	-pthread \

CPPFLAGS += \
	-fno-builtin \
	-fpermissive \
	-fmessage-length=0 \

CPPDEFS := \
	-DLINUX_TARGET \

LIBPATHS += \
	-L/vobs/release/$(ARCH_NAME)/$(LIB)/ \
	-L$(ARCH_DEST)/$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../$(LIB) \
	-L/usr/X11R6/lib \
	-L../../evxa/linux/ \
	-Llinux/bin/evxa \


# all .o files are added to workaround link issues of -lltx_com by Colm
LIBS := \
	/vobs/src/phase_ltx_com/$(LOCAL_DEST)/primitives/dll_method/CompileUnderSystem.o \
	/vobs/src/phase_ltx_com/$(LOCAL_DEST)/primitives/dll_method/Source_Selection.o \
	/vobs/src/phase_ltx_com/$(LOCAL_DEST)/primitives/EV_Buf.o \
	/vobs/src/phase_ltx_com/$(LOCAL_DEST)/primitives/EV_String.o \
	/vobs/src/phase_ltx_com/$(LOCAL_DEST)/primitives/filestuff.o \
	/vobs/src/phase_ltx_com/$(LOCAL_DEST)/primitives/StrForFormat.o \
	-lltx_mtp_sun \
   	-lxclasslib \
	-lclasslib \
	-lltx_util \
	-lstgcore_uxi \
	-lstgcore_uipc \
	-lpthread \
	-lXm \
	-lXmu \
	-lXt \
	-lXext \
	-lX11 \
	-lXpm \
	-levxa \
	-lTesterBus \
	-lCap \
	-lCosmLib \
	-lsys \
	-lxml2 \
	-lstgcore_tpra \
	-lboost_unison_filesystem \
	-lstgcore_browser_support \
	-lstgcore_comm_utils \

COPY_SOURCES := $(filter-out DMD_% EX_% LX_% MX_% PAX_%, $(wildcard *_sim/*/*))
COPY_DEST    := $(TARGET_DEST)/common/default_sims

CELLID_SRC := \
		TestCellIdentity.xml \

CELLID_DIR := $(ARCH_DEST)/SiteConfig/sys
CELLID_XML := $(CELLID_SRC:%=$(CELLID_DIR)/%)

prebuild:: $(TARGET_DEST)/common/scripts/copy_sim $(ARCH_DEST)/default_sims

postbuild:: $(CELLID_XML) 

$(TARGET_DEST)/common/scripts/copy_sim : copy_sim 
	$(copy-file)

$(ARCH_DEST)/default_sims:
	$(LN) -s -f ../common/$(@F) $@


$(CELLID_DIR)/%: %
	$(copy-file)

clean::
	$(RM) -rf $(CELLID_XML) $(TARGET_DEST)/common/scripts/copy_sim

WOPTIONS := -Wno-sign-compare -Wno-unused-variable -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
include /vobs/lc-comp/cosmos/environment/make/copy.mk
