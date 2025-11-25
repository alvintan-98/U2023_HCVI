include /vobs/lc-comp/cosmos/environment/make/base.mk

ART_TOOLS := \
	dependents.as_tool \
	eval.as_tool \
	expr.as_tool \
	expr_enum.as_tool \
	expr_error.as_tool \
	expr_format.as_tool \
	expr_new_units.as_tool \
	expr_pin.as_tool \
	expr_rename.as_tool \
	expr_system.as_tool \
	expr_type.as_tool \
	expr_units.as_tool \
	f2eng.as_tool \
	func.as_tool \
	parse.as_tool \
	remove_alias.as_tool \
	symbol.as_tool \

CPPDEFS := \
	-DENVISION_TC \
	-DLINUX \
	-DENABLE_DEBUG \
	-DTRIL \
	-DLINUX_TARGET \
	-DENVISION \
	-DPHASE_ART \
	-Di686 \
	-DFORCE \
	-DUNIFIED_BUILD \
	-D__EXTERN_C__ \
	-Dyy_assert_disable_ \
	-DPHASE_TM \
	-DPHASE_EXEC_LIB \
	-DNARROWPROTO \
	-DXTFUNCPROTO \

CPPINCS := \
	-I. \
	-I/vobs/vendor/XmHTML/include \
	-I/vobs/src/include \
	-I/vobs/src/include/FX1 \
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
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/src \
	-I/vobs \
	-I/usr/X11R6/include \


include /vobs/lc-comp/cosmos/environment/make/art.mk
