include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET    :=
AR_TARGET := common_motif
# Overwrite LIB_DEST here so we don't copy it into the build
# Further, use ARCH_NAME instead of LOCAL_DEST as we need to copy the library into the right place
# in /vobs/release and the rules are set up to have it be based off LIB_DEST
LIB_DEST := $(ARCH_NAME)/$(LIB)

CPPSOURCES := \
	signal_handler.cpp \

CXXSOURCES := \
	/vobs/src/4gl/primitives/AliasMapDialog.cxx \
	/vobs/src/4gl/primitives/CacheTable.cxx \
	/vobs/src/4gl/primitives/DoubleClick.cxx \
	/vobs/src/4gl/primitives/Editorworks/Editorworks.cxx \
	/vobs/src/4gl/primitives/Editorworks/MotifEditorworks.cxx \
	/vobs/src/4gl/primitives/FormatCellDialog.cxx \
	/vobs/src/4gl/primitives/LTXSheetTestObject.cxx \
	/vobs/src/4gl/primitives/LTXTabTestObject.cxx \
	/vobs/src/4gl/primitives/Pickers.cxx \
	/vobs/src/4gl/primitives/ProgRes.cxx \
	/vobs/src/4gl/primitives/ProgXRes.cxx \
	/vobs/src/4gl/primitives/SciPlot.cxx \
	/vobs/src/4gl/primitives/Spreadsheet/actions.cxx \
	/vobs/src/4gl/primitives/Spreadsheet/buffer.cxx \
	/vobs/src/4gl/primitives/Spreadsheet/content.cxx \
	/vobs/src/4gl/primitives/Spreadsheet/drag.cxx \
	/vobs/src/4gl/primitives/Spreadsheet/draw.cxx \
	/vobs/src/4gl/primitives/Spreadsheet/format.cxx \
	/vobs/src/4gl/primitives/Spreadsheet/print.cxx \
	/vobs/src/4gl/primitives/Spreadsheet/spreadsheet.cxx \
	/vobs/src/4gl/primitives/Spreadsheet/spreadsheetInterface.cxx \
	/vobs/src/4gl/primitives/Spreadsheet/widgets.cxx \
	/vobs/src/4gl/primitives/SwTestObject.cxx \
	/vobs/src/4gl/primitives/TagAttribute.cxx \
	/vobs/src/4gl/primitives/XrdbInterface.cxx \
	/vobs/src/4gl/primitives/assign_icon_index.cxx \
	/vobs/src/4gl/primitives/bgo_base.cxx \
	/vobs/src/4gl/primitives/bgo_cell.cxx \
	/vobs/src/4gl/primitives/bgo_frame.cxx \
	/vobs/src/4gl/primitives/bgo_icon.cxx \
	/vobs/src/4gl/primitives/bgo_matrix.cxx \
	/vobs/src/4gl/primitives/bgo_sm.cxx \
	/vobs/src/4gl/primitives/bxutils.cxx \
	/vobs/src/4gl/primitives/char_list_dyn.cxx \
	/vobs/src/4gl/primitives/char_pointer.cxx \
	/vobs/src/4gl/primitives/colorselect.cxx \
	/vobs/src/4gl/primitives/coord.cxx \
	/vobs/src/4gl/primitives/cqueue.cxx \
	/vobs/src/4gl/primitives/ctname.cxx \
	/vobs/src/4gl/primitives/ev_keywordList.cxx \
	/vobs/src/4gl/primitives/ev_motif_common.cxx \
	/vobs/src/4gl/primitives/ev_od_usage.cxx \
	/vobs/src/4gl/primitives/ev_tree.cxx \
	/vobs/src/4gl/primitives/evm_dashboard.cxx \
	/vobs/src/4gl/primitives/evm_fast_help.cxx \
	/vobs/src/4gl/primitives/evm_menu.cxx \
	/vobs/src/4gl/primitives/evm_messagebox.cxx \
	/vobs/src/4gl/primitives/evm_multimenu.cxx \
	/vobs/src/4gl/primitives/evm_noname.cxx \
	/vobs/src/4gl/primitives/evm_pane_manager.cxx \
	/vobs/src/4gl/primitives/evm_tab_manager.cxx \
	/vobs/src/4gl/primitives/fm_tool_help.cxx \
	/vobs/src/4gl/primitives/gcm_enh.cxx \
	/vobs/src/4gl/primitives/l_list.cxx \
	/vobs/src/4gl/primitives/levels_bgo.cxx \
	/vobs/src/4gl/primitives/matrix_frame.cxx \
	/vobs/src/4gl/primitives/matrix_list.cxx \
	/vobs/src/4gl/primitives/pm_cache.cxx \
	/vobs/src/4gl/primitives/pst_bgo.cxx \
	/vobs/src/4gl/primitives/queue.cxx \
	/vobs/src/4gl/primitives/simple_list.cxx \
	/vobs/src/4gl/primitives/stack.cxx \
	/vobs/src/4gl/primitives/stipple.cxx \
	/vobs/src/4gl/primitives/strfit.cxx \
	/vobs/src/4gl/primitives/tool_comm.cxx \
	/vobs/src/4gl/primitives/evm_toolbar.cxx \
	/vobs/src/4gl/primitives/true_matrix.cxx \
	/vobs/src/4gl/primitives/uiMonitor.cxx \
	/vobs/src/4gl/primitives/undo.cxx \
	/vobs/src/4gl/primitives/xdef_bgo.cxx \
	/vobs/src/4gl/primitives/xdef_list.cxx \
	/vobs/src/4gl/primitives/CommentDialog.cxx \
	/vobs/src/4gl/primitives/FlavorFinder.cxx \
	/vobs/src/4gl/primitives/ProgramControlPanel.cxx \
	/vobs/src/4gl/primitives/ProgramValidate.cxx \
	/vobs/src/4gl/primitives/XdefaultDialog.cxx \
	/vobs/src/4gl/primitives/ev_object_finder.cxx \
	/vobs/src/4gl/primitives/evm_pattern_finder.cxx \
	/vobs/src/4gl/primitives/icon_finder.cxx \
	/vobs/src/4gl/primitives/matrix_navigate.cxx \
	/vobs/src/4gl/primitives/pattern_finder.cxx \
	/vobs/src/4gl/primitives/pin_finder.cxx \
	/vobs/src/4gl/primitives/sitebar.cxx \
	/vobs/src/4gl/primitives/spec_finder.cxx \
	/vobs/src/4gl/primitives/swo.cxx \
	/vobs/src/4gl/primitives/swo_matrix.cxx \
	/vobs/src/4gl/primitives/tm_icon_loader.cxx \
    /vobs/src/4gl/primitives/obj_man_agents.cxx \
    /vobs/src/4gl/primitives/utility.cxx \
    /vobs/src/4gl/primitives/PrivacyLabel.cxx \
    /vobs/src/4gl/primitives/UtlObjectFinder.cxx \


CPPINCS := \
    -I/usr/include/X11 \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_drivers \
	-I/vobs/src/include \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/bifs \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/src/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp/cosmos \
	-isystem $(BOOST_DIR)/include \
	-I/usr/X11R6/include \
	-I/vobs \
	-I/vobs/src/phase_exec_lib/MultiSite \
	-I/vobs/src/phase_exec_lib/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/testerbus \
    -I/vobs/objects \
    -I/vobs/objects/uipc/envision/include \
    -I/vobs/objects/uipc/client_lib \
    -I/vobs/src/exec/threads \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/sys \
	-I/vobs/vars \
	-I. \
	-idirafter /usr/lib/$(ARCH_TYPE)-redhat-linux5E/include \

# CPPINCS += -I/vobs/src/include -I/vobs/ltx_mtp -I/vobs/ltx_ui -I/vobs/ltx_libs -I/usr/include/X11
CPPDEFS += -DLINUX -DLINUX_TARGET -DENVISON_TC -DPHASE_EV_LIB

WOPTIONS := -Wno-char-subscripts -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized -Wno-delete-non-virtual-dtor -Wno-unknown-pragmas 

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
