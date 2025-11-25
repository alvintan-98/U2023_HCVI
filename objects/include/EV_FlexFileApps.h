/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once


/* ====================  Pattern Section Identification  ==================== */
/*
    A FlexFile is composed of a fixed header record and 1 or more section.
    The enum EVf_Section_ID contains a set of section identifiers.
    Once assigned, an identifiers value must never be changed.  New 
    sections names are added before EVf_LastSection. Old section names 
    that become obsolete may be removed but their values should not be 
    resued.
*/
 
enum EVf_Section_ID {

    /*  General Flex File Format section types                              */

    EVf_LastTocEntry = -1,   /*  Special ID for TOC management              */
    EVf_EmptySection_ID = 0, /*  Section has size but no valid data (free)  */
    EVf_FlexToc_ID,          /*  A table of EVf_Section_IDs & offsets       */
    EVf_FlexVToc_ID,         /*  A 2D TOC for blocks of section data        */
    EVf_FileRef_ID,          /*  Name/Dir strings for access to a file      */
    EVf_BackFileRef_ID,      /*  Name/Dir strings of file that access here  */

    EVf_TestObj_A_ID,
    EVf_TestObj_B_ID,
    EVf_TestObj_C_ID,
    EVf_Test_ID,             /*  For general use by developers              */

    /*  Application Specific IDs begin here  */

    /*                Pattern Application Types                          */
    /*  **** This list will change as D1/Q1 design firms up ****         */

    /*  IDs of the various kinds of vector related data                  */
    
    EVf_String_ID,           /*  Ascii string data                       */
    EVf_LVEntryData_ID,      /*  Load Variation Entry record             */
    EVf_LVWftids_ID,         /*  Wftids used in the load variation       */
    EVf_PinList_ID,          /*  List of pins, (used in LV and CPG)      */
    EVf_LVPatternLabels_ID,  /*  Labels used in load variation           */
    EVf_LVPinRateData_ID,    /*  list of pin rates for pins in LV.       */
    EVf_WSSetup_ID,          /*  Work Space initialization data          */

    EVf_CPGGwids_ID,         /*  Gwids used in common pattern group      */
    EVf_CPGSignalHeaderID,   /*  SignalHeaders used in pattern group     */
    EVf_CPGWaveformSymbol_ID,/*  Waveform symbols used in pattern group  */

    EVf_Label_ID,            /*  Vector Labels, vec addr & cycle count   */
    EVf_VecSignalData_ID,    /*  Levels data (1K X N Signals)            */
    EVf_VecMicroCode_ID,     /*  Vector MicroCode                        */
    EVf_VecMicroData_ID,     /*  Vector MicroData (for MicroCode)        */
    EVf_LabelRef_ID,         /*  Vec address, label ref & offset         */
    EVf_VecWid_ID,           /*  Vector reference to waveforms           */
    EVf_VecHeader_ID,        /*  Vector Header ids data                  */
    EVf_VecComment_ID,       /*  Vector comments and addresses           */
    EVf_VecSignalData_1_ID,  /*  Levels data 1 for D50 (1K X N Signals)  */
    EVf_VecSignalData_2_ID,  /*  Levels data 2 for D50 (1K X N Signals)  */

    /*  IDs of the various common, single block data found in a TOC      */

    EVf_PatternNames_ID,     /*  Ordered list of pattern names           */
    EVf_SignalNames_ID,      /*  Ordered list of signal names            */
    EVf_HardwareReq_ID,      /*  Options and Signal requirements         */
    EVf_AliasDefs_ID,        /*  Alias strings and definitions           */

    EVf_WaveformRef_ID,      /*  Waveform and VCF name references        */
    EVf_WidUsage_ID,         /*  Usage counts of VecWid_ID               */

    EVf_WaveformVec_ID,      /*  Waveform vectors                        */
    EVf_WaveformUsage_ID,    /*  Usage counts of WaveformVec_ID          */

    EVf_VCFNames_ID,         /*  VCF name pool (vcf:time_set:wf)         */
    EVf_VCF_Usage_ID,        /*  Usage counts of VCF_Name_ID             */

