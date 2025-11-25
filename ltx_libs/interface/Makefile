include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	StatusArea.cpp \
	button.cpp \
	button_group.cpp \
	dialog_defn.cpp \
	fake_makeOptionEntries.cpp \
	fake_makeSubPanel.cpp \
	field.cpp \
	field_value.cpp \
	group_defn.cpp \
	help_obj.cpp \
	indentation.cpp \
	interface.cpp \
	linked_list.cpp \
	menu_defn.cpp \
	menubar_defn.cpp \
	multi_panel.cpp \
	object.cpp \
	option.cpp \
	options_defn.cpp \
	panel_area.cpp \
	panel_defn.cpp \
	panel_entry.cpp \
	popup.cpp \
	popup_defn.cpp \
	special_option.cpp \
	special_panel.cpp \

CPPDEFS := \
	-DLINUX_TARGET \

CPPINCS := \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \

CPPFLAGS += \
	-fno-builtin \
	-fmessage-length=0 \

TARGET := interface

WOPTIONS := -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

