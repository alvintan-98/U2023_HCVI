include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := ltx_sac_stage3

CPPSOURCES := 4gl/class/pat_support/EVP_IdDir.cpp

CXXSOURCES := \
        4gl/class/pat_support/DNT_CellTransition.cxx \
        4gl/class/pat_support/EVP_AliasGroupId.cxx \
        4gl/class/pat_support/EVP_GCellId.cxx \
        4gl/class/pat_support/EVP_IdGroup.cxx \
        4gl/class/pat_support/EVP_IdGWID.cxx \
        4gl/class/pat_support/EVP_IdLookup.cxx \
        4gl/class/pat_support/EVP_PSELId.cxx \
        4gl/class/pat_support/EVP_PatternIdObjects.cxx \
        4gl/class/pat_support/EVP_VectorID.cxx \
        4gl/class/pat_support/PatternGroupFileInt.cxx \
        4gl/class/pat_support/PWTBase_Stage3.cxx \
        4gl/class/AliasMap/EVO_AliasMapSupport.cxx \
        4gl/class/PatternWorkSpace/WSFileInterfaces.cxx \
        4gl/class/TIPattern/PatternFileInterfaces.cxx \
        4gl/class/TIPattern/PatternLV_TS_Compile.cxx \
	4gl/class/TIPattern/SignalHeader.cxx \
        4gl/class/TIPattern/TIPattern_Stage3.cxx \
        4gl/class/TIPattern/TranslationObj_stage3.cxx \
        ltxzip/lzss.cxx \
	ltxzip/ltxzip_obj.cxx \
        rtus/evConfArrays.cxx \

CPPDEFS := \
	-DLINUX \
	-DENABLE_DEBUG \
	\
	\
	-DTRIL \
	-DLINUX_TARGET \
	-DENVISION \
	-DPHASE_BUILD_PREP \
	-Di686 \
	-DFORCE \
	-DUNIFIED_BUILD \
	-DSTAND_ALONE \
	-DSA_PAT_COMPILE \
	-DNARROWPROTO \
	-DXTFUNCPROTO \
	-DC_PLUSPLUS \


CPPINCS := \
	-I. \
	-I/vobs/idrivers \
	-I/vobs/vendor/XmHTML/include \
	-I/vobs/src/include \
	-I/vobs/src/include/DNT \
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
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/include \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-I/usr/X11R6/include \

LIBS := -lltx_sac_stage1 -lz

WOPTIONS := -Wno-char-subscripts -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