    EVf_LwidTransition_ID,   /*  waveform transition helper object       */
    EVf_WFDataLog_ID,        /*  waveform datalog object                 */
    EVf_StreamTbl_ID,        /*  waveform datalog object                 */
    EVf_StartCycleTbl_ID,    /*  waveform datalog object                 */
    EVf_GlobalCycleData_ID,  /*  waveform datalog object                 */
    EVf_PatternAddrXref_ID,  /*  pattern address xref (translated pats)  */
    EVf_LVDefaultVector_ID,  /*  pattern default vector data             */
    EVf_ASPUHR_HEAD_ID,      /*  HEAD specific Aspuhr data               */
    EVf_ASPUHR_BOARD_ID,     /*  Board specific Aspuhr data              */
    EVf_ASPUHR_MEASURE_ID,   /*  The board's measure circuit data        */
    EVf_ASPUHR_SOURCE_ID,    /*  The board's source circuit data         */
    EVf_EAOStringList_ID,    /*  list of names for ExternalAccessObject  */
    EVf_EAOSignalGroup_ID,   /*  SignalGroups for ExternalAccessObject   */
    EVf_EAOSignalHeader_ID,  /*  SignalHeaders for ExternalAccessObject  */
    EVf_EAOSignalTypes_ID,   /*  SignalTypes for ExternalAccessObject    */
    EVf_EAOIndexList_ID,     /*  IndexList for ExternalAccessObject      */
    EVf_EAOPWMap_ID,         /*  PWMap for ExternalAccessObject          */
    EVf_EAOWFTable_ID,       /*  WFTable for ExternalAccessObject        */
    EVf_EAOWFTSetup_ID,      /*  WFTSetup for ExternalAccessObject       */
    EVf_EAOSpecTable_ID,     /*  SpecTable for ExternalAccessObject      */
    EVf_FileHeader_ID,       /*  Flex file header section                */
    EVf_VecNTSignalData_ID,  /*  Levels data for DNT                     */
    EVf_DependentLVs_ID,     /*  Dependent PatternLV's of PatternGroup   */
    EVf_WFTRefTable_ID,      /*  WFTRef Table for the DNT                */
    EVf_DNT_CPGAlias_ID,     /*  Alias ID table for DNT                  */
    EVf_IDLookupTable_ID,    /*  ID Lookup table for DNT pattern support */
    EVf_CellTable_ID,        /*  CellTable for DNT pattern group         */
    EVf_PatRefReqTable_ID,   /*  Pattern Reference Requirements Table    */
    EVf_DNT_Wftids_ID,       /*  Wftid data for DNT, used by PatternLV   */
    EVf_DNT_CellTrans_ID,    /*  Cell Transitions for DNT patterns       */
    EVf_DNT_LTGWftref_ID,    /*  Local To Global WFTref (DNT_PatternGroup*/
    EVf_DNT_LVectorID_ID,    /*  Local To Global VectorID(DNT_PatternGroup*/
    EVf_TSEntry_ID,          /*  Tester-specific translation entries     */
    EVf_TIEntry_ID,          /*  Tester-independent translation entries  */
    EVf_TILookup_ID,         /*  Tester-independent lookup table         */
    EVf_VecIndirectData_ID,  /*  Indirect Vector Data in the Workspace   */
    EVf_Vx250IdBlock_ID,     /*  Workspace ID section for Vx250 patterns */
    EVf_MemoryBitMap_ID,     /*  Memory Bit Map object                   */
    EVf_WSScanBlockData_ID,  /*  ScanPin block data for the Workspace    */
    EVf_MemoryBitMapContainer_ID,/*  Memory Bit Map object               */
    EVf_VX500_X2_Wftids_ID,      /*  Wftid data for VX500 X2 patterns    */
    EVf_SHIdList_ID,         /* List of SignalHeader ids                 */
    EVf_NoCpgCellTable_ID,   /* CellTable for .epf format patterns       */
    EVf_VectorId_ID,         /* VectorIds for .epf format patterns       */
    EVf_SHList_ID,           /* List of SignalHeaders objects (for .epf) */
    EVf_AliasMap_ID,         /*  AliasMap ID table for pattern compile   */
    EVf_PatInclude_ID,       /* Pattern include file data                */
    EVf_X2PatRefReqTable_ID, /* Pattern Reference Req table for X2 mode  */
    EVf_ScanPinLookup_ID,    /* LCellId to scan data lookup table        */
    EVf_SegSigHeadersUseds_ID, /* list of SignalHeaderIds used by pattern*/
    EVf_SegmentLookup_ID,    /* SegmentLookup data for FractionalBus     */
    EVf_DefaultBackground_ID, /* Default Background Vector data          */
    EVf_MSAliasIdLookup_ID,  /* MultiState AliasId to Alias lookup       */
    EVf_MSVectorIdTrans_ID,  /* MultiState VectorID Transition Table     */
    EVf_BackgroundVector_ID, /* Background Vector data                   */
    EVf_ScanSubsetDef_ID,    /* ScanSubset definitions for the pattern.  */
    EVf_FBLabelsData_ID,     /* Labels data for FractionalBus patterns.  */
    EVf_ActionUsage_ID,      /* Action/Trigger microinstr summary        */
    EVf_FLMAddrLookup_ID,    /* x,y,z to count lookup for FLMY           */
    EVf_FLMMemDesc_ID,       /* memory descriptor info for FLMY lookup cache */
    EVf_PatternLVLookupTable_ID, /* PatternLVLookupTable for Generic patterns */
    EVf_DMSDAliasMap_ID,     /* DMSD AliasMap data */
    EVf_PinReferenceData_ID, /* PinReferences for DMSD send/capture */
    EVf_IdGWID_ID,           /*  Alias group id contents saved via GWIDs  */
    EVf_MainAddrXref_ID,     /*  main address xref (UOD translated pats)  */
    EVf_SubrAddrXref_ID,     /*  subr address xref (UOD translated pats)  */
    EVf_IdGlobalTransData_ID,/* Contains global data created by pattern translation */
    EVF_PatSubrRefData_ID,   /* Contains Generic pattern subroutine refrence data */
    EVF_PatSubrDefData_ID,   /* Contains Generic pattern subroutine definition data */
    EVf_IdGlobalInstrData_ID,/* Contains global instrument data created by instrument pattern */

