/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: TestProg_TRIL.cxx

	Created: Don Organ, 8/18/93 - broke out from TestProg.cxx

 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <WFTData.hxx>
#include "EVO_Msd.hxx"
#include "TIPattern.hxx"
#include "VirtNamePool.hxx"
#include "string.h"
#include "byteswap.h"
#include "WFCapture.hxx"
#include "UTL_UDSTaskDescription.h"     // for UTL_UDSGlobalOptions

#ifndef EVO_SYNCREFERENCE_HXX
#endif

using namespace std;

class EVW_WFCapture;

statement_id EV_DATALOG_ENUM_to_statement_id(EV_DATALOG_ENUM);

/***************************************************************************
		EV_TestProg (stuff built in 2nd stage)
 ***************************************************************************/

void EV_TestProg::
SetActiveTrigger(BaseSymbol *symbol)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    if (symbol == NULL)
    {
        ResetTrigger();
        ActiveTrigger.SetNull(); 
        Notify(EV_TP_NT_TRIG,0,0);
        return;
    }
    tr_assert(symbol->GetType() == EV_TRIGGER);
    ResetTrigger();
    int id_size	  = 0;
    ActiveTrigger = *symbol;
    int rows	  = ((EVO_Trigger *)symbol)->GetMaxRows();
    EV_TriggerRow *trig_row = NULL;
    for (int i = 0; i < rows; i++)
    {
        trig_row		      = ((EVO_Trigger *)symbol)->GetTriggerRow(i);
        EV_TriggerBlock *before_block = trig_row->GetTriggerBlock(EV_TRIG_BEFORE).dref();
        EV_TriggerBlock *after_block  = trig_row->GetTriggerBlock(EV_TRIG_AFTER).dref();
        switch (trig_row->GetClassType())
	{
	  case EV_TRIG_ETIC_CLASS:
	    {
		const char* name = trig_row->GetObjectName();
		EV_ASSERT0(name != NULL, "Bad etic name\n");
		int num	= EticTrigger.LargestDefined() + 1;
		int etic = 0;
		for (etic = 0; etic < num; etic++)
		{
		    if (strcmp(name, EticTrigger[etic]->GetName()) == 0)
			break;
		}
		if (etic < num)
		{
		    if (before_block)
		    {
			EticTrigger[etic]->GetBefore().SetFlag(trig_row->GetState());
			EticTrigger[etic]->GetBefore().AddLink(before_block);
		    }
		    if (after_block)
		    {
			EticTrigger[etic]->GetAfter().SetFlag(trig_row->GetState());
			EticTrigger[etic]->GetAfter().AddLink(after_block);
		    }
		}
	    }
	    break;
	  case EV_TRIG_RTLS_CLASS:
	    if (before_block)
	    {
		BeforeArray[trig_row->GetItem()].SetFlag(trig_row->GetState());
		BeforeArray[trig_row->GetItem()].AddLink(before_block);
	    }
	    if (after_block)
	    {
		AfterArray[trig_row->GetItem()].SetFlag(trig_row->GetState());
		AfterArray[trig_row->GetItem()].AddLink(after_block);
	    }
	    break;
	  case EV_TRIG_OBJECT_CLASS:
	    if (trig_row->GetObjectName()!=NULL)
	    {
                BaseSymbol *obj	= TR_FindSymbol(trig_row->GetObjectName(),
                                                (ev_type)trig_row->GetItem());
                if (obj != NULL)
		{
		    ev_trigger *trig_ptr = NULL;
		    if (before_block)
		    { 
			trig_ptr = &(obj->GetLocalTrigger(EV_TRIG_BEFORE));
			trig_ptr->SetFlag(trig_row->GetState());
			trig_ptr->AddLink(before_block); 
		    }
		    if (after_block)
		    {
			trig_ptr = &(obj->GetLocalTrigger(EV_TRIG_AFTER));
			trig_ptr->SetFlag(trig_row->GetState());
			trig_ptr->AddLink(after_block); 
		    }
                }
	    }
	    else
	    {
		if (before_block)
		{
		    BeforeObjectTrigger[trig_row->GetItem()].SetFlag(trig_row->GetState());
		    BeforeObjectTrigger[trig_row->GetItem()].AddLink(before_block);
		}
		if (after_block)
		{
		    AfterObjectTrigger[trig_row->GetItem()].SetFlag(trig_row->GetState());
		    AfterObjectTrigger[trig_row->GetItem()].AddLink(after_block);
		}
	    }
	    break; 
	  case EV_TRIG_EVENT_CLASS:
	    {
		int ii = trig_row->GetItem();
		if (before_block)
		{
		    if (ii >= 0 && ii < EV_VOLTAGE_PMU_DLOG)
		    {
			BeforeEventTrigger[ii].SetFlag(trig_row->GetState());
			BeforeEventTrigger[ii].AddLink(before_block);
		    }
		    else
		    {
			statement_id rtls = EV_DATALOG_ENUM_to_statement_id((EV_DATALOG_ENUM)ii);;
			if (rtls != 0)
			{
			    BeforeArray[rtls].SetFlag(trig_row->GetState());
			    BeforeArray[rtls].AddLink(before_block);
			}
		    }
		}
		if (after_block)
		{
		    if (ii >= 0 && ii < EV_VOLTAGE_PMU_DLOG)
		    {
			AfterEventTrigger[ii].SetFlag(trig_row->GetState());
			AfterEventTrigger[ii].AddLink(after_block);
		    }
		    else
		    {
			statement_id rtls = EV_DATALOG_ENUM_to_statement_id((EV_DATALOG_ENUM)ii);;
			if (rtls != 0)
			{
			    AfterArray[rtls].SetFlag(trig_row->GetState());
			    AfterArray[rtls].AddLink(after_block);
			}
		    }
		}
	    }
	    break;
	  case EV_TRIG_TESTN_CLASS:
	    {
		char *test_id_str = trig_row->GetObjectName();
		if (test_id_str!=NULL)
		{
		    ev_TestIdData *data	= TestIdTable.ObtainTestId(test_id_str);
		    if (data != NULL)
		    {
			ev_trigger *trig_ptr = NULL;
			if (before_block)
			{
			    trig_ptr = &(data->GetTrigger(EV_TRIG_BEFORE));
			    trig_ptr->SetFlag(trig_row->GetState());
			    trig_ptr->AddLink(before_block);
			}
			if (after_block)
			{
			    trig_ptr = &(data->GetTrigger(EV_TRIG_AFTER));
			    trig_ptr->SetFlag(trig_row->GetState());
			    trig_ptr->AddLink(after_block);
			}
			GlobalBits |= EV_TEST_ID_ON;
			TestIdTrigger[id_size++].strcpy(test_id_str, BASE_SHARED_SHMINFO);
		    }
		}
	    }
	    break;
	  case EV_TRIG_TESTMETHOD_CLASS:
	    break;
        }  // end of switch
    }
    Notify(EV_TP_NT_TRIG,0,0);       
}





/***************************************************************************
		EV_TestProg_Stage2
 ***************************************************************************/


/****************  Constructors  *******************/
EV_TestProg_Stage2::
EV_TestProg_Stage2()
  : BaseSharedObject (),
    DeadPIDs (BASE_SHARED_SHMINFO, 0),
    DeadPMIDs (BASE_SHARED_SHMINFO, -1),
    WFT_list (BASE_SHARED_SHMINFO),
    WFTNames (BASE_SHARED_SHMINFO),
    WFTNameLookup (5),
    WFTNameMatrix (BASE_SHARED_SHMINFO, EV_NULL_WFTID),
    ControlFlags (EVt_CtrlFlagsNone),
    HeaderList (BASE_SHARED_SHMINFO),
    PatternGroupList (BASE_SHARED_SHMINFO),
    WFDataLogPtr(),
    PatCommPtr(),
    WfcCommPtr(),
    RemovableWSs(BASE_SHARED_SHMINFO),
    TotalRemovableWSSize(0),
    WSTransCount(0),
    MaximumRemovableWSSize(MAX_REMOVABLE_WS_BUFFER_SIZE),
    HWStatus (),
    HWObjs (BASE_SHARED_SHMINFO),
    AnalogObjs (BASE_SHARED_SHMINFO),
    DPROSetups (BASE_SHARED_SHMINFO),
    ColumnHandle (BASE_SHARED_SHMINFO, -1, 32),
    TestColumnHandles (BASE_SHARED_SHMINFO),
    ActionArray (BASE_SHARED_SHMINFO),
    SearchInfo (BASE_SHARED_SHMINFO),
    ParamSearchInfo (BASE_SHARED_SHMINFO),
    FailingPatCounts (),
    PatNumberLookup (),
    PatNumbersDirty (TRUE),
    TriggerRefNameLookup (5),
    SyncRefIdToDomainId(BASE_SHARED_SHMINFO, -1),
    MemDescIds (BASE_SHARED_SHMINFO, 8),
    BitMapIds (BASE_SHARED_SHMINFO, 8),
    FLMPatterns (BASE_SHARED_SHMINFO, 8),
    StatusTC (0),
    DPROInfo (),
    ConfigExprs (BASE_SHARED_SHMINFO, 32),
    ThreadHandles (BASE_SHARED_SHMINFO),
    HardwareTC (1),		/* start above StatusTC */
    VectorNumberArr(BASE_SHARED_SHMINFO,0,32),
    ActionNumberArr(BASE_SHARED_SHMINFO,0,32),
    ActionRefChans(BASE_SHARED_SHMINFO),
    DomainNameLookup(5),
    DomainIdToDomainLoc(BASE_SHARED_SHMINFO, -1),
    SegmentObjs(BASE_SHARED_SHMINFO),
    GdtIds (BASE_SHARED_SHMINFO, 8),  //107227 
    DigitalIdLookup(5),
    DigitalIdsInstalled(BASE_SHARED_SHMINFO, 0),
    PinReferenceNameLookup(5),
    GlobalPinReferencePins(BASE_SHARED_SHMINFO, -1),
    GlobalPinReferenceTypes(BASE_SHARED_SHMINFO, -1),
    GlobalPinReferenceUsageCnt(BASE_SHARED_SHMINFO, 0)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
   
    EVO_PatSetup::InitializeEnums ();
    // init ev_sequence_actions enum here for new test program (can't be done in
    // constructor)
    EVO_Calibration::InitializeEnum();
    // init EVO_Calibration::CalibrationMethod enum here for new test program
    // (can't be done in constructor)
    EVO_PinType::InitializeEnum ();
    // init HighPowerType enum here for new test program (can't be done in
    // constructor)
    EVO_SyncReference::InitializeEnum (); // init the sync reference enum (i.e., Pin, Pattern, NoConnect, etc.)

    // intialize the GCellLookup Table objects.
    GlobalCellIDTable[EVP_ExecuteNormal].SetType(EVP_ID_GCellID);
    GlobalVectorIDTable.SetType(EVP_ID_VectorID);
    GlobalIdGWIDTable.SetType(EVP_ID_GWID);
    GlobalAliasGroupIDTable.SetType(EVP_ID_AliasGroupID);
    GlobalWFTRefGroupIDTable.SetType(EVP_ID_IdGroupIDWFTRef);
    GlobalPSELIdTable.SetType(EVP_ID_PSelID);
    GlobalIdDirTable.SetType(EVP_ID_PDIR);
    GlobalDomainGWIdTable.SetType(EVP_ID_DOMAIN_GWID);
    GlobalDomainPSelIdTable.SetType(EVP_ID_DOMAIN_PSELID);
    GlobalDomainDirIdTable.SetType(EVP_ID_DOMAIN_DIRID);
    GlobalDomainIdTable.SetType(EVP_ID_DOMAIN_ID);

    // create the default segment name, this will make sure all user segments
    // start at segment_id = 2.
    AddDomain (EV_DEFAULT_SEGMENT, 0, TRUE);
    AddDomain (EV_ALL_TESTER_SEGMENT, 0,  TRUE);

    CheckEnvironment ();
    
    TR_DEBUG2(TEST_SUPPORT,BIT_20,0,
	      "EV_TestProg_Stage2::EV_TestProg_Stage2(), this=%x,%s",
	      this,Id()); 
}

