include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

PLUGIN_LIB_DEST := $(ARCH_DEST)/plugins/idrivers/required/digital/type_mp/$(IDRIVERS_REVISION)

CPPDEFS:= -DC_PLUSPLUS -DSTAGE=3 -DENABLE_DEBUG

CPPINCS:= \
	-I/vobs/sys/include \
	-I/vobs/src/include \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/source/include \
	-I/vobs/objects/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-I/vobs/source \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-isystem $(BOOST_DIR)/include \

TARGET:= type_mp_digital

LIBPATHS:= \
    -L$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \
    -Wl,-rpath='$$ORIGIN'/../../../../../support/mp_digital/$(IDRIVERS_REVISION) \

LIBS:= \
	-lMP1DiagPatternLoader \
	-lmp_digital_support \
	-lphx_digital_support \
	-lTesterBus \
	-lsys \

WOPTIONS := -Wno-char-subscripts -Wno-parentheses -Wno-sign-compare -Wno-strict-aliasing -Wno-switch -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk
include /vobs/lc-comp/cosmos/environment/make/siblings.mk
