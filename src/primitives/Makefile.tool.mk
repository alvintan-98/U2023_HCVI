include /vobs/lc-comp/cosmos/environment/make/base.mk

ART_TOOLS := \
	EV_AryBase.as_tool \
	EV_String.as_tool \
	EV_Trie.as_tool \
	LinkedList.as_tool \

CPPDEFS := \
	-DENVISION_TC \
	-DLINUX \
	-DENABLE_DEBUG \
	\
	\
	-DTRIL \
	-DLINUX_TARGET \
	-DENVISION \
	-DPHASE_ART \
	-Di686 \
	-DFORCE \
	-DUNIFIED_BUILD \
	-DNARROWPROTO \
	-DXTFUNCPROTO \

CPPINCS := \
	-I. \
	-I/vobs/vendor/XmHTML/include \
	-I/vobs/src/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/src \
	-I/vobs \
	-I/usr/X11R6/include \

include /vobs/lc-comp/cosmos/environment/make/art.mk

