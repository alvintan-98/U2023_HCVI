//
// Copyright (C) Trillium A Division of LTX 1999
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: StandAlonePrimitives.hxx
// Created: Dec 08, 1999
// Description:
//

#ifndef STANDALONEPRIMITIVES_HXX
#define STANDALONEPRIMITIVES_HXX

#include <tr_typedefs.h>

// #include "tester_config.h"

#ifndef _ASSERT_H
#include <assert.h>
#endif

#ifndef _STRING_H
#include <string.h>
#endif

#ifndef _STDIO_H
#include <stdio.h>
#endif


// #ifndef TR_TYPEDEFS
// #include <tr_typedefs.h>
// #endif

//===================================================================
//  Stand Alone Compile Class defintions
//===================================================================
#ifndef TESTER_CONFIG_H
#define MAX_PINS 1024
#endif

#define PatternErrorObject PatternErrorObjectC
#define ShmptrNamePool VirtNamePool
#define IntArray VIntArray
#define IntPtrArray VIntPtrArray
#define Int64Array VInt64Array
#define IntStack VIntStack
#define Int2dArray VInt2dArray
#define PackInt2dArray VInt2dArray
#define MappedIntArray VIntArray
#define WordArray VInt16Array
#define FlatArray VFlatArray
#define shmptr VirtPtr
#define mapmptr VirtPtr
#define sm_chrptr  VirtChPtr
#define ShmptrArray VirtVPtrArray
#define Shmptr2dArray VirtVPtr2dArray
#define BaseMappedObject BaseVirtObject
#define BaseSharedObject BaseVirtObject
#define BaseStatusObj BaseVirtObject
#define BaseSymbolPtr SAC_BaseSymbolPtr
#define EV_WFTNameId SAC_WFTNameId
#define EV_HeaderId SAC_HeaderId
#define BaseSymbol SAC_BaseSymbol
#define EVO_SignalHeader SAC_SignalHeader
#define EV_Pgid SAC_Pgid
#define EV_PinGroupData SAC_PinGroupData
#define TranslationPath SAC_TranslationPath
#define Byte2dArray VByte2dArray
#define ByteArray VByteArray
#define EVP_PatternGroup SAC_PatternGroup
#define Word2dArray VInt16_2dArray
#define PackWord2dArray VInt16_2dArray
#define EV_HeaderIdArray SAC_HeaderIdArray
#define NameToPin NameToPgid
#define EVP_PatRefReqTable SAC_PatRefReqTable
#define EV_WFTidArray int
#define Chrptr1dArray CharPtrArray
#define ShmStringArray VirtStringArray
#define EV_ShmString2DArray VirtString2DArray
#define EV_IdTransitTbl SAC_IdTransitTbl
#define BaseSharedObjectPtr VirtPtr
#define PinML SAC_PinML

/*
namespace UTL {
    class SAC_PinML {
    public:
	SAC_PinML():value(0) {}
	~SAC_PinML() {}
    private:
	int value;
       
    };
}
*/


//===================================================================
//  Stand Alone Compile type defintions
//===================================================================

#define EV_SIGNAL_HEADER SAC_SIGNAL_HEADER
#define EV_TI_PATTERN SAC_TI_PATTERN
#define EV_PATTERN_GROUP SAC_PATTERN_GROUP
#define EV_PATTERN_LV SAC_PATTERN_LV
#define EV_PAT_INCLUDE_OBJECT SAC_PAT_INCLUDE_OBJECT
#define EV_MEMORY_DESCRIPTOR SAC_MEMORY_DESCRIPTOR
#define EV_ALIAS_MAP SAC_DMSD_ALIAS_MAP

//===================================================================
//  Stand Alone Compile Function defintions
//===================================================================

#define GetAIODefaultPath SAC_GetDefaultPath
#define TR_FindSymbol SAC_FindSymbol
#define TR_GetNumOfNames SAC_GetNumOfNames
#define TR_GetNameList SAC_GetNameList
#define GetAioDefaultPathEvc GetAioPathEvc

//===================================================================
//  Virtual functions in PatternLV used by Stand Alone Compile 
//===================================================================
#define SetupCache  SetupCache__vtl
#define OpenSession OpenSession__vtl
#define UpdateFlexFileContents UpdateFlexFileContents__vtl
#define SetVectorData SetVectorData__vtl
#define RemoveLoadVariation RemoveLoadVariation__vtl
#define RecreateLV RecreateLV__vtl
#define GetSourceAddr GetSourceAddr__vtl
#define GetEVOLineNumber GetEVOLineNumber__vtl
#define GetHeaderId GetHeaderId__vtl
#define CastTo_DNTPatternLV CastTo_DNTPatternLV__vtl
#define CastTo_VX250PatternLV CastTo_VX250PatternLV__vtl
#define CastTo_VX500PatternLV CastTo_VX500PatternLV__vtl
#define CastTo_VX500_X2_PatternLV CastTo_VX500_X2_PatternLV__vtl
#define CastTo_VX4PatternLV CastTo_VX4PatternLV__vtl
#define CastTo_VX4_X2_PatternLV CastTo_VX4_X2_PatternLV__vtl
#define CastTo_VX6PatternLV CastTo_VX6PatternLV__vtl
#define CastTo_VX6_X2_PatternLV CastTo_VX6_X2_PatternLV__vtl
#define Set_VPtr()
#define SetDefaultVector SetDefaultVector__vtl
#define DisableTSCacheObjects DisableTSCacheObjects__vtl
#define DebugDump DebugDump__vtl

#ifndef SHMDEBUGINFO_HXX
#include <ShmDebugInfo.hxx>
#endif

#ifndef BASEVIRTOBJECT_HXX
#include <SAPatCompile/BaseVirtObject.hxx>
#endif

#ifndef VIRTARRAY_HXX
#include <dev/VirtArray.h>
#endif

#ifndef VIRTPTR_HXX
#include <VirtPtr.h>
#endif

#ifndef SAC_HEADERID_HXX
#include <SAPatCompile/SAC_HeaderId.hxx>
#endif


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif










