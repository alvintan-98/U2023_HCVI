include  /vobs/lc-comp/cosmos/environment/make/base.mk

CSOURCES := \
	pwrup_tkns.blt.c \

CPPSOURCES := \
	bd_utils.cpp \
	proc_cmdf.cpp \
	proc_libs.cpp \
	proc_env_lib.cpp  \
	proc_pwrup.cpp \
	proc_pwrup_args.cpp \
	proc_pwrup_config.cpp \
	proc_pwrup_init.cpp \
	proc_ta_rtns.cpp \
	tester_board_database.cpp \
	tm_dpro_support.cpp \
	tm_load_config.cpp \
	tm_loadnames.cpp \
	tm_utils.cpp \
	update_pwrup_files.cpp \
	tad_pfx_list.cpp \
	proc_pwrup_tabs.cpp \
	pwrup_history.cpp \
	tad_init.cpp \

CPPDEFS := \
	-DLINUX_TARGET \

CPPINCS := \
	-I. \
	-I.. \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I/vobs/lc-comp/cosmos/ \
	-I/vobs/lc-comp/cosmos/cap/area \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core/ \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/sys/include \
	-isystem $(BOOST_DIR)/include/

CPPFLAGS += \
	-pthread \
	-fno-builtin \
	-fmessage-length=0 \
    -fnon-call-exceptions \

TARGET := pwrup

pwrup_tkns.blt.c: /vobs/ltx_sys/pwrup/make_blt_pwrup.ksh
	$< $@

TAD_INIT_SRC := /vobs/ltx_sys/nic/tad_init.cxx
TAD_INIT_OBJ := $(LOCAL_DEST)/tad_init.o

TAD_LIST_SRC := /vobs/ltx_sys/nic/tad_pfx_list.cxx
TAD_LIST_OBJ := $(LOCAL_DEST)/tad_pfx_list.o

COPY_DEST :=  $(ARCH_DEST)/sys
COPY_SOURCES := \
	user_product_list \
	user_calspec \

COPY_DEST_FILES := \
	$(COPY_DEST)/user_product_list \
	$(COPY_DEST)/user_calspec \

LIBS += -lTesterBus

WOPTIONS := -Wno-sign-compare -Wno-unknown-pragmas -Wno-unused-variable -Wno-unused-but-set-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/copy.mk

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk 

CPPOBJECTS += $(TAD_LIST_OBJ) $(TAD_INIT_OBJ)

prebuild:: pwrup_tkns.blt.c

INST_FILES := \
	user_product_list \
	user_calspec \

$(TAD_INIT_OBJ): $(TAD_INIT_SRC)
	$(MKDIR) -p $(dir $@)
	$(PRECXX) $(CXX) $(CPPFLAGS) -x c++ $(WOPTIONS) $(OPTIMIZATION_OPTIONS) $(CPPDEFS) -DEVTC $(CPPINCS) -I/vobs/ltx_ui/nic -fPIC -c -o $@ $<		

$(TAD_LIST_OBJ): $(TAD_LIST_SRC)
	$(MKDIR) -p $(dir $@)
	$(PRECXX) $(CXX) $(CPPFLAGS) $(WOPTIONS) $(OPTIMIZATION_OPTIONS) $(CPPDEFS) $(CPPINCS) -I/vobs/ltx_ui/nic -fPIC -c -o $@ $<		

clean::
	$(RM) -f $(LOCAL_DEST)/*.o
	$(RM) -f $(RELEASE_LIB_DEST)/lib$(TARGET).so
	$(RM) -f $(COPY_DEST)/user_calspec
	$(RM) -f $(COPY_DEST)/user_product_list
	$(RM) -f $(COPY_DEST)/../lib/lib$(TARGET).so
	$(RM) -f $(COPY_DEST)/../lib/lib$(AR_TARGET).a
	$(RM) -f pwrup_tkns.blt.c
	$(RM) -f pwrup_tkns.blt.h
