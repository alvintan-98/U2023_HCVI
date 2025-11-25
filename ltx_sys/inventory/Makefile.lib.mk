include  /vobs/lc-comp/cosmos/environment/make/base.mk

CPPDEFS := \
	-DLINUX_TARGET \
	-DUN_INV \

CPPFLAGS += \
	-pthread \
	-fno-builtin \
	-fpermissive \
	-fmessage-length=0 \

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
	-I/vobs/lc-comp/core/ \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/csg_build/3rd_party/national_instruments/gpib/2.5.1/linux/include \
	-isystem $(BOOST_DIR)/include/ \
	-I$(GPIB_DIR) \

TARGET := inventory

CPPSOURCES := \
	inv_conf_bdb.cpp \
	inv_conf_iudb.cpp \
	inv_conf_rules_binary_lex.cpp \
	inv_conf_rules_library.cpp \
	inv_configurator.cpp \
	inv_conf_util_range.cpp \
	inv_conf_util_iu_data.cpp \
	inv_conf_util_config_board.cpp \
	inv_gpib.cpp \
	inv_iu_database.cpp \
	inv_uth_def_database.cpp \
	inv_iu_database.cpp \
	inv_uth_def_database.cpp \
	inv_chan_set.cpp \
	inv_generic_list.cpp \
	inv_hash.cpp \
	inv_top_manager.cpp \
	inv_bif_funct.cpp \
	inv_baseline_rtns.cpp \
	inv_directed_cal.cpp \
	inv_conf_rules.tab.cpp \
	inv_pseudo_crates.cpp \
	inv_extm_crates.cpp \
	inv_name_filter_db.cpp \
	inv_fusion_classes.cpp \

LIBS += -lTesterBus -lGpibWrapper -lusb-1.0

WOPTIONS := -Wno-sign-compare -Wno-unknown-pragmas -Wno-unused-variable -Wno-unused-but-set-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include  /vobs/lc-comp/cosmos/environment/make/library.mk
