include  /vobs/lc-comp/cosmos/environment/make/base.mk

CPPDEFS := \
	-DLINUX_TARGET \
	-DRULES_COMPILER \
	-D__EXTERN_C__	\

CPPFLAGS += \
	-pthread \
	-fno-builtin \
	-fpermissive \
	-fmessage-length=0 \
    -fnon-call-exceptions \
	-Wno-unused-function \

CPPINCS := \
	-I. \
	-I.. \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/src/include \
	-I/usr/X11R6/include \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/csg_build/3rd_party/national_instruments/gpib/2.5.1/linux/include \

RSOURCES := \
	inv_conf_rules.tab.cpp \
	inv_conf_rules_compiler.lex.cpp \
	inv_conf_rules_library.cpp \
		
ROFILES := $(RSOURCES:%.cpp=$(LOCAL_DEST)/ro/%.o)

CPPSOURCES := \
	name_filter_compiler.cpp \

WOPTIONS := -Wno-sign-compare -Wno-unknown-pragmas -Wno-unused-variable -Wno-maybe-uninitialized

OFILES := $(CSOURCES:%.cpp=$(LOCAL_DEST)/%.o)

NAME_FILTER_COMPILER_LOC := /vobs/ltx_sys/inventory/$(LOCAL_DEST)/name_filter_compiler
RULES_COMPILER_LOC := /vobs/release/$(ARCH_NAME)/com/rules_compiler
NAME_FILTER_BIN_LOC := /vobs/ltx_sys/inventory/$(LOCAL_DEST)/name_filter_bin
INVENTORY_RULES_LOC := /vobs/ltx_sys/inventory/$(LOCAL_DEST)/inventory.rules
UTH_DEFINITIONS_LOC := ltx_uth_definitions

DEST_BASE_DIR := $(ARCH_DEST)
DEST_SYS_DIR := $(DEST_BASE_DIR)/sys
DEST_COM_DIR := $(DEST_BASE_DIR)/com

RULES_COMPILER := $(DEST_COM_DIR)/rules_compiler
NAME_FILTER_COMPILER := $(DEST_COM_DIR)/name_filter_compiler
NAME_FILTER_BIN := $(DEST_SYS_DIR)/name_filter_bin
INVENTORY_RULES := $(DEST_SYS_DIR)/inventory.rules
UTH_DEFINITIONS := $(DEST_SYS_DIR)/ltx_uth_definitions

mytest:
	echo $(GCC_MAJOR_VERSION)

 
executable:: $(NAME_FILTER_COMPILER) $(RULES_COMPILER) $(NAME_FILTER_BIN) $(INVENTORY_RULES) $(UTH_DEFINITIONS)

$(RULES_COMPILER): $(RULES_COMPILER_LOC)
	$(copy-file)

$(NAME_FILTER_COMPILER): $(NAME_FILTER_COMPILER_LOC)
	$(copy-file)

$(NAME_FILTER_BIN): $(NAME_FILTER_BIN_LOC)
	$(copy-file)

$(INVENTORY_RULES): $(INVENTORY_RULES_LOC)
	$(copy-file)

$(UTH_DEFINITIONS): $(UTH_DEFINITIONS_LOC)
	$(copy-file)

$(RULES_COMPILER_LOC): $(ROFILES)
	$(RM) -f $@
	$(LD) $(LDFLAGS) -pthread -o $@ $(ROFILES) -L/vobs/release/$(ARCH_NAME)/$(LIB) -Wl,-rpath='$$ORIGIN'/../$(LIB) -lltx_util -ll
	$(CHMOD) 755 $@

$(NAME_FILTER_COMPILER_LOC): $(LOCAL_DEST)/name_filter_compiler.o
	$(RM) -f $@
	$(LD) $(LDFLAGS) -pthread -o $@ $<
	$(CHMOD) 755 $@

$(INVENTORY_RULES_LOC): $(RULES_COMPILER_LOC) all_configurator_rules
	$(RM) -f $@
	LD_LIBRARY_PATH=/vobs/release/$(ARCH_NAME)/$(LIB) \
	$(RULES_COMPILER_LOC) all_configurator_rules $@	

	
$(NAME_FILTER_BIN_LOC): $(NAME_FILTER_COMPILER_LOC) name_filter_list
	$(RM) -f $@
	$(NAME_FILTER_COMPILER_LOC) -a2b name_filter_list $@


$(LOCAL_DEST)/%.o: %.cpp
	$(MKDIR) -p $(LOCAL_DEST)
	$(PRECXX) $(CXX) $(CPPFLAGS) -c $(OPTIMIZATION_OPTIONS) $(WOPTIONS) $(CPPDEFS) $(CPPINCS) $< -o $@

$(LOCAL_DEST)/ro/%.o: %.cpp
	$(MKDIR) -p $(LOCAL_DEST)/ro
	$(PRECXX) $(CXX) $(CPPFLAGS) -c $(OPTIMIZATION_OPTIONS) $(WOPTIONS) $(CPPDEFS) $(CPPINCS) $< -o $@


clean::
	$(RM) -f $(ROFILES)
	$(RM) -f $(OFILES)
	$(RM) -f $(NAME_FILTER_BIN_LOC)
	$(RM) -f $(RULES_COMPILER_LOC)
	$(RM) -f $(NAME_FILTER_COMPILER_LOC)
	$(RM) -f $(INVENTORY_RULES_LOC)
	$(RM) -f $(NAME_FILTER_BIN)
	$(RM) -f $(RULES_COMPILER)
	$(RM) -f $(NAME_FILTER_COMPILER)
	$(RM) -f $(INVENTORY_RULES)
	$(RM) -f $(UTH_DEFINITIONS)