#ifdef cc_3
EV_TestProg_Stage2::
~EV_TestProg_Stage2()
{
/* Made this a no_op for C++3.0  Neela */
}
#else
EV_TestProg_Stage2::
~EV_TestProg_Stage2()
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);

    TR_DEBUG2(TEST_SUPPORT, BIT_20, FALSE,
	      "ENTER EV_TestProg_Stage2::~EV_TestProg_Stage2(), this = %x,%s",
	      this,to_cmd_line());
    if (HWStatus.dref () != NULL) {
	HWStatus.free ();
	HWStatus.Zap ();
    }
    TR_DEBUG2(TEST_SUPPORT, BIT_20, FALSE,
	      "EXIT  EV_TestProg_Stage2::~EV_TestProg_Stage2(), this = %x,%s",
	      this,to_cmd_line());
}
#endif

EV_WFTName* EV_TestProg_Stage2::
GetWFTName(int which)       
{ 
   return (which >= 0) ? (EV_WFTName *)WFTNames[which].dref() : NULL;
}   

Expr * EV_TestProg_Stage2::
GetConfigExpr (int num) 	
{ 
   return (num >= 0) ? ConfigExprs[num].dref () : NULL; 
}

void EV_TestProg_Stage2::
SetConfigExpr (int num, Expr *ee)	
{ 
   if (num >= 0) ConfigExprs[num] = *ee; 
}

void EV_TestProg_Stage2::
CheckEnvironment ()
{
    char *temp_var = NULL;
    if ((temp_var = getenv ("evDisableSeamlessDPM")) != NULL)
	SetControlFlags (EVt_DisableSeamlessDPM);
    else
	ResetControlFlags (EVt_DisableSeamlessDPM);
    if ((temp_var = getenv ("evDisableParallelSS")) != NULL)
	SetControlFlags (EVt_DisableParallelSS);
    else
	ResetControlFlags (EVt_DisableParallelSS);
    if ((temp_var = getenv ("RZ_RO_CONVERSION")) != NULL)
	SetControlFlags (EVt_RZ_RO_conversion);
    else
	ResetControlFlags (EVt_RZ_RO_conversion);
    if ((temp_var = getenv ("IGNORE_CONFLICTING_IO")) != NULL)
	SetControlFlags (EVt_IgnoreConflictingIO);
    else
	ResetControlFlags (EVt_IgnoreConflictingIO);
    if ((temp_var = getenv ("evDisableFLMYAlgorithm")) != NULL)
	SetControlFlags (EVt_DisableFLMYAlg);
    else
	ResetControlFlags (EVt_DisableFLMYAlg);
    if ((temp_var = getenv ("RZ_RO_CONVERSION")) != NULL)
	SetControlFlags (EVt_RZ_RO_conversion);
    else
	ResetControlFlags (EVt_RZ_RO_conversion);
    if ((temp_var = getenv ("ev_DisableOSPowerFix")) != NULL)
	SetControlFlags (EVt_DisableOSPowerFix);
    else
	ResetControlFlags (EVt_DisableOSPowerFix);
    if ((temp_var = getenv ("evDisablePinGroupPinCheck")) != NULL)
	SetControlFlags (EVt_DisablePinGroupPinCheck);
    else
	ResetControlFlags (EVt_DisablePinGroupPinCheck);
    if ((temp_var = getenv ("evEnableRETCheck")) != NULL)
	SetControlFlags (EVt_EnableRETCheck);
    else
	ResetControlFlags (EVt_EnableRETCheck);
    if ((temp_var = getenv ("HW_DECOMPRESS")) != NULL)
	SetControlFlags (EVt_HW_Decompress);
    else
	ResetControlFlags (EVt_HW_Decompress);
    if ((temp_var = getenv ("SW_DECOMPRESS")) != NULL)
	SetControlFlags (EVt_SW_Decompress);
    else
	ResetControlFlags (EVt_SW_Decompress);
    if ((temp_var = getenv ("HW_DVM_DECOMPRESS")) != NULL)
	SetControlFlags (EVt_HW_DVM_Decompress);
    else
	ResetControlFlags (EVt_HW_DVM_Decompress);
    if ((temp_var = getenv ("SW_DVM_DECOMPRESS")) != NULL)
	SetControlFlags (EVt_SW_DVM_Decompress);
    else
	ResetControlFlags (EVt_SW_DVM_Decompress);
    if ((temp_var = getenv ("ev_DisableDatawaveFix")) != NULL)
	SetControlFlags (EVt_DisableDataWaveFix);
    else
	ResetControlFlags (EVt_DisableDataWaveFix);
    if ((temp_var = getenv ("EV_USEVBP")) != NULL)		/* This is temporary and only for VX500 */
	SetControlFlags (EVt_EnableVirtualPer);
    else
	ResetControlFlags (EVt_EnableVirtualPer);
    if ((temp_var = getenv ("EV_USEPTS")) != NULL)		/* This is temporary and only for VX500 */
	SetControlFlags (EVt_EnableVariablePer);
    else
	ResetControlFlags (EVt_EnableVariablePer);
    if ((temp_var = getenv ("SS_SW_DECOMPRESS")) != NULL)
	SetControlFlags (EVt_SS_SW_Decompress);
    else
	ResetControlFlags (EVt_SS_SW_Decompress);
    if ((temp_var = getenv ("SS_HW_DECOMPRESS")) != NULL)
	SetControlFlags (EVt_SS_HW_Decompress);
    else
	ResetControlFlags (EVt_SS_HW_Decompress);
    if ((temp_var = getenv ("evUseOldParamCheck")) != NULL)
	SetControlFlags (EVt_OldParamCheck);
    else
	ResetControlFlags (EVt_OldParamCheck);
    if ((temp_var = getenv ("evEnableGTOCompanion")) != NULL)
	SetControlFlags (EVt_EnableGTOCompanion);
    else
	ResetControlFlags (EVt_EnableGTOCompanion);
    if ((temp_var = getenv ("EV_DISABLE_GLOBAL_FAIL_ERROR")) != NULL)
	SetControlFlags (EVt_DisableGlobalFailError);
    else
	ResetControlFlags (EVt_DisableGlobalFailError);
    if ((temp_var = getenv ("EV_DISABLE_DISCREPANCY_ERROR")) != NULL)
	SetControlFlags (EVt_DisableDiscrepancyError);
    else
	ResetControlFlags (EVt_DisableDiscrepancyError);
    if ((temp_var = getenv ("EV_SW_MTO")) != NULL)
	SetControlFlags (EVt_SW_MTO);
     else
	ResetControlFlags (EVt_SW_MTO);
    if ((temp_var = getenv ("EV_HW_MTO")) != NULL)
	SetControlFlags (EVt_HW_MTO);
     else
	ResetControlFlags (EVt_HW_MTO);

 if ((temp_var = getenv ("EV_NO_REGCAP_FLMY")) != NULL)
	SetControlFlags2 (EVt_NoRegCapFlmy);
     else
	ResetControlFlags2 (EVt_NoRegCapFlmy);


    if ((temp_var = getenv ("EV_REVERT_MTO_SORT")) != NULL)
	SetControlFlags (EVt_RevertMtoSort);
     else
	ResetControlFlags (EVt_RevertMtoSort);
    if ((temp_var = getenv ("EV_REVERT_GET_INT_VALUE")) != NULL)
	SetControlFlags (EVt_RevertGetIntValue);
     else
	ResetControlFlags (EVt_RevertGetIntValue);
    if ((temp_var = getenv ("evDisableBinError")) != NULL)
	SetControlFlags (EVt_DisableBinError);
    else
	ResetControlFlags (EVt_DisableBinError);
    if ((temp_var = getenv ("evDisableHWBinError")) != NULL)
       SetControlFlags2 (EVt_DisableHWBinError);
    else
       ResetControlFlags2 (EVt_DisableHWBinError);
    if ((temp_var = getenv ("EV_DISABLE_SITE_SYNC")) != NULL)
	SetControlFlags (EVt_DisableSiteSyncUp);
     else
	ResetControlFlags (EVt_DisableSiteSyncUp);

    if ((temp_var = getenv ("evDisableBinError")) != NULL)
       SetControlFlags (EVt_DisableBinError);
    else
       ResetControlFlags (EVt_DisableBinError);
    if ((temp_var = getenv ("EV_DISABLE_SITE_SYNC")) != NULL)
	SetControlFlags (EVt_DisableSiteSyncUp);
     else
	ResetControlFlags (EVt_DisableSiteSyncUp);
    if ((temp_var = getenv ("evEnableTestFloatMsg")) != NULL)
	SetControlFlags (EVt_EnableTestFloatMsg);
     else
	ResetControlFlags (EVt_EnableTestFloatMsg);
    if ((temp_var = getenv ("SCAN_SW_DECOMPRESS")) != NULL)
        SetControlFlags2 (EVt_ScanSWDecompress);
    else
        ResetControlFlags2 (EVt_ScanSWDecompress);
    if ((temp_var = getenv ("SCAN_HW_DECOMPRESS")) != NULL)
        ResetControlFlags2 (EVt_ScanSWDecompress);
    else
        SetControlFlags2 (EVt_ScanSWDecompress);


   // By default TranslationHeader needs to be displayed
    SetControlFlags (EVt_DisplayTranslationHeader);	// Used as boolean flag
}