    EVf_IdGlobalInstrDataBlob_ID,/* Contains global instrument data blob created by instrument pattern */
    EVf_IdBlockInstrData_ID, /* Contains block instrument data created by instrument pattern */
    EVf_IdBlockInstrDataBlob_ID, /* Contains block instrument data blob created by instrument pattern */
    EVf_PinSupportData_ID,   /* Contains PinSupport data (PinList, Pin Usage, Subset Pins, Bus, Data Ratio) */
    EVf_PinAliasMapSupportData_ID, /* Contains PinAliasMapSupport data (PinAliasMap Usage) */
    EVf_IdPSel_ID,           /* Pattern select id contents saved via PSELIds  */
    EVf_Vec_GWID,            /* Vector reference to Global Waveform Id (GWID) */
    EVf_VecPSel_ID,          /* Vector reference to pattern select */
    EVf_VecDir_ID,           /* Vector reference to direction id data */
    EVf_Dir_Data,
    EVf_DomainGroupData_ID,  /* DomanGroups contains DomainGroupName, PeriodRatio and DomainIndexes*/
    EVf_DomainData_ID,       /* Domain data contains DomainName  and DomainRatios */
    EVf_Domain_GWID,         /* Domain GWID */
    EVf_Domain_PSel_ID,      /* Domain Pattern Select Id */
    EVf_Domain_Dir_ID,       /* Domain Direction Id */
    EVf_SyncRefUsagesData_ID,/* SyncRef usages data Id */
    EVf_RevisionChageData_ID,/* RevChangeData */ 
    EVf_LastSection_ID       /*  Last entry in this enum. Never in TOC.  */
};

enum EVf_UpdateMode { EVf_NoUpdate, EVf_Immediate };
enum EVf_OpenMode   { EVf_NotOpened, EVf_Create, EVf_Update, EVf_ReadOnly };

typedef unsigned int bytes;

