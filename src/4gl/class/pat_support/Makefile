include /vobs/lc-comp/cosmos/environment/make/base.mk

ART_GHOSTS := \
	MemoryBitMap.as_ghost \
	Test_IDLookup.as_ghost \
	WFTid.as_ghost \
	art_aliasgrp.as_ghost \
	art_gcell.as_ghost \
	art_triggers.as_ghost \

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
	-DC_PLUSPLUS \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I. \
	-I/vobs/idrivers \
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
	-I/vobs \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-I/usr/X11R6/include \

include /vobs/lc-comp/cosmos/environment/make/ghost.mk

