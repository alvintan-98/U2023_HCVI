include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := ltx_sac_stage1

CPPSOURCES :=

CXXSOURCES := \
        4gl/base/shmPrimitives/ShmNamePool.cxx \
	4gl/base/IntArray/VFlatArray.cxx \
        4gl/base/IntArray/VirtArray.cxx \
        4gl/class/PatternWorkSpace/DNT_WSLevelsFileInterface.cxx \
        4gl/class/Attributes/EV_Attr.cxx \
        4gl/class/flexfile/EVf_FlexFileIO.cxx \
	4gl/class/flexfile/EVf_FlexFile.cxx \
        4gl/class/flexfile/EVf_FlexHeader.cxx \
        4gl/class/flexfile/EVf_FlexToc.cxx \
        4gl/class/flexfile/EVf_FlexVToc.cxx \
        4gl/class/flexfile/EVf_Path.cxx \
	4gl/class/flexfile/EVf_FlexRevision.cxx \
        4gl/class/flexfile/EVf_Section.cxx \
        4gl/class/AliasMap/EVO_AliasMap.cxx \
        4gl/class/pat_support/EVP_SegLookup.cxx \
        4gl/class/pat_support/IdTransit.cxx \
        4gl/class/TIPattern/MicroInstrParser.cxx \
        4gl/class/TIPattern/PatternErrorHandler.cxx \
        4gl/class/pat_support/PatternGroupCompile.cxx \
        4gl/class/pat_support/PatternGroup.cxx \
	4gl/class/TIPattern/PatternLV.cxx \
	4gl/class/TIPattern/PatternLV_Compile.cxx \
        4gl/class/TIPattern/PatternLV_Labels.cxx \
        4gl/class/TIPattern/PatternLV_MicroInstTable.cxx \
        4gl/class/TIPattern/PatternLV_Support.cxx \
        4gl/class/TIPattern/PerPinAliasMap.cxx \
        4gl/class/pat_support/PWTBase.cxx \
        4gl/class/pat_support/Cpgid.cxx \
        4gl/class/SAPatCompile/SAC_BaseSymbol.cxx \
        4gl/class/SAPatCompile/SAC_HeaderId.cxx \
        4gl/class/SAPatCompile/SAC_Pgid.cxx \
        4gl/class/SAPatCompile/SAC_SymbolTable.cxx \
        4gl/class/SAPatCompile/SAC_TestProg.cxx \
        4gl/class/SAPatCompile/SAC_ModelInterface.cxx \
	4gl/class/TIPattern/TIPattern.cxx \
	4gl/class/TIPattern/MicroInstrParser.cxx \
        4gl/class/TIPattern/TranslationObj.cxx \
        4gl/class/UTLObjects/UTLPatternSupport.cxx \
        4gl/class/UTLObjects/UTLPatternTranslateSupport.cxx \
        4gl/class/UTLObjects/UTLCommonDigitalSupport.cxx \
        4gl/class/PatternWorkSpace/WSVectorDataContainers.cxx \
        4gl/class/PatternWorkSpace/WSVectorDataObjects.cxx \
        4gl/class/PatternWorkSpace/WSVectorDataStorage.cxx \
        4gl/primitives/EVD_StateMachine.cxx \
	primitives/PrintDialog.cxx \
        primitives/SourceInfo.cxx \
        primitives/tr_error_handler.cxx \
        primitives/enum_names.cxx \
	rtm/socketop.cxx \
#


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
#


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
	-I/vobs/lc-comp/cosmos/cosmlib \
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
	-I/vobs/include \
	-I/vobs/src/tools/PatternCompile \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-I/usr/X11R6/include \

WOPTIONS := -Wno-char-subscripts -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unused-variable

LIBS += -Bsymbolic $(ENCRYPTION_LIBRARY_ARGS)


include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