EV_WFTid EV_TestProg_Stage2::
FindWFT(const char *wft_name, EV_Cpgid &pat_group, BaseStatusObj *parent, EVP_ExecutionMode exec_mode)
{
    TR_DEBUG3(TEST_SUPPORT, BIT_30, 0,
	      "Enter EV_TestProg_Stage2::FindWFT(%s, %X, %s)",
	      wft_name, (int)pat_group, parent ? parent -> Id () : "NULL");
    EV_WFTNameId name = FindWFTName (wft_name, pat_group);
    if (name.Valid ())
    {
	EV_WFTName *Data = name.GetData ();
	if (Data != NULL)
	{
	    EV_WFTid rval = Data -> LookupDependent (*parent, exec_mode);
	    return rval;
	}
    }
    return EV_NullWFTid;
}

EV_WFTid EV_TestProg_Stage2::
AllocateWFT(EV_WFTData &data)
{
    const EV_Cpgid temp (data.GetPatternId());
    TR_DEBUG2(TEST_SUPPORT, BIT_30, 0,
	      "Enter EV_TestProg_Stage2::AllocateWFT(%s, %X)",
	      data.GetName(), (int)temp);
    int index = WFT_list.FindEmpty();
    TR_DEBUG2(TEST_SUPPORT, BIT_31, 0,
	      "In    EV_TestProg_Stage2::AllocateWFT(%X) - index = %d",
	      &data, index);
    WFT_list[index] = data;
    TR_DEBUG2(TEST_SUPPORT, BIT_31, 0,
	      "In    EV_TestProg_Stage2::AllocateWFT() wft_list[%d] = %X",
	      index, WFT_list[index].dref());
    return EV_WFTid(index);
}

void EV_TestProg_Stage2::
DeallocateWFT(EV_WFTData &data)
{
    const EV_Cpgid temp (data.GetPatternId());
    TR_DEBUG3(TEST_SUPPORT, BIT_30, 0,
	      "Enter EV_TestProg_Stage2::DeallocateWFT(%s, %d, %X)",
	      data.GetName(), (int)data.GetId(), (int)temp);
    WFT_list[(int)data.GetId()].SetNull();
}

EV_WFTNameId EV_TestProg_Stage2::
FindWFTName(const char *wft_name, const EV_Cpgid &pat_group)
{
    TR_DEBUG2(TEST_SUPPORT, BIT_30, 0,
	      "Enter EV_TestProg_Stage2::FindWFTName(%s, %X)",
	      wft_name, (int)pat_group);
    if ((wft_name != NULL) && pat_group.Valid ())
    {
	int index = (int) WFTNameLookup.Find (wft_name);
	if ((index >= 0) && (index < WFTNames.GetSize ()))
	{
	    if ((int)pat_group < WFTNameMatrix[index].GetSize ())
		return EV_WFTNameId (WFTNameMatrix[index][(int)pat_group]);
	}
    }
    TR_DEBUG0(TEST_SUPPORT, BIT_31, 0,
	      "Exit  EV_TestProg_Stage2::FindWFTName() -  no match found");
    return EV_NullWFTName;
}

EV_WFTNameId EV_TestProg_Stage2::
AllocateWFTName(EV_WFTName &data)
{
    TR_DEBUG2(TEST_SUPPORT, BIT_30, 0,
	      "Enter EV_TestProg_Stage2::AllocateWFTName(%s, %X)",
	      data.GetName(), (int)data.GetPatternId());
    int name_index = WFTNames.FindEmpty();
    const char *wft_name = data.GetName();
    int index	   = (int) WFTNameLookup.Insert (wft_name);
    tr_assert (index >= 0);
    WFTNameMatrix[index][(int) data.GetPatternId ()] = name_index;
    WFTNames[name_index] = data;
    return EV_WFTNameId(name_index);
}

void EV_TestProg_Stage2::
DeallocateWFTName(EV_WFTName &data)
{
    WFTNames[(int)data.GetId()].SetNull();

    TR_DEBUG3(TEST_SUPPORT, BIT_30, 0,
              "Enter EV_TestProg_Stage2::DeallocateWFTName(%s, %d, %X)",
              data.GetName(), (int)data.GetId(), (int)data.GetPatternId());
    int index = (int) WFTNameLookup.Find (data.GetName ());
    WFTNameMatrix[index][(int) data.GetPatternId ()] = EV_NULL_WFTID;
}


EV_GenericIDArray::
EV_GenericIDArray (const ev_ShmDebugInfo &debugInfo, int step, int start)
  : List (debugInfo, step, start)
{
}

EV_GenericIDArray::
~EV_GenericIDArray ()
{
}

int EV_GenericIDArray::
Allocate (const BaseSharedObject &obj)
{
    BaseSharedObjectPtr temp (obj);
    int Id = List.FindPtr (temp);
    if (Id < 0)
    {
	Id = List.FindEmpty ();
	if (Id >= 0) 
	    List[Id] = temp;
    }
    return Id;
}

int EV_GenericIDArray::
Replace (const BaseSharedObject &obj, int id)
{
    List[id] = BaseSharedObjectPtr (obj);
    return id;
}

int EV_GenericIDArray::
Find (const BaseSharedObject &obj) const
{
    return ((EV_GenericIDArray *)this) -> List.FindPtr (BaseSharedObjectPtr (obj));
}

void EV_GenericIDArray::
Deallocate (int id)
{
    if ((id >= 0) && (id < List.GetSize ()))
	List.Zap (id);
}

BaseSharedObject *EV_GenericIDArray::
GetCell (int id) const
{
    if ((id >= 0)
	&& (id < List.GetSize ()))
    {
	return List[id].dref ();
    }
    return NULL;
}

void EV_TestProg_Stage2::
DebugDump (FILE * fout,
	   unsigned int indent,
	   const char *section) const
			// Please list all fields of the TestProg object - even
			// if they are dumped elsewhere. Fields are grouped in
			// sections. If you add a new section, also add to the
			// testprog_usage() routine in the shmem program. Please
			// note the indentation scheme. Each section header is
			// indented by one. All the field information is
			// indented by two. If the field information is a list,
			// the header for the list is indented by 2 and the
			// information in the list is indented by 3. 
{
    if (section && strcmp (section, "all") == 0)
	section	= NULL;
    fprintf (fout,
	     "%sDebugDump of EV_TestProg_Stage2. this=%0*tx\n",
	     EV_NS(Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this); // 32_to_64_porting

	if ((section == NULL)
	    || (strcmp (section, "diag") == 0))
	{
	    fprintf (fout, "\n%sTester Init and Quick Diag\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sTesterHw.power=%s\tTesterHw.selection=%s\n", EV_NS(Indent (indent + 2)), EV_NS(BooleanName (TesterHw.power)), EV_NS(BooleanName (TesterHw.selection)));
	    fprintf (fout, "%sAnalog.power=%s\tAnalog.selection=%s\n", EV_NS(Indent (indent + 2)), EV_NS(BooleanName (Analog.power)), EV_NS(BooleanName (Analog.selection)));
	    fprintf (fout, "%sHead_1.power=%s\tHead_1.selection=%s\n", EV_NS(Indent (indent + 2)), EV_NS(BooleanName (Head_1.power)), EV_NS(BooleanName (Head_1.selection)));
	    fprintf (fout, "%sHead_2.power=%s\tHead_2.selection=%s\n", EV_NS(Indent (indent + 2)), EV_NS(BooleanName (Head_2.power)), EV_NS(BooleanName (Head_2.selection)));
	    fprintf (fout, "%sQuad_1.power=%s\tQuad_1.selection=%s\n", EV_NS(Indent (indent + 2)), EV_NS(BooleanName (Quad_1.power)), EV_NS(BooleanName (Quad_1.selection)));
	    fprintf (fout, "%sQuad_2.power=%s\tQuad_2.selection=%s\n", EV_NS(Indent (indent + 2)), EV_NS(BooleanName (Quad_2.power)), EV_NS(BooleanName (Quad_2.selection)));
	    fprintf (fout, "%sQuad_3.power=%s\tQuad_3.selection=%s\n", EV_NS(Indent (indent + 2)), EV_NS(BooleanName (Quad_3.power)), EV_NS(BooleanName (Quad_3.selection)));
	    fprintf (fout, "%sQuad_4.power=%s\tQuad_4.selection=%s\n", EV_NS(Indent (indent + 2)), EV_NS(BooleanName (Quad_4.power)), EV_NS(BooleanName (Quad_4.selection)));
	}

	if ((section == NULL)
	    || (strcmp (section, "zipper") == 0))
	{
	    fprintf (fout, "\n%sWid and Zipper support\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sGlobalWidManagerTable not displayed\n", EV_NS(Indent (indent + 2)));
	}

	if ((section == NULL)
	    || (strcmp (section, "plid") == 0))
	{
	    fprintf (fout, "\n%sPattern Labels\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sPatternLabelList not displayed\n", EV_NS(Indent (indent + 2)));
	}

	if ((section == NULL)
	    || (strcmp (section, "spid") == 0))
	{
	    fprintf (fout, "\n%sSuper Pattern List\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%sSuperPatList not displayed\n", EV_NS(Indent (indent + 2)));
	}

	if ((section == NULL)
	    || (strcmp (section, "vcfid") == 0))
	{
	    fprintf (fout, "\n%sVCF id array\n", EV_NS(Indent (indent + 1)));
	    fprintf (fout, "%svcf_list not displayed\n", EV_NS(Indent (indent + 2)));
	}
	
        if ((section == NULL)
	    || (strcmp (section, "wsdata") ==0))
	{
	    fprintf (fout,"\n%sRemovable Work Space list \n", EV_NS(Indent(indent +1)));
	    fprintf (fout,"%sRemovableWSs not displayed\n", EV_NS(Indent(indent + 2)));
	    fprintf (fout,"%sTotalRemovableWSSize = %d\n", EV_NS(Indent(indent + 2)),TotalRemovableWSSize);
	    fprintf (fout,"%sWSTransCount = %d\n", EV_NS(Indent(indent + 2)), WSTransCount);
	    fprintf (fout,"%sMaximumRemovableWSSize = %d\n", EV_NS(Indent(indent + 2)), MaximumRemovableWSSize);
	}
	
	if ((section == NULL)
	    || (strcmp (section, "ab_table") ==0))
	{
	    PrintActionBusTable (fout, indent + 1);
	}

	if ((section == NULL)
	    || (strcmp (section, "ab_table_dbg") ==0))
	{
	    PrintActionBusTableDebug (fout, indent + 1);
	}

	if ((section == NULL) || (strcmp (section, "pat_fails") == 0))
	{
	    fprintf(fout, "\n%sFailing Pattern Number has %d entries : \n", Indent(indent), FailingPatCounts.NumCounts());
	    FailingPatDisplay(fout, indent);
	}
	
	if ((section == NULL) || (strcmp (section, "pat_numbers") == 0))
	{
	    fprintf(fout, "\n%sPattern Numbers has %d entries : \n", Indent(indent), PatNumberLookup.NumEntries());
	    PatNumberDisplay(fout, indent);
	}
	

	int num_digital_types = DigitalIdLookup.IndexAllocated();
	fprintf (fout, "Num Digital Types  = %d\n", num_digital_types);
	
	for (int digid = 0; digid < num_digital_types; digid++) {
	    const char* digital_type_name = DigitalIdLookup.GetName(digid);
	    fprintf (fout, "DigitalType[%d] = %s, installed = %d\n", digid, digital_type_name, DigitalIdsInstalled[digid]);
	}
	fprintf(fout, "\n");

    fprintf (fout,
	     "%sEnd of DebugDump of EV_TestProg_Stage2. this=%0*tx\n",
	     EV_NS(Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this); // 32_to_64_porting
}

EV_TestProg_Stage2*
CreateTestProgStage2(const ev_ShmDebugInfo &debugInfo)
{
    return new(debugInfo) EV_TestProg_Stage2;
}

int32
SetDlogFilterStage2(EV_FILTER_TYPE dfilter, unsigned32 gbits)
{
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
    if (dfilter == EV_FILTER_FAIL_FUNPAT)
    {
	EVW_WFDataLog *LocDL = EV_CURTP->Stage2()->GetDataLog();
	if (LocDL == NULL)
	{
	    LocDL = new(BASE_SHMINFO) EVW_WFDataLog();
	    EV_ASSERT0( LocDL != NULL,
			"TestProg::SetDataLogFilter: "
			"Unable to create an EVW_WFDataLog object");
	    EV_CURTP->Stage2()->SetDataLog(LocDL);
	}
	EV_Comm *LocPatComm = EV_CURTP->Stage2()->GetPatComm();
	if (LocPatComm == NULL)
	{
	    LocPatComm = new(BASE_SHMINFO) EV_Comm(tr_sp -> OperatorToolWinID);
			// SCOTT need help. what if no ot?
	    EV_ASSERT0(LocPatComm != NULL,
		       "TestProg::SetDataLogFilter: Unable to create Comm object");
	    LocPatComm -> set_tool_name(EVC_pattern);
	    EV_CURTP->Stage2()->SetPatComm(LocPatComm);
	}
	gbits |= (EV_DO_DLOG | EV_DLOG_FAIL_ONLY | EV_DLOG_FAIL_FUN_PAT);
	gbits &= ~EV_DLOG_FAIL_FUN_WAV;
    }
    else if (dfilter == EV_FILTER_FAIL_FUNWAV)
    {
	EVW_WFDataLog *LocDL = EV_CURTP->Stage2()->GetDataLog();
	if (LocDL == NULL)
	{
	    LocDL = new(BASE_SHMINFO) EVW_WFDataLog();
	    EV_ASSERT0( LocDL != NULL,
			"TestProg::SetDataLogFilter:"
			"Unable to create an EVW_WFDataLog object");
	    EV_CURTP->Stage2()->SetDataLog(LocDL);
	}
	EV_Comm *LocWfcComm = EV_CURTP->Stage2()->GetWfcComm();
	if (LocWfcComm == NULL)
	{
	    LocWfcComm = new(BASE_SHMINFO) EV_Comm(tr_sp -> OperatorToolWinID);
			// SCOTT need help. what if no ot?
	    EV_ASSERT0(LocWfcComm != NULL,
		       "TestProg::SetDataLogFilter: Unable to create Comm object");
	    LocWfcComm -> set_tool_name(EVC_wf_capture);
	    EV_CURTP->Stage2()->SetWfcComm(LocWfcComm);
	}
	gbits &= ~EV_DLOG_FAIL_FUN_PAT;
	gbits |= (EV_DO_DLOG | EV_DLOG_FAIL_ONLY | EV_DLOG_FAIL_FUN_WAV);
    }
    else
    {
	gbits &= ~(EV_DLOG_FAIL_FUN_PAT | EV_DLOG_FAIL_FUN_WAV);
    }
 	UDS::UTL_UDSGlobalOptions *global = EV_CURTP->GetUDSGlobalOptions();
	if (global != NULL) {
		switch(dfilter) {
			case EV_FILTER_ON:
				global -> SetDlogLevel(UDS::DLOG_ON);		
				break;
			case EV_FILTER_FAIL_ONLY:
				global -> SetDlogLevel(UDS::DLOG_ON_FAIL);		
				break;
			case EV_FILTER_OFF:
				global -> SetDlogLevel(UDS::DLOG_OFF);		
				break;
			default:
				break;
		}	
	}
    return gbits;
}

void EV_TestProg_Stage2::
AddRemovableWS( const PatternLV* lv)

{
    int num_ro_lv	    = RemovableWSs.LargestDefined() +1;
    RemovableWSs[num_ro_lv] = lv;
}

int EV_TestProg_Stage2::
RemoveRemovableWS(const PatternLV* lv)
{
    int num_lvs		     = RemovableWSs.LargestDefined() +1;
    int lv_index	     = -1;
    int found = FALSE;
    for (int index = 0; index < num_lvs && found == FALSE; index++)
    {
        PatternLV* removable_lv = RemovableWSs[index].dref();
        if (removable_lv == lv)
        {
            lv_index = index;
            found = TRUE;
        }
    }

    if (found == FALSE) return -1;
    
    PatternLV* local_lv  = RemovableWSs[lv_index].dref();
    // get the least recently used RemovableWS object
    int lv_ws_size = local_lv->GetWSDataSize();
    // get the size of the work space for this object
    local_lv->CloseSession();
    // close the work space (free up RemovableWS memory
    local_lv->SetWSTransactionCount(0);
    TotalRemovableWSSize -= lv_ws_size;
    // update size of RemovableWS memory
    RemovableWSs.Zap(lv_index);
    RemovableWSs.Squeeze(lv_index);
    // remove work spaces from list of RemovableWSs

    return 0;
}

//-----------------------------------------------------------------------------------
// Removes the workspace from the removable list, and makes it
// Permanent. All (envision) workspaces will be opened as removable
// and then will be made permanent when/if they are modified.
//-----------------------------------------------------------------------------------
void EV_TestProg_Stage2::
MakeRemovableWSPermanent(const PatternLV* lv)
{
    int num_lvs		     = RemovableWSs.LargestDefined() +1;
    int lv_index	     = -1;
    int found = FALSE;
    for (int index = 0; index < num_lvs && found == FALSE; index++)
    {
        PatternLV* removable_lv = RemovableWSs[index].dref();
        if (removable_lv == lv)
        {
            lv_index = index;
            found = TRUE;
        }
    }

    if (found == FALSE) return;
    
    PatternLV* local_lv  = RemovableWSs[lv_index].dref();
    // get the least recently used RemovableWS object
    int lv_ws_size = local_lv->GetWSDataSize();
    // get the size of the work space for this object
    local_lv->MakeWorkSpacePermanent();
    // close the work space (free up RemovableWS memory
    local_lv->SetWSTransactionCount(0);
    TotalRemovableWSSize -= lv_ws_size;
    // update size of RemovableWS memory
    RemovableWSs.Zap(lv_index);
    RemovableWSs.Squeeze(lv_index);
    // remove work spaces from list of RemovableWSs
}


int EV_TestProg_Stage2::
FlushRemovableWSBuffer(const PatternLV* lv)
{
    UpdateRemovableWSBufferSize();
    while (RemovableWSBufferFull() && RemovableWSs.LargestDefined() > 0)
    {
	// get the least recently used RemovableWS object
        unsigned32 current_count = 0xFFFFFFFF;
	int lv_index = -1;
        int num_lvs = RemovableWSs.LargestDefined() + 1;
        for (int index = 0; index < num_lvs; index++) {
            PatternLV *patlv = RemovableWSs[index].dref();
            if (patlv != lv) {
                unsigned32 trans_count = patlv -> GetTransactionCount();
                if (trans_count < current_count) {
                    current_count = trans_count;
                    lv_index = index;
                }
            }
        }
	if (lv_index == -1) 
            return 0;		// This should only happen if lv is the only one installed. It might be greater than the limit.
	
	PatternLV* target_lv  = RemovableWSs[lv_index].dref();
	// do not remove the workspace if the target_lv is lv (this workspace is the caller of FlushRemovableWSBuffer)
	if (target_lv != lv) {
	    int lv_ws_size = target_lv->GetWSDataSize();
	    // get the size of the work space for this object
	    target_lv->CloseSession();
	    // close the work space (free up RemovableWS memory
	    target_lv->SetTransactionCount(0);
	    TotalRemovableWSSize -= lv_ws_size;
	    // update size of RemovableWS memory
	    RemovableWSs.Zap(lv_index);
	    // remove work spaces from list of RemovableWSs
	    RemovableWSs.Squeeze(lv_index);
	}
    }
    return 0;
}


void EV_TestProg_Stage2::
UpdateRemovableWSBufferSize()

{
    int num_lv		 = RemovableWSs.LargestDefined() +1;
    TotalRemovableWSSize = 0;
    int count = 0;
    for (count = 0; count < num_lv; count++)
    {
	PatternLV* lv	      = RemovableWSs[count].dref();
	int ws_size	      = lv->GetWSDataSize();
	TotalRemovableWSSize += ws_size;
    }

    if (TotalRemovableWSSize > MaximumRemovableWSSize && num_lv > 1) {
	// check the two most recently used workspaces to determine a temporary
	// modified maximum size.
	unsigned32 trans_count1 = 0;
	int ws_size1 = 0;
	unsigned32 trans_count2 = 0;
	int ws_size2 = 0;
	for (count = num_lv - 1; count >= 0; count--) {
	    PatternLV* lv          = RemovableWSs[count].dref();
	    unsigned32 trans_count = lv->GetWSTransactionCount();
	    int ws_size	           = lv->GetWSDataSize();
	    if (trans_count > trans_count2) {
		if (trans_count > trans_count1) {
		    trans_count2 = trans_count1;
		    ws_size2 = ws_size1;
		    trans_count1 = trans_count;
		    ws_size1 = ws_size;
		}
		else {
		    trans_count2 = trans_count;
		    ws_size2 = ws_size;
		}
	    }
	}
	// proposed size is a little larger than total to allow room for two large
	// and one small pattern.
	int proposed_size = (int)((ws_size2 + ws_size1)*1.1);
	if (proposed_size < MAX_REMOVABLE_WS_BUFFER_SIZE)
	    MaximumRemovableWSSize = MAX_REMOVABLE_WS_BUFFER_SIZE;
	else
	    MaximumRemovableWSSize = proposed_size;
    }
}

void EV_TestProg_Stage2::
ReloadAllTesterData ()
{
    int num_of_patsetups = TR_GetNumOfNames(EV_PAT_SETUP);
    EVO_PatSetup** patsetups = new EVO_PatSetup*[num_of_patsetups];
    EV_GetObjectPtrList((BaseSymbol**)patsetups, num_of_patsetups, EV_PAT_SETUP, NULL, TRUE);
    for (int six = 0; six < num_of_patsetups; six++)
    {
	EVO_PatSetup* sptr = patsetups[six];
	if ((sptr != NULL) && (sptr->GetType() == EV_PAT_SETUP))
	{
	    sptr->ForceReload(); 	/* reload the waveform and timing */
	}
    }
    delete [] patsetups;
}

/* ***************************************************************************** */

EV_CompressedCountArray &EV_TestProg_Stage2::
GetPatFails()
{
    return FailingPatCounts;
}

EV_CompressedBaseSymbolArray &EV_TestProg_Stage2::
GetPatNumbers()
{
    return PatNumberLookup;
}

void EV_TestProg_Stage2::
FailingPatDisplay(FILE *fp, int indent) const
{
    EV_TestProg_Stage2 *Ptr = (EV_TestProg_Stage2 *)this;
    if (Ptr != NULL) {
	EV_CompressedCountArray &Fails = Ptr -> GetPatFails();
	EV_CompressedBaseSymbolArray &Pats = Ptr -> GetPatNumbers();
	int num = Fails.NumCounts();
	if (num > 0) {
	    int sites[ev_MaxSite];
	    int nsites = 0;
	    ev_SiteIterator Iter(EV_CURTP -> GetLoadedSites());
	    int site = 0;
	    for (site = Iter.Start(); !Iter.Done(); site = Iter.Next())
		sites[nsites++] = site;
	    int prev_major = -2;
	    int line_cnt = 100;
	    int cnt = 0;
	    for (int ii = 0; ii < num; ii++) {
	    	int major = Fails.GetMajor(ii);
	    	if (major != prev_major) {
		    int nhandles = Pats.NumHandles(major);
		    if (nhandles > 0) {
			if (line_cnt > 32) {
		    	    fprintf(fp, "\n%sNumber  Pattern                                     Test #  ", Indent(indent));
		    	    for (site = 0; site < nsites; site++)
			    	fprintf (fp, "   Site %-2d", sites[site]);
		    	    fprintf(fp, "\n");
		    	    fprintf(fp, "%s------  ----------------------------------------    ------  ", Indent(indent));
		    	    for (site = 0; site < nsites; site++)
			    	fprintf (fp, "  --------");
			    fprintf(fp, "\n");
			    line_cnt = 2;
			}
			int ccnt = 0;
			for (int zz = 0; zz < nhandles; zz++) {
			    BaseSymbol *pat = Pats.GetEntry(major, zz);
			    if (pat != NULL) {
				if (ccnt > 0) {
		    		    fprintf(fp, "\n");
				    line_cnt++;
				}
			    	fprintf(fp, "%s%6d  %40s  ", Indent(indent), major, EV_NS(pat -> GetName()));
				ccnt++;
			    }
			}
		    	prev_major = major;
		    }
		    cnt = 0;
		}
		if (cnt > 0)
		    fprintf(fp, "%s                                                  ", Indent(indent));
		fprintf(fp, "  %6d  ", Fails.GetMinor(ii));
		for (site = 0; site < nsites; site++)
		    fprintf(fp, "  %8d", Fails.GetCounts(ii, sites[site]));
		fprintf(fp, "\n");
		line_cnt++;
		cnt++;
	    }
	}
    }
}

void EV_TestProg_Stage2::
PatNumberDisplay(FILE *fp, int indent) const
{
    EV_TestProg_Stage2 *Ptr = (EV_TestProg_Stage2 *)this;
    if (Ptr != NULL) {
	EV_CompressedBaseSymbolArray &Pats = Ptr -> GetPatNumbers();
	int num = Pats.NumEntries();
	if (num > 0) {
	    fprintf(fp, "%sNumber  Pattern                                 \n", Indent(indent));
	    fprintf(fp, "%s------  ----------------------------------------\n", Indent(indent));
	    for (int ii = 0; ii < num; ii++) {
		int handle = -1;
		BaseSymbol *pat = Pats.GetEntryInfo(ii, handle);
		if ((pat != NULL) && (handle >= 0))
		    fprintf(fp, "%s%6d  %s\n", Indent(indent), handle, EV_NS(pat -> GetName()));
	    }
	}
    }
}

/* ***************************************************************************** */

int EV_TestProg_Stage2::
GetBitMapId (const BaseSymbol &bit_map)
{
    BaseSymbolPtr temp = bit_map;
    int id = BitMapIds.FindPtr (temp);
    if (id < 0) {
	id = BitMapIds.FindEmpty ();
	tr_assert (id >= 0);
	BitMapIds[id] = bit_map;
    }
    return id;
}

void EV_TestProg_Stage2::
DeleteBitMapId (int id)
{
    if ((id >= 0) && (id < BitMapIds.GetSize ()))
	BitMapIds.Zap (id);
}



/* ***************************************************************************** */

int EV_TestProg_Stage2::
GetMemDescriptorId (const BaseSymbol &mem_desc)
{
    BaseSymbolPtr temp = mem_desc;
    int id = MemDescIds.FindPtr (temp);
    if (id < 0) {
	id = MemDescIds.FindEmpty ();
	tr_assert (id >= 0);
	MemDescIds[id] = mem_desc;
    }
    return id;
}

void EV_TestProg_Stage2::
DeleteMemDescriptorId (int id)
{
    if ((id >= 0) && (id < MemDescIds.GetSize ()))
	MemDescIds.Zap (id);
}

int EV_TestProg_Stage2::
PrintActionBusTable(FILE * fout, unsigned int indent) const
    {
    const char *TmInfo = "";

    fprintf(fout,"\n%sPatternName \tActionSymbol \t%-10s\tAction#\tTM/Pin/Sequence\n",EV_NS(Indent(indent)),"Vector#");
    fprintf(fout,"%s------------------------------------------------------------------\n",EV_NS(Indent(indent)));
    for (int i=0;i<PatternNamePool.NumNames();i++)
	{
	if ((i>0) && (!strcmp(PatternNamePool.GetName(i),PatternNamePool.GetName(i-1))))
	    {
	    if (!strcmp(ActionSymbolPool.GetName(i),ActionSymbolPool.GetName(i-1)))
		{
		if (VectorNumberArr[i] == -1)
		    {
		    fprintf(fout,"%s%-14s \t%-14s \t%-10s \t%-7s \t%s\n",
			    EV_NS(Indent(indent)),
			    " "," ","UNDEFINED"," "," ");
		    }
		else
		    {
		    fprintf(fout,"%s%-14s \t%-14s \t%-10d \t%-7s \t%s\n",
			    EV_NS(Indent(indent)),
			    " "," ",VectorNumberArr[i]," "," ");
		    }
		}
	    else
		{
		TmInfo = TmInfoPool.GetName(i);
		if (!strcmp(TmInfo,""))
		    TmInfo = "UNDEFINED";
		if (VectorNumberArr[i] == -1)
		    {
		    fprintf(fout,"%s%-14s \t%-14s \t%-10s \t%d \t%s\n",
			    EV_NS(Indent(indent)),
			    " ",ActionSymbolPool.GetName(i),
			    "UNDEFINED",ActionNumberArr[i],
			    TmInfo);
		    }
		else
		    {
		    fprintf(fout,"%s%-14s \t%-14s \t%-10d \t%d \t%s\n",
			    EV_NS(Indent(indent)),
			    " ",ActionSymbolPool.GetName(i),
			    VectorNumberArr[i],ActionNumberArr[i],
			    TmInfo);
		    }
		}
	    }
	else
	    {
	    TmInfo = TmInfoPool.GetName(i);
	    if (!strcmp(TmInfo,""))
		TmInfo = "UNDEFINED";
	    if (VectorNumberArr[i] == -1)
		{
		fprintf(fout,"%s%-14s \t%-14s \t%-10s \t%d \t%s\n",EV_NS(Indent(indent)),
			PatternNamePool.GetName(i),ActionSymbolPool.GetName(i),
			"UNDEFINED",ActionNumberArr[i],TmInfo);
		}
	    else
		{
		fprintf(fout,"%s%-14s \t%-14s \t%-10d \t%d \t%s\n",EV_NS(Indent(indent)),
			PatternNamePool.GetName(i),ActionSymbolPool.GetName(i),
			VectorNumberArr[i],ActionNumberArr[i],TmInfo);
		}
	    }
	}
    
    //if error return -1    
    return 1;
    }


int EV_TestProg_Stage2::
PrintActionBusTableDebug(FILE * fout, unsigned int indent) const
    {

    fprintf(fout,"\n%sPatternName \tActionSymbol \t%-10s\tAction#\tTM/Pin/Sequence\n",EV_NS(Indent(indent)),"Vector#");
    fprintf(fout,"%s------------------------------------------------------------------\n",EV_NS(Indent(indent)));
    for (int i=0;i<PatternNamePool.NumNames();i++)
	{
	const char *TmInfo = TmInfoPool.GetName(i);
	if (!strcmp(TmInfo,""))
	    TmInfo = "UNDEFINED";
	
	if (VectorNumberArr[i] == -1)
	    {
	    fprintf(fout,"%s%-14s \t%-14s \t%-10s \t%d \t%s\n",
		    EV_NS(Indent(indent)),
		    PatternNamePool.GetName(i),ActionSymbolPool.GetName(i),
		    "UNDEFINED",ActionNumberArr[i],TmInfoPool.GetName(i));
	    }
	else
	    {
	    fprintf(fout,"%s%-14s \t%-14s \t%-10d \t%d \t%s\n",
		    EV_NS(Indent(indent)),
		    PatternNamePool.GetName(i),ActionSymbolPool.GetName(i),
		    VectorNumberArr[i],ActionNumberArr[i],TmInfoPool.GetName(i));
	    }
	}
    
    //if error return -1    
    return 1;
    
    }

void ev_TestProg2DebugDump (FILE *fout, unsigned int indent, const char* section) 
    { 
    EV_CURTP -> Stage2 () -> DebugDump (fout, indent, section); 
    } 



//==========================================================================================
// The following methods support FractionalBus Segments
//==========================================================================================

//-------------------------------------------------------------
// Return the segment id given the domain name, if the domain
// does not exist yet -1, is returned. 
//-------------------------------------------------------------
int EV_TestProg_Stage2::
GetDomainId (const char* domain_name, int cpgid) const
{
  // if the domain name is 0, return the default domain id
  if (domain_name == NULL || domain_name[0] == '\0') return 0;

  EV_TestProg_Stage2* this_ptr = (EV_TestProg_Stage2*)this;
  EVD_StateDataId id = this_ptr->DomainNameLookup.Find(domain_name);
  int domain_id = -1;
  if (id.Valid()) {
      int domain_name_id  = (int)id;
      if (domain_name_id == 0) cpgid = 0;  // only one default domain

      // if cpgid == -1; find the first cpgid that has an existing domain
      int num_cpgids = (cpgid == -1) ? ((EV_TestProg_Stage2*)(this))->PatternGroupList.LargestDefined() +1 : 1;
      for (int cpgidIndex = 0; cpgidIndex < num_cpgids & domain_id == -1; cpgidIndex++) {
          EVP_DomainId domainid(domain_name_id, cpgid+cpgidIndex);
          if (domainid.Valid()) {
              domain_id = domainid.GetIdIndex();
              // check to see if the domain exists if not domain_id is -1
              if (DomainIdToDomainLoc[domain_id] == -1) 
                  domain_id = -1;
          }
      }
  }
  return domain_id;
}

//-------------------------------------------------------------
// Returns the Domain name of the specified domain name id.
//-------------------------------------------------------------
const char* EV_TestProg_Stage2::
GetDomainName(int domain_name_id) const
{
  if (domain_name_id < 0) return NULL;  

  //return DomainNameLookup.GetName(domain_name_id);
  return (domain_name_id == 0) ? "" : DomainNameLookup.GetName(domain_name_id);
}

//-------------------------------------------------------------
// Adds a domain for the specified domain name , cpgid, and domain
// pins. Returns the corresponding domain id. If an error occurrs
// creating the Domain the id will be returned as -1. An error
// can occur if the domain_pins are the same as an existing
// domain, or the test program is in default segment mode.
//-------------------------------------------------------------
int EV_TestProg_Stage2::
AddDomain(const char* domain_name, int cpgid, const EV_Pgid& domain_pins, 
	   char*& error_message)
{
  int domain_id = -1;
  error_message = NULL;

  // check to make sure the tester support fractional bus
  if (UserSegmentsSupported() == FALSE)
    {
      error_message = new char[strlen(domain_name) + 1];
      strcpy (error_message, domain_name);
      return domain_id;
    }

  int num_domains = SegmentObjs.LargestDefined() +1;

  // Add the segment, get the segmentid
  EVD_StateDataId id = DomainNameLookup.Insert(domain_name);
  if (id.Valid())  {
      int domain_name_id  = (int)id;
      if (domain_name_id == 0) cpgid = 0;  // only one default domain
      EVP_DomainId domainid(domain_name_id, cpgid);
      if (domainid.Valid()) {
	  domain_id = domainid.GetIdIndex();
	  
	  DomainIdToDomainLoc[domain_id] = num_domains;
	  EV_SegmentObj* segobj = new(BASE_SHMINFO) EV_SegmentObj(domain_id, domain_pins);
	  SegmentObjs[num_domains] =  *segobj;
      }
  }

  return domain_id;
}


//-------------------------------------------------------------
// Adds a domain for the sepecified domain name and cpgid. Returns the 
// corresponding domain id.
//-------------------------------------------------------------
int EV_TestProg_Stage2::
AddDomain(const char* domain_name, int cpgid, boolean create_default_segment)
{
  int domain_id = -1;

  // check to make sure the tester supports fractional bus
  if ((UserSegmentsSupported() == FALSE) && (create_default_segment == FALSE))
    return domain_id;

  int num_domainss = SegmentObjs.LargestDefined() +1;

  // Add the segment, get the segmentid
  EVD_StateDataId id = DomainNameLookup.Insert(domain_name);
  if (id.Valid()) {
      int domain_name_id  = (int)id;
      if (domain_name_id == 0) cpgid = 0;  // only one default domain
      EVP_DomainId domainid(domain_name_id, cpgid, &GlobalDomainIdTable);
      if (domainid.Valid()) {
	  domain_id = domainid.GetIdIndex();
	  DomainIdToDomainLoc[domain_id] = num_domainss;
	  EV_SegmentObj* segobj = new(BASE_SHMINFO) EV_SegmentObj(domain_id);
	  SegmentObjs[num_domainss] =  *segobj;
	  
      }
  }


  return domain_id;
}

//-------------------------------------------------------------
// Returns the pgid which represents the specified segment. If
// the Pattern is a MultiState/MuxMode pattern, the pgid will 
// contain the user pins and the mux pins.
//-------------------------------------------------------------
EV_Pgid EV_TestProg_Stage2::
GetSegmentPins(int segment_id) const
{
  EV_SegmentObj* segment = GetSegmentObj(segment_id);
  return segment->GetSegmentPins();
}

//-------------------------------------------------------------
// Returns the UserPins for the specified segment
//-------------------------------------------------------------
EV_Pgid EV_TestProg_Stage2::
GetSegmentUserPins (int segment_id) const
{
  EV_SegmentObj* segment = GetSegmentObj(segment_id);
  return segment->GetUserPins();
}

//-------------------------------------------------------------
// Returns a pointer to the specified Segment Object.
//-------------------------------------------------------------
EV_SegmentObj* EV_TestProg_Stage2::
GetSegmentObj(int segment_id, boolean get_default_seg) const
{
  if (segment_id < 0) return NULL;

  
  if ((segment_id < EV_NUM_DEFAULT_SEGMENT_NAMES) && (get_default_seg == FALSE)) 
    return NULL;

  int segment_index = DomainIdToDomainLoc[segment_id];
  if (segment_index < 0) return NULL;  

  EV_TestProg_Stage2* this_ptr = (EV_TestProg_Stage2*)this;
  return this_ptr->SegmentObjs[segment_index].dref();
}



//-------------------------------------------------------------
// Returns TRUE if the tester type supports user segements
//-------------------------------------------------------------
boolean EV_TestProg_Stage2::
UserSegmentsSupported() const
{
    return ((ControlFlags & EVt_ContainsUserSegSupport) ? TRUE : FALSE);
}


//-------------------------------------------------------------
// Set the control flag for UserSegmentsSupported
//-------------------------------------------------------------
void  EV_TestProg_Stage2::
SetSupportsUserSegments(boolean flag)
{
  if (flag)
    SetControlFlags (EVt_ContainsUserSegSupport);
  else
    ResetControlFlags (EVt_ContainsUserSegSupport);
}
//-------------------------------------------------------------
// Setup for fractionalbus
//-------------------------------------------------------------
void EV_TestProg_Stage2::
SetUserSegmentMode()
{
    SetControlFlags (EVt_FractionalBus);

    /* The test program segment context stack is initialized
     * with 1 segment (vsegid set to 0) in the EV_TestProg
     * constructor. That entry is cleared with the call below
     * now that the master switch is set to fractional_bus
     * mode.
     */
    EV_CURTP->UnSetSegmentContext ();
}

EVW_WFDataLog *EV_TestProg_Stage2::
GetDataLog () const
{
    return (WFDataLogPtr.dref ());
}


void EV_TestProg_Stage2::
GetTriggerRefNames(ConstCharPtrArray& trigger_refs_names)
{
  trigger_refs_names.Zap();    // delete list first   
  int num_trigger_refs = TriggerRefNameLookup.IndexAllocated();
  trigger_refs_names.PreSize(num_trigger_refs-1);
  for (int index = 0; index < num_trigger_refs; index++)
    {
      const char* refname = TriggerRefNameLookup.GetName(index);
      trigger_refs_names[index] = refname;
    }
}


// Return an integer that will tell the calling client what kind of error was seen
PatternObjErrors EV_TestProg_Stage2::
AddGlobalPinReference(const char *pinrefname, int reftype, int pgid, int& pinrefid, int namespace_id, CharPtrArray &errors)
{
   int debug = 0;
   char *envVar = getenv("GlobalPinReference");
   if (envVar != NULL) debug = (atoi(envVar) == 1) ? 1 : 0;
   PatternObjErrors errortype = (PatternObjErrors)0;
   EVD_StateDataId refid = PinReferenceNameLookup.Find(pinrefname);
   pinrefid = -1;
   char *error_msgd = NULL;
   if (refid.Valid()) {
      pinrefid  = (int)refid;
      // Is this the first time we've added this reference?
      if (GlobalPinReferenceUsageCnt[namespace_id][pinrefid] == 0) {
         GlobalPinReferenceUsageCnt[namespace_id][pinrefid] += 1;
         GlobalPinReferenceTypes[namespace_id][pinrefid] = reftype;
         GlobalPinReferencePins[namespace_id][pinrefid] = pgid;
         if (debug) { 
            EV_Pgid pins(pgid);
            const char* pinstr = pins.GetName();
            if (pinstr == NULL) {
               pinstr = GetGlobalPinReferencePinName(refid, namespace_id);
            }
            const char *ref_str = PatternLV::GetPinReferenceTypeNameByType((UTL_ReferenceType)reftype);
            fprintf(stdout, "Global PinReference name = %s,  id = %d, pins = %s, reftype = %s\n", pinrefname, pinrefid, pinstr, ref_str);
         }
      }
      else {
         // Look at data stored for this id and make sure pins and reference type match.  
         bool status = true;
         status = CompareGlobalPinRefIdType(pinrefid, reftype, namespace_id);
         if (!status) {
            int pinreftype = GlobalPinReferenceTypes[namespace_id][pinrefid];
            const char *ref_str = GetGlobalPinReferenceTypeName(pinreftype);
            const char *bad_ref_str = GetGlobalPinReferenceTypeName(reftype);
            int total_len = strlen(ref_str) + strlen(bad_ref_str) + strlen(pinrefname) + 512;
            error_msgd = new char[total_len + 1];
            sprintf(error_msgd, "Two definitions for PinReference '%s' have been encountered.  A PinReference definition must be the same within the scope of a PatternSetup or PatternSequence. Two different reference types have been defined for this reference. Reference type '%s' is already assigned to this reference.  The reference type '%s' is in error." , pinrefname, ref_str, bad_ref_str);
            errors[pinrefid] = error_msgd;
            errortype = EVP_Error_PinRefTypeCollision;
         }
         else {
            status = CompareGlobalPinReferencePins(pinrefid, pgid, namespace_id);
            if (!status) {
               const char *pin_names = GetGlobalPinReferencePinName(pinrefid, namespace_id);
               const char *bad_pin_names = GetPinReferencePinNameInError(pgid);
               int total_len = strlen(pinrefname) + strlen(pin_names) + strlen(bad_pin_names) + 512;
               error_msgd = new char[total_len + 1];
               sprintf(error_msgd, "Two definitions for PinReference '%s' have been encountered.  A PinReference definition must be the same within the scope of a PatternSetup or PatternSequence.  Two different pin groups have been defined for this reference. Pin group '%s' is already assigned to this reference.  The pin group '%s' is in error.", pinrefname, pin_names, bad_pin_names);
               errors[pinrefid] = error_msgd;
               errortype = EVP_Error_PinRefPinCollision;
            }
         }
         // No collisions - so we have another occurrence of the same pin reference
         if (errortype == (PatternObjErrors)0) {
            GlobalPinReferenceUsageCnt[namespace_id][pinrefid] += 1; 
         }
      }
   }
   else {
      int total_len = strlen(pinrefname) + sizeof("Problems resolving PinReference '%s'."); 
      error_msgd = new char[total_len + 1];
      sprintf(error_msgd, "Problems resolving PinReference '%s'.", pinrefname);
      errors[pinrefid] = error_msgd;
      errortype = EVP_Error_PinRefInvalidRef;
   }
   return errortype;
}


int EV_TestProg_Stage2::
GetGlobalPinReferenceType(int refid, int namespace_id)
{
   int pinreftype = GlobalPinReferenceTypes[namespace_id][refid];
   return pinreftype;
}

EV_Pgid EV_TestProg_Stage2::
GetGlobalPinReferencePins(int refid, int namespace_id)
{
   int pgidv =  GlobalPinReferencePins[namespace_id][refid];
   EV_Pgid pins(pgidv);
   return pins;
}

const char* EV_TestProg_Stage2::
GetGlobalPinReferencePinName(int refid, int namespace_id)
{
    int pgidv = GlobalPinReferencePins[namespace_id][refid];
    EV_Pgid pins(pgidv);
    char pin_expr[262144];
    pin_expr[0] = '\0';
    int num_pins;
    int* pinlist = pins.GetPinList(num_pins);

    // build the expression for the pins contained in the anonymous group
    for (int pin_index = 0; pin_index < num_pins; pin_index++)
    {
       EV_Pgid pin_pgid(pinlist[pin_index]);
       const char* pin_name = pin_pgid.GetName();
       strcat (pin_expr, pin_name);
       if (pin_index < num_pins -1)
         strcat (pin_expr, "+");
    }
    const char* ret = EV_Buffer::Submit(pin_expr);
    return ret;
}


const char* EV_TestProg_Stage2::
GetGlobalPinReferenceTypeName(int type )
{
    return (PatternLV::GetPinReferenceTypeNameByType((UTL_ReferenceType)type));
}

boolean EV_TestProg_Stage2::
CompareGlobalPinRefIdType(int refid, int type, int namespace_id)
{
   bool status = false;
   int pinreftype = GlobalPinReferenceTypes[namespace_id][refid];
   status =  (pinreftype == type) ? true : false;
   return status;
}

boolean EV_TestProg_Stage2::
CompareGlobalPinReferencePins(int refid, int pgid, int namespace_id)
{
   bool match = true;
   int pgidv = GlobalPinReferencePins[namespace_id][refid];
   EV_Pgid pgid_1(pgidv);
   int num_pins_1;
   int* pinlist_1 = pgid_1.GetPinList(num_pins_1);
   EV_Pgid pgid_2(pgid);
   int num_pins_2;
   int* pinlist_2 = pgid_2.GetPinList(num_pins_2);
   match = (num_pins_1 == num_pins_2) ? true : false;
   if (match)  {  // have to check further  
      for (int k = 0; k < num_pins_1 && match; k++) {
         match = false;
         for (int j = 0 ; j < num_pins_2 && !match; j++) {
            if (pinlist_1[j] == pinlist_2[k]) match = true;
         }
      }
   }
   return match;
}

const char* EV_TestProg_Stage2::
GetPinReferencePinNameInError(int pgid)
{
    EV_Pgid pins(pgid);
    char pin_expr[262144];
    pin_expr[0] = '\0';
    int num_pins;
    int* pinlist = pins.GetPinList(num_pins);

    // build the expression for the pins contained in the anonymous group
    for (int pin_index = 0; pin_index < num_pins; pin_index++)
    {
       EV_Pgid pin_pgid(pinlist[pin_index]);
       const char* pin_name = pin_pgid.GetName();
       strcat (pin_expr, pin_name);
       if (pin_index < num_pins -1)
         strcat (pin_expr, "+");
    }
    const char* ret = EV_Buffer::Submit(pin_expr);
    return ret;
}


// Clear out the array elements for this digital setup id so we can rebuild the 
// information and check for conflicts.  This leaves the original refnames intact
// in the lookup table.   All arrays should hold the same number of elements because
// a PinReference has to be fully qualified or it won't be added to the global 
// storage.
void EV_TestProg_Stage2::
ClearPinReferences(int namespace_id)
{
   int debug = 0;
   char *envVar = getenv("GlobalPinReferencePins");
   if (envVar != NULL) debug = (atoi(envVar) == 1) ? 1 : 0;

   IntArray& usage = GlobalPinReferenceUsageCnt[namespace_id];
   int num_entries = usage.LargestDefined() +1;
   if (num_entries > 0) {
      IntArray& reftypes = GlobalPinReferenceTypes[namespace_id];
      IntArray& pins = GlobalPinReferencePins[namespace_id];
      if (debug) cout << " Clearing " << num_entries << " PinReference entries for setup object id = " << namespace_id << std::endl;
      int *usage_array = usage.GetArray();
      int *reftype_array = reftypes.GetArray();
      int *pins_array = pins.GetArray();
      for (int i = 0 ; i < num_entries ; i++) {
          usage_array[i] = 0;
          reftype_array[i] = -1;
          pins_array[i] = -1;
      }
   }
   return;
}


/*
// Remove one usage cnt of this reference.  If usage is 0 then 
// delete the reference and clear the other arrays.
int EV_TestProg_Stage2::
DeleteGlobalPinReferenceName(const char *pinrefname, int largest_cpgid)
{
   int status = 1;
   EVD_StateDataId refid = PinReferenceNameLookup.Find(pinrefname);
   if (refid.Valid()) {
      int pinrefidv  = (int)refid;
      status = 0;
      for (int i = 0; i <= largest_cpgid ; i++) {
         int usageCnt = GlobalPinReferenceUsageCnt[pinrefidv][i];   
         if (usageCnt > 0) {
            GlobalPinReferenceUsageCnt[pinrefidv][i] -= 1;
         }
         // If we are down to the last usage of this reference we need to 
         // set values back to the default.
         if (GlobalPinReferenceUsageCnt[pinrefidv][i] == 0) {
            GlobalPinReferenceTypes[pinrefidv][i] = -1;
            GlobalPinReferencePins[pinrefidv][i] = -1;
         }
      }
      PinReferenceNameLookup.Delete(pinrefname);
   }
   return status;
}
*/

// This method is only to be used when you know the name is in the global storage and is 
// not logged as a conflict in the pattern object.  This deletes one entry associated with
// oldname and adds a new entry for the newname with the associated information.
/*
PatternObjErrors EV_TestProg_Stage2::
ModifyGlobalPinRef(const char* oldname, const char* newname, int reftype, int pgidv, int& pinrefid, bool need_to_delete, CharPtrArray& errors)
{
   PatternObjErrors errortype = (PatternObjErrors)0;
   int status = true;
   if (need_to_delete) {
      DeleteGlobalPinReferenceName(oldname);
   }
   EVD_StateDataId refid = PinReferenceNameLookup.Find(newname);
   if (refid.Valid()) {
      // Add the new reference
      errortype = AddGlobalPinReference(newname, reftype, pgidv, pinrefid, errors);
   }
   else {
      PinReferenceId newRefId(newname);
      errortype = AddGlobalPinReference(newname, reftype, pgidv, pinrefid, errors);
   }
   return errortype;
}
*/


void EV_TestProg_Stage2::
DumpDebugControlRefs(FILE *file, int indent, int namespace_id) const
{
   EV_TestProg_Stage2* this_ptr = (EV_TestProg_Stage2*)this;
   int num_defs = PinReferenceNameLookup.IndexAllocated();

   int num_entries = (GlobalPinReferenceUsageCnt[namespace_id]).LargestDefined() +1;
   if ((num_entries == 0) || (num_defs == 0)) {
      fprintf (file, "%sThere are no PinReferences for this digital setup object.\n",  Indent(indent+1));
      return;
   }
   for (int def_index = 0; def_index < num_defs; def_index++) {
      const char* pinrefname = PinReferenceNameLookup.GetName(def_index);
      EVD_StateDataId refid = this_ptr->PinReferenceNameLookup.Find(pinrefname);
      if (refid.Valid()) {
         int pinrefidv = (int)refid;
      
         int pgidv = GlobalPinReferencePins[namespace_id][pinrefidv];
         int usageCnt = GlobalPinReferenceUsageCnt[namespace_id][pinrefidv];
         const char* pinstr = this_ptr->GetGlobalPinReferencePinName(pinrefidv, namespace_id);
   
         int pinreftype = GlobalPinReferenceTypes[namespace_id][pinrefidv];
         const char* refTypeName = PatternLV::GetPinReferenceTypeNameByType((UTL_ReferenceType)pinreftype);
   
         if (usageCnt > 0) {
            fprintf (file, "%s (%d) PinReference Ref Name = %s  Id = %d  Usage Cnt = %d\n",  Indent(indent+1), def_index, EV_NS(pinrefname), pinrefidv, usageCnt);
            fprintf (file, "%sGlobalPinReferenceTypes[%d]  Type Name = %s\n",  Indent(indent+2),
                 pinrefidv, EV_NS(refTypeName));
            fprintf (file, "%sGlobalPinReferencePins[%d]      Id = %d  Pins = %s\n",  Indent(indent+2),
                 pinrefidv, pgidv, EV_NS(pinstr));
            fprintf (file, "\n");
         }
      }
   }
}


//==============================================================================================
// EV_SegmentObj - This object contains the pgids and user_to_mux pin lookup for
//                 the segment which is represented by the SegmentId. The SegmentUserAndMuxPins
//                 pgid will be used by the WFCompiler to get the list of pins used
//                 by this segment. The other fields in the object are used by the pattern
//                 system to support MultiState/MuxMode pattern compile and error checking.
//==============================================================================================


//--------------------------------------------------------------------
// Create a Segment with the specified segment_id and pins.
//--------------------------------------------------------------------
EV_SegmentObj::
EV_SegmentObj(int segment_id, const EV_Pgid& pins) : 
  SegmentId(segment_id),
  SegmentUserPins(pins),
  SegmentUserAndMuxPins(),
  UserPgidToMuxPgid(BASE_SHARED_SHMINFO, -1, 1, 0),
  SegmentTriggers (segment_id),
  SegmentConfig ()
{
}

//--------------------------------------------------------------------
// Create a Segment with the specified segment_id
//--------------------------------------------------------------------
EV_SegmentObj::
EV_SegmentObj(int segment_id) : 
  SegmentId(segment_id),
  SegmentUserPins(),
  SegmentUserAndMuxPins(),
  UserPgidToMuxPgid(BASE_SHARED_SHMINFO, -1, 1, 0),
  SegmentTriggers (segment_id),
  SegmentConfig ()
{
    SegmentConfig.SetVirtualSegmentID (segment_id);
}

//--------------------------------------------------------------------
// Destruct the SegmentId.
//--------------------------------------------------------------------
EV_SegmentObj::
~EV_SegmentObj()
  
{
}


//--------------------------------------------------------------------
// Set the contents of the SegmentUserAndMux pgid, and the UserPgidToMuxPgid
// lookup array.
//--------------------------------------------------------------------
void EV_SegmentObj::
SetUserAndMuxPins(const EV_Pgid& user_and_mux_pins, IntArray* user_to_mux)
  
{
  SegmentUserAndMuxPins = user_and_mux_pins;

  if (user_to_mux != NULL)
    {
      int lookup_size = user_to_mux->LargestDefined() +1;
      int* lookup = user_to_mux->GetArray();
      UserPgidToMuxPgid.PreSize(lookup_size);
      int* local_lookup = UserPgidToMuxPgid.GetArray();
      memcpy(local_lookup, lookup, lookup_size*sizeof(int));
    }
}

//--------------------------------------------------------------------
// Add triggers to segments using segment config
//--------------------------------------------------------------------
void EV_SegmentObj::
AddSegmentTriggerBrds(ev_SegmentConfig &config)
{
    if (SegmentConfig != config) {
	SegmentConfig = config;
	// Send segment config to segment triggers to determine 
	// which boards are for which triggers.
	// Then send the triggers down to the tpa.
	SegmentTriggers.AddSegmentTriggerBrds (SegmentConfig);
    }
}


//--------------------------------------------------------------------
// Get TR channel resource
//--------------------------------------------------------------------
int32 EV_SegmentObj::
GetTRChan()
{
    return SegmentTriggers.GetTrigChan (EVST_TRTrigBrd);
}


// //--------------------------------------------------------------------
// // Get trigger channel for the given trigger type
// //--------------------------------------------------------------------
// int32 EV_SegmentObj::
// GetTriggerChannel(evST_trigger_type_t trig_type)
// {
//     return SegmentTriggers.GetTriggerChannel (trig_type);
// }


//--------------------------------------------------------------------
// Returns the SegmentConfig object for current Segment
// Use AddSegmentTriggerBrds () to define the SegmentConfig object
//--------------------------------------------------------------------
const ev_SegmentConfig &EV_SegmentObj::
GetSegmentConfig () const
{
    return SegmentConfig;
}


/* ***************************************************************************** */


void EV_CompressedCountArray::
Init()
{
    int nsites = (EV_CURTP -> GetLoadedSites().NumberOfSites());
    Size = nsites + 2;		/* one for major, one for minor */
}

EV_CompressedCountArray::
EV_CompressedCountArray() : NumIds(0), Size(0), Arr(BASE_SHMINFO, 0, 32)
{
}

EV_CompressedCountArray::
EV_CompressedCountArray(const EV_CompressedCountArray &other) : NumIds(other.NumIds), Arr(other.Arr, BASE_SHMINFO)
{
}

EV_CompressedCountArray::
~EV_CompressedCountArray()
{
    NumIds = 0;
}

EV_CompressedCountArray &EV_CompressedCountArray::
operator = (const EV_CompressedCountArray &other)
{
    NumIds = other.NumIds;
    Arr = other.Arr;
    return *this;
}

void EV_CompressedCountArray::
ClearCounts()
{
    NumIds = 0;
    Arr.Zap();
    if (Size < 1) Init();
}
int EV_CompressedCountArray::
NumCounts() const
{
    return NumIds;
}

int EV_CompressedCountArray::
GetMajor(int index) const
{
    if (Size < 1) ((EV_CompressedCountArray *) this) -> Init();
    if ((index >= 0) && (index < NumIds)) {
    	int *arr = Arr.GetArray();
	return arr[index * Size];
    }
    return -1;
}

int EV_CompressedCountArray::
GetMinor(int index) const
{
    if (Size < 1) ((EV_CompressedCountArray *) this) -> Init();
    if ((index >= 0) && (index < NumIds)) {
    	int *arr = Arr.GetArray();
	return arr[(index * Size) + 1];
    }
    return 0;
}

int32 EV_CompressedCountArray::
GetCounts(int index, ev_SiteNumber site) const
{
    if (Size < 1) ((EV_CompressedCountArray *) this) -> Init();
    if ((index >= 0) && (index < NumIds)) {
    	int *arr = Arr.GetArray();
	return arr[(index * Size) + site + 1];
    }
    return 0;
}


/* ***************************************************************************** */

EV_CompressedBaseSymbolArray::
EV_CompressedBaseSymbolArray() : NumObjs(0), Handles(BASE_SHMINFO, -1, 32), Objs(BASE_SHMINFO, 32)
{
}

EV_CompressedBaseSymbolArray::
EV_CompressedBaseSymbolArray(const EV_CompressedBaseSymbolArray &other) : NumObjs(other.NumObjs),
		Handles(other.Handles, BASE_SHMINFO), Objs(other.Objs, BASE_SHMINFO)
{
}

EV_CompressedBaseSymbolArray::
~EV_CompressedBaseSymbolArray()
{
}

EV_CompressedBaseSymbolArray &EV_CompressedBaseSymbolArray::
operator = (const EV_CompressedBaseSymbolArray &other)
{
    NumObjs = other.NumObjs;
    Handles = other.Handles;
    Objs = other.Objs;
    return *this;
}

extern "C"
{
int ev_CBSSearch(const void *from, const void *to)
{
    int aa = *((int *)from);
    int bb = *((int *)to);
    return aa - bb;
}
}       /* extern "C" */

int EV_CompressedBaseSymbolArray::
FindHandle(int handle) const
{
    if (NumObjs > 1) {
	int *arr = Handles.GetArray();
    	int *pos = (int *)bsearch(&handle, arr, NumObjs, sizeof(int), ev_CBSSearch);
	if (pos != NULL) {
	    int ret = pos - arr;
	    while ((ret > 0) && (arr[ret - 1] == handle))
		ret--;
	    return ret;
	}
    }
    else if ((NumObjs == 1) && (Handles[0] == handle))
	return 0;
    return -1;
}

int EV_CompressedBaseSymbolArray::
NumHandles(int handle) const
{
    int index = FindHandle(handle);
    if (index >= 0) {
	int num = 0;
	while ((index < NumObjs) && (Handles[index] == handle)) {
	    num++;
	    index++;
	}
	return num;
    }
    return 0;
}

BaseSymbol *EV_CompressedBaseSymbolArray::
GetEntry(int handle, int num) const
{
    int index = FindHandle(handle);
    if (index >= 0) {
	int real_index = index + num;
	if ((real_index >= 0) && (real_index < NumObjs) && (Handles[real_index] == handle))
	    return Objs[real_index].dref();
    }
    return NULL;
}

int EV_CompressedBaseSymbolArray::
NumEntries() const
{
    return NumObjs;
}

BaseSymbol *EV_CompressedBaseSymbolArray::
GetEntryInfo(int index, int &handle) const
{
    if ((index >= 0) && (index < NumObjs)) {
	handle = Handles[index];
	return Objs[index].dref();
    }
    handle = -1;
    return NULL;
}


