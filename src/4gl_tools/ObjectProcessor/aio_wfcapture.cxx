#include <stdio.h>
// #include "aio.hxx"
// #include "include/object_load.hxx"
// #include "aio.tab.h"
// #include "CodedString.hxx"
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/WaveformCapture.h"
#include "include/WFCapture.hxx"
#include <string.h>

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetWaveformCapture function (which takes a WaveformCapture BaseSymbol object as input and
// outputs a ProgramData::WaveformCapture object) with the central dispatcher.
std::shared_ptr<ProgramData::WaveformCapture> GetWaveformCapture(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerWaveformCapture(EV_WFCAPTURE, GetWaveformCapture);
    const string mergePrefix = "EVW_Merge_";
}

void BaseSymbolLoadVisitor::visit(const ProgramData::WaveformCapture& programDataWFCapture)
{
    if (object->GetType() != EV_WFCAPTURE)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EVW_WFCapture* waveformCapture = static_cast<EVW_WFCapture*>(object);

    if (waveformCapture == nullptr || waveformCapture->IsLoaded())
        return;

    waveformCapture->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataWFCapture, waveformCapture);

    int index = 0;
    for (auto&& pinRow : programDataWFCapture.pinsRows)
    {
        if (!pinRow)
            continue;

        waveformCapture->InsertRow(index);

        if (pinRow->pins)
            waveformCapture->SetPins(index, pinRow->pins->c_str());

        if (pinRow->bus)
            waveformCapture->SetBusEnable(index, *pinRow->bus);

        if (pinRow->merge)
        {
            string      str   = mergePrefix + to_string(pinRow->merge.value());
            const char* merge = str.c_str();
            if (strcmp(merge, evW_Merge_Type_String(EVW_Merge_Unmerged)) == 0)
                waveformCapture->SetMergeRows(index, EVW_Merge_Unmerged);
            else if (strcmp(merge, evW_Merge_Type_String(EVW_Merge_DriveCompare)) == 0)
                waveformCapture->SetMergeRows(index, EVW_Merge_DriveCompare);
            else if (strcmp(merge, evW_Merge_Type_String(EVW_Merge_DriveResponse)) == 0)
                waveformCapture->SetMergeRows(index, EVW_Merge_DriveResponse);
            else if (strcmp(merge, evW_Merge_Type_String(EVW_Merge_CompareResponse)) == 0)
                waveformCapture->SetMergeRows(index, EVW_Merge_CompareResponse);
            else if (strcmp(merge, evW_Merge_Type_String(EVW_Merge_All)) == 0)
                waveformCapture->SetMergeRows(index, EVW_Merge_All);
            else
                waveformCapture->SetMergeRows(index, EVW_Merge_Unmerged);
        }
        else
            waveformCapture->SetMergeRows(index, EVW_Merge_DriveCompare);

        if (pinRow->enable)
            waveformCapture->SetRowEnable(index, *pinRow->enable);

        if (pinRow->driveEnable)
            waveformCapture->SetDriveEnable(index, *pinRow->driveEnable);

        if (pinRow->responseEnable)
            waveformCapture->SetResponseEnable(index, *pinRow->responseEnable);
        else
            // if no set, default to false since it is defaulted to true in EVw_WFCaptureRow class
            waveformCapture->SetResponseEnable(index, false);

        if (pinRow->scopeEnable)
            waveformCapture->SetScopeEnable(index, *pinRow->scopeEnable);

        if (pinRow->driveSize)
            waveformCapture->SetDriveRowSize(index, *pinRow->driveSize);

        if (pinRow->responseSize)
            waveformCapture->SetResponseRowSize(index, *pinRow->responseSize);

        if (pinRow->scopeSize)
            waveformCapture->SetScopeRowSize(index, *pinRow->scopeSize);

        if (pinRow->responseVoh)
            waveformCapture->SetResponseVOH(index, pinRow->responseVoh->c_str());

        if (pinRow->responseVol)
            waveformCapture->SetResponseVOL(index, pinRow->responseVol->c_str());

        if (pinRow->scopeHigh)
            waveformCapture->SetScopeHighLevel(index, pinRow->scopeHigh->c_str());

        if (pinRow->scopeLow)
            waveformCapture->SetScopeLowLevel(index, pinRow->scopeLow->c_str());

        ++index;
    }

    if (programDataWFCapture.start)
        waveformCapture->SetStart(programDataWFCapture.start->c_str());

    if (programDataWFCapture.stop)
        waveformCapture->SetStop(programDataWFCapture.stop->c_str());

    if (programDataWFCapture.resolution)
        waveformCapture->SetResolution(programDataWFCapture.resolution->c_str());

    if (programDataWFCapture.steps)
        waveformCapture->SetVoltageSteps(programDataWFCapture.steps->c_str());

    if (programDataWFCapture.resultDatalog)
    {
        std::string datalog = programDataWFCapture.resultDatalog.value();
        char*       temp    = (char*)malloc(programDataWFCapture.resultDatalog.value().length() + 1);
        strcpy(temp, programDataWFCapture.resultDatalog->c_str());
        EVW_WFDataLog* Dlog = new (BASE_SHMINFO) EVW_WFDataLog(temp);
        waveformCapture->SetResultDatalog(Dlog);
        free(temp);
    }

    if (programDataWFCapture.onContinuousFunctionCall)
    {
        BaseSymbol* obj = GetReferencedObject(*programDataWFCapture.onContinuousFunctionCall);
        waveformCapture->SetOnContinuousFunctionCall((UTL_FunctionCall*)obj);
    }
}

std::shared_ptr<ProgramData::WaveformCapture> GetWaveformCapture(const BaseSymbol* object)
{
    tr_check_shm_sem_c                            CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::WaveformCapture> rval = std::shared_ptr<ProgramData::WaveformCapture>(new ProgramData::WaveformCapture());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_WFCAPTURE)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    const EVW_WFCapture* wfCapture = static_cast<const EVW_WFCapture*>(object);

    int numRows = const_cast<EVW_WFCapture*>(wfCapture)->NumRows();
    for (int ii = 0; ii < numRows; ++ii)
    {
        ProgramData::WaveformCapture_PinsRow dataPinRow;
        const EVw_WFCaptureRow*              captureRow = const_cast<EVW_WFCapture*>(wfCapture)->GetRow(ii);

        const Expr* pinsExpr = const_cast<EVw_WFCaptureRow*>(captureRow)->GetPins();
        if (pinsExpr)
            dataPinRow.pins = pinsExpr->GetString();

        dataPinRow.bus = const_cast<EVw_WFCaptureRow*>(captureRow)->GetBusEnable();

        evW_Merge_Type merge = const_cast<EVw_WFCaptureRow*>(captureRow)->GetMergeRows();
        if (merge != EVW_Merge_DriveCompare)
        {
            std::string str = evW_Merge_Type_String(merge);
            if (str.find(mergePrefix) == 0) // remove prefix
                str = str.substr(mergePrefix.size());
            dataPinRow.merge = str;

        }

        dataPinRow.enable = const_cast<EVw_WFCaptureRow*>(captureRow)->GetRowEnable();

        dataPinRow.driveEnable = const_cast<EVw_WFCaptureRow*>(captureRow)->GetDriveEnable();

        dataPinRow.responseEnable = const_cast<EVw_WFCaptureRow*>(captureRow)->GetResponseEnable();

        dataPinRow.scopeEnable = const_cast<EVw_WFCaptureRow*>(captureRow)->GetScopeEnable();

        dataPinRow.driveSize = const_cast<EVw_WFCaptureRow*>(captureRow)->GetDriveRowSize();

        dataPinRow.responseSize = const_cast<EVw_WFCaptureRow*>(captureRow)->GetResponseRowSize();

        dataPinRow.scopeSize = const_cast<EVw_WFCaptureRow*>(captureRow)->GetScopeRowSize();

        const Expr* vohExpr = const_cast<EVw_WFCaptureRow*>(captureRow)->GetResponseVOH();
        if (vohExpr && !vohExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            dataPinRow.responseVoh = vohExpr->GetString();

        const Expr* volExpr = const_cast<EVw_WFCaptureRow*>(captureRow)->GetResponseVOL();
        if (volExpr && !volExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            dataPinRow.responseVol = volExpr->GetString();

        const Expr* scopeHighExpr = const_cast<EVw_WFCaptureRow*>(captureRow)->GetScopeHighLevel();
        if (scopeHighExpr && !scopeHighExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            dataPinRow.scopeHigh = scopeHighExpr->GetString();

        const Expr* scopeLowExpr = const_cast<EVw_WFCaptureRow*>(captureRow)->GetScopeLowLevel();
        if (scopeLowExpr && !scopeLowExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            dataPinRow.scopeLow = scopeLowExpr->GetString();

        rval->pinsRows.push_back(dataPinRow);
    }

    const Expr* startExpr = const_cast<EVW_WFCapture*>(wfCapture)->GetStart();
    if (startExpr && !startExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        rval->start = startExpr->GetString();

    const Expr* stopExpr = const_cast<EVW_WFCapture*>(wfCapture)->GetStop();
    if (stopExpr && !stopExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        rval->stop = stopExpr->GetString();

    const Expr* resolutionExpr = const_cast<EVW_WFCapture*>(wfCapture)->GetResolution();
    if (resolutionExpr && !resolutionExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        rval->resolution = resolutionExpr->GetString();

    const Expr* stepsExpr = const_cast<EVW_WFCapture*>(wfCapture)->GetVoltageSteps();
    if (stepsExpr && !stepsExpr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        rval->steps = stepsExpr->GetString();

    const EVW_WFDataLog* resultDatalogExpr = const_cast<EVW_WFCapture*>(wfCapture)->GetResultDatalog();
    if (resultDatalogExpr && resultDatalogExpr->GetName())
        rval->resultDatalog = resultDatalogExpr->GetName();

    UTL_FunctionCall* onContFuncCall = const_cast<EVW_WFCapture*>(wfCapture)->GetOnContinuousFunctionCall();
    if (onContFuncCall != NULL && onContFuncCall->GetName() != NULL)
        rval->onContinuousFunctionCall->name = onContFuncCall->GetName();

    return rval;
}
#ifdef LEGACY_ASCII

#define SIMULATE_ROW  0
#define CAPTURE_ROW   1
#define SCOPE_ROW     2

boolean EVA_WFCapture::
Load()
{

    throw std::runtime_error(__PRETTY_FUNCTION__);

  
  if (GetShmAddr() != NULL)
    return TRUE;
  
    EVW_WFCapture* wfc = NULL;
  EVResource evr(EV_WFCAPTURE);		/* used for error messages */
  
    if (GetName() != NULL)
    {
        EVW_WFCapture* an_obj = (EVW_WFCapture*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;
      
      boolean request = FALSE;
      boolean overlay = FALSE;
      InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
	{
            an_obj->Destruct(TRUE); // LTXtr11686 - add new overlay flag
            an_obj = new (BASE_SHMINFO) EVW_WFCapture(GetName());
            if (iov)
                iov->set_internal_value(an_obj);
	} // if request overlay and do overlay
      
        if (iov)
            delete iov;
      an_obj->ResetOverlay();
        if (an_obj->IsLoaded())
            return TRUE;
      an_obj->SetLoaded();
        if (request && !overlay)
            return TRUE;
      wfc = an_obj;
    }
  else 
    {
        wfc = new (BASE_SHMINFO) EVW_WFCapture();
    }
  SetShmAddr(wfc);
  
  if (GetAioPath() != NULL)
        wfc->PutAioPathName(GetAioPath());
  if (GetAioFile() != NULL)
        wfc->PutAioFileName(GetAioFile());
  
  CodedString buf;
    if (GetComment() != NULL)
    {
        wfc->PutComment(buf.GetDecodeString(GetComment()));
  }
    if (GetFlavorFilter() != NULL)
        wfc->PutFlavorFilter(GetFlavorFilter());

    Expr* ee = NULL;

  /// Detect legacy wfcapture syntax load
  /// take legacy values collected and convert to WFC II format
    if (old_syntax_flag == 1)
    {
      wfc->InsertRow(SIMULATE_ROW);
      
      if (Vol != NULL)
	{  // fix consistency in read/write from/to *.eva (SPR -1742) (4-18-95) J.Yeung
            if (Vol->GetString())
                wfc->SetResponseVOL(SIMULATE_ROW, Vol->GetString());
	}
      
      if (Voh != NULL) 
	{  // fix consistency in read/write from/to *.eva (SPR -1742) (4-18-95) J.Yeung
            if (Voh->GetString())
                wfc->SetResponseVOH(SIMULATE_ROW, Voh->GetString());
	}
      
      if (Simulate != NULL) // make a simulate row
	{
            wfc->SetPins(SIMULATE_ROW, Simulate->GetString());
	  wfc->SetRowEnable(SIMULATE_ROW, TRUE);
	  wfc->SetDriveEnable(SIMULATE_ROW, TRUE);
	  wfc->SetResponseEnable(SIMULATE_ROW, FALSE);
            wfc->SetScopeEnable(SIMULATE_ROW, FALSE);
	}
      
      if (Capture != NULL) // make a capture row
	{
            wfc->InsertRow(CAPTURE_ROW);
            wfc->SetPins(CAPTURE_ROW, Capture->GetString());
	  wfc->SetRowEnable(CAPTURE_ROW, TRUE);
	  wfc->SetDriveEnable(CAPTURE_ROW, FALSE);
	  wfc->SetResponseEnable(CAPTURE_ROW, TRUE);
            wfc->SetScopeEnable(CAPTURE_ROW, FALSE);
	}

        if (NumScopeGroups > 0) // unpack, convert scope rows
	{
            EVA_Expr* eve = NULL;
            int       sgr = 0, nsgr = NumScopeGroups;
            for (sgr = 0; sgr < nsgr; sgr++)
            {
                wfc->InsertRow(SCOPE_ROW + sgr);
	      eve = ScopeLogPins[sgr];
                if (eve)
                    wfc->SetPins(SCOPE_ROW + sgr, eve->GetString());
                wfc->SetRowEnable(SCOPE_ROW + sgr, TRUE);
                wfc->SetDriveEnable(SCOPE_ROW + sgr, FALSE);
                wfc->SetResponseEnable(SCOPE_ROW + sgr, FALSE);
                wfc->SetScopeEnable(SCOPE_ROW + sgr, TRUE);
	      eve = ScopeHighestLevels[sgr];
                if (eve)
                    wfc->SetScopeHighLevel(SCOPE_ROW + sgr, eve->GetString());
	      eve = ScopeLowestLevels[sgr];
                if (eve)
                    wfc->SetScopeLowLevel(SCOPE_ROW + sgr, eve->GetString());
	    }
	}

      if (Resolution != NULL)
	{
            if (Resolution->GetString())
                wfc->SetResolution(Resolution->GetString());
	}

      if (Start != NULL)
	{
            if (Start->GetString())
                wfc->SetStart(Start->GetString());
	}
      
      if (End != NULL) 
	{
            if (End->GetString())
                wfc->SetStop(End->GetString());
	}
      
      // for ScopeTool... 02/01/2000 D.Lilga
      if (ScopeVoltSteps != NULL) 
	{
            if (ScopeVoltSteps->GetString())
                wfc->SetVoltageSteps(ScopeVoltSteps->GetString());
	}
      
      if (ResultDatalog != NULL) 
	{
            EVW_WFDataLog* Dlog = (EVW_WFDataLog*)TR_FindSymbol(ResultDatalog, EV_WFC_TABLE);
	  if (Dlog == NULL)
	    {
                Dlog = new (BASE_SHMINFO) EVW_WFDataLog(ResultDatalog, 0, NULL, NULL, NULL);
	      wfc->SetResultDatalog(Dlog);
	    }
	}
      /* End of Addition */
      
      // not used anymore
      //  if (display_cap >= 0)
      //    wfc->SetSortPref(evW_sort_preferences(display_cap));
  }
  else // WFC II
    {
      // Global GUI Interface
      
      wfc->SetReferenceSegment(irefseg);
      wfc->SetStart(istart);
      wfc->SetStop(istop);
      wfc->SetResolution(ires);
      wfc->SetVoltageSteps(ivstep);

      if (ioncontfc.IsValid()) 
         {
           ioncontfc.SetOperationFlag(); /*mark the object to be loaded */
            UTL_FunctionCall* sym = (UTL_FunctionCall*)ioncontfc.GetObjAndLoad();
           if (sym == NULL)
                sym = (UTL_FunctionCall*)ioncontfc.GetForwardRef();
           wfc->SetOnContinuousFunctionCall(sym);
         }

        if (iwfdlg != NULL) // these objects dont get saved...
	{
            EVW_WFDataLog* Dlog = (EVW_WFDataLog*)TR_FindSymbol(iwfdlg, EV_WFC_TABLE);
	  if (Dlog == NULL)
	    {
                Dlog = new (BASE_SHMINFO) EVW_WFDataLog(iwfdlg, 0, NULL, NULL, NULL);
	      wfc->SetResultDatalog(Dlog);
	    }
	}
      
        EVA_WFCSetupRow* rowx = NULL; // unpack rows
      int nn = 0, num = iRow.get_last();
        for (nn = 0; nn <= num; nn++)
	{
            rowx = (EVA_WFCSetupRow*)GetRow(nn);
            if (rowx)
                rowx->Load(wfc, nn);
        }
    }

    return TRUE;
}


void EVW_WFCapture::
    Save__vtl(FILE* parent_file_ptr, int indent)
{

    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);
  
    EVResource KeyWord(EV_KEYWORD);
  EVResource WFKey(EV_WFCAPTURE);
  
    const char* name_str     = GetName();
    FILE*       obj_file_ptr = NULL;
  /* first, save the fields associated with base symbol */
  SaveCommonFields(parent_file_ptr, indent, &obj_file_ptr);
  
  if (obj_file_ptr == NULL)
    return;
  
  /* second, save the specific object's fields */
    fprintf(obj_file_ptr, "%s%s %s {\n", EV_NS(Indent(indent)),
	  EV_NS(ev_GetAsciiTypeStr(GetType())),
	  EV_NS((name_str != NULL ? name_str : "")));
  CodedString buf;
    const char* comment = BaseSymbol::GetComment();
  if (comment != NULL)
        fprintf(obj_file_ptr, "%s  %s = \"%s\";\n", EV_NS(Indent(indent)),
                EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
	     EV_NS(buf.GetEncodeString(comment)));
  if (GetFlavorFilter() != NULL)
        fprintf(obj_file_ptr, "%s  %s = \"%s\";\n", EV_NS(Indent(indent)),
                EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)), EV_NS(GetFlavorFilter()));

  /// globals first
    Expr* ee = NULL;
  
  ee = GetStart();
  if ((ee != NULL) && (!ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))) 
    {
        if (ee->GetString())
            fprintf(obj_file_ptr, "%s  %s \"%s\";\n",
		EV_NS(Indent(indent)),
                    EV_NS(MAKE_KEYWORD(EVA_START)),
		EV_NS(ee->GetString()));
    }
  
  ee = GetStop();
  if ((ee != NULL) && (!ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))) 
    {
        if (ee->GetString())
            fprintf(obj_file_ptr, "%s  %s \"%s\";\n",
		EV_NS(Indent(indent)),
                    EV_NS(MAKE_KEYWORD(EVA_STOP)),
		EV_NS(ee->GetString()));
    }
  
  ee = GetResolution();
  if ((ee != NULL) && (!ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))) 
    {
        if (ee->GetString())
            fprintf(obj_file_ptr, "%s  %s \"%s\";\n",
		EV_NS(Indent(indent)),
                    EV_NS(MAKE_KEYWORD(EVA_RESOLUTION)),
		EV_NS(ee->GetString()));
    }
  
  ee = GetVoltageSteps();
  if ((ee != NULL) && (!ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))) 
    {
        if (ee->GetString())
            fprintf(obj_file_ptr, "%s  %s \"%s\";\n",
		EV_NS(Indent(indent)),
                    EV_NS(MAKE_KEYWORD(EVA_STEPS)),
		EV_NS(ee->GetString()));
    }
  
    UTL_FunctionCall* oncontfc = GetOnContinuousFunctionCall();
    if (oncontfc != NULL)
    {
        if (oncontfc->GetName() != NULL)
        {
            fprintf(obj_file_ptr, "%s  %s %s;\n", 
                    EV_NS(Indent(indent)),
                    EV_NS(MAKE_KEYWORD(EVA_ONCONTFC)),
                    EV_NS(oncontfc->GetName()));
        }
    }

    EVW_WFDataLog* datalog = GetResultDatalog();
  if (datalog)
    {
        if (datalog->GetName())
	{
            fprintf(obj_file_ptr, "%s  %s \"%s\";\n",
		  EV_NS(Indent(indent)),
                    EV_NS(MAKE_KEYWORD(EVA_RESWFD)),
                    EV_NS(datalog->GetName()));
	}
    }
  
  /// the local rows
  boolean flag = FALSE;
  evW_Merge_Type merger = EVW_Merge_Unmerged;
  int row_size = 0, row = 0, rows = NumRows();
    for (row = 0; row < rows; row++)
    {
        ee = GetPins(row);
        fprintf(obj_file_ptr, "%s  %s \"%s\" {\n",
		EV_NS(Indent(indent)),
                EV_NS(MAKE_KEYWORD(EVA_PINS_USED)),
                EV_NS(ee->GetString()));

        flag = GetRowEnable(row);
        if (flag)
            fprintf(obj_file_ptr, "%s%s %s;\n",
                    EV_NS(Indent(indent + 1)),
                    EV_NS(MAKE_KEYWORD(EVA_ENABLE)),
                    MAKE_BOOL_STR(flag));

        flag = GetBusEnable(row);
        if (flag)
            fprintf(obj_file_ptr, "%s%s %s;\n",
                    EV_NS(Indent(indent + 1)),
                    EV_NS(MAKE_KEYWORD(EVA_BUS)),
                    MAKE_BOOL_STR(flag));

        merger = GetMergeRows(row);
        if (merger != EVW_Merge_DriveCompare)
            fprintf(obj_file_ptr, "%s%s %s;\n",
                    EV_NS(Indent(indent + 1)),
                    EV_NS(MAKE_KEYWORD(EVA_MERGE)),
                    evW_Merge_Type_String(merger));

        flag = GetDriveEnable(row);
        if (flag)
            fprintf(obj_file_ptr, "%s%s %s;\n",
                    EV_NS(Indent(indent + 1)),
                    EV_NS(MAKE_KEYWORD(EVA_DENABLE)),
                    MAKE_BOOL_STR(flag));

        row_size = GetDriveRowSize(row);
        if (row_size > 0)
            fprintf(obj_file_ptr, "%s%s \"%d\";\n",
                    EV_NS(Indent(indent + 1)),
                    EV_NS(MAKE_KEYWORD(EVA_DSIZE)),
                    row_size);

        flag = GetResponseEnable(row);
        if (flag)
            fprintf(obj_file_ptr, "%s%s %s;\n",
                    EV_NS(Indent(indent + 1)),
                    EV_NS(MAKE_KEYWORD(EVA_RENABLE)),
                    MAKE_BOOL_STR(flag));

        row_size = GetResponseRowSize(row);
        if (row_size > 0)
            fprintf(obj_file_ptr, "%s%s \"%d\";\n",
                    EV_NS(Indent(indent + 1)),
                    EV_NS(MAKE_KEYWORD(EVA_RSIZE)),
                    row_size);

        ee = GetResponseVOH(row);
        if ((ee != NULL) && (!ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE)))
        {
            if (ee->GetString())
                fprintf(obj_file_ptr, "%s%s \"%s\";\n",
                        EV_NS(Indent(indent + 1)),
                        EV_NS(MAKE_KEYWORD(EVA_RESPVOH)),
                        EV_NS(ee->GetString()));
        }

        ee = GetResponseVOL(row);
        if ((ee != NULL) && (!ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE)))
        {
            if (ee->GetString())
                fprintf(obj_file_ptr, "%s%s \"%s\";\n",
                        EV_NS(Indent(indent + 1)),
                        EV_NS(MAKE_KEYWORD(EVA_RESPVOL)),
                        EV_NS(ee->GetString()));
        }

        flag = GetScopeEnable(row);
        if (flag)
            fprintf(obj_file_ptr, "%s%s %s;\n",
                    EV_NS(Indent(indent + 1)),
                    EV_NS(MAKE_KEYWORD(EVA_SENABLE)),
                    MAKE_BOOL_STR(flag));

        row_size = GetScopeRowSize(row);
        if (row_size > 0)
            fprintf(obj_file_ptr, "%s%s \"%d\";\n",
                    EV_NS(Indent(indent + 1)),
                    EV_NS(MAKE_KEYWORD(EVA_SSIZE)),
                    row_size);

        ee = GetScopeHighLevel(row);
        if ((ee != NULL) && (!ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE)))
        {
            if (ee->GetString())
                fprintf(obj_file_ptr, "%s%s \"%s\";\n",
                        EV_NS(Indent(indent + 1)),
                        EV_NS(MAKE_KEYWORD(EVA_SCPEHI)),
                        EV_NS(ee->GetString()));
        }

        ee = GetScopeLowLevel(row);
        if ((ee != NULL) && (!ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE)))
        {
            if (ee->GetString())
                fprintf(obj_file_ptr, "%s%s \"%s\";\n",
                        EV_NS(Indent(indent + 1)),
                        EV_NS(MAKE_KEYWORD(EVA_SCPELO)),
                        EV_NS(ee->GetString()));
        }

        fprintf(obj_file_ptr, "%s  }\n", EV_NS(Indent(indent))); // end row
    }

    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
}

boolean EVA_WFCSetupRow::Load(EVW_WFCapture* wfc_object, int the_row)
{

    if (wfc_object == NULL)
        return FALSE;

    wfc_object->InsertRow(the_row);
    wfc_object->SetPins(the_row, ipins);
    wfc_object->SetResponseVOL(the_row, irvol);
    wfc_object->SetResponseVOH(the_row, irvoh);
    wfc_object->SetScopeLowLevel(the_row, islo);
    wfc_object->SetScopeHighLevel(the_row, ishi);
    wfc_object->SetRowEnable(the_row, ienable);
    wfc_object->SetBusEnable(the_row, ibus);
    wfc_object->SetDriveEnable(the_row, idenable);
    wfc_object->SetResponseEnable(the_row, irenable);
    wfc_object->SetScopeEnable(the_row, isenable);
    wfc_object->SetDriveRowSize(the_row, idsize);
    wfc_object->SetResponseRowSize(the_row, irsize);
    wfc_object->SetScopeRowSize(the_row, issize);

  //set strings for new merge options and translate old bool values 
    if (imerge == NULL)
        wfc_object->SetMergeRows(the_row, EVW_Merge_DriveCompare);
    else if (strcmp(imerge, evW_Merge_Type_String(EVW_Merge_Unmerged)) == 0)
        wfc_object->SetMergeRows(the_row, EVW_Merge_Unmerged);
    else if (strcmp(imerge, evW_Merge_Type_String(EVW_Merge_DriveCompare)) == 0)
        wfc_object->SetMergeRows(the_row, EVW_Merge_DriveCompare);
    else if (strcmp(imerge, evW_Merge_Type_String(EVW_Merge_DriveResponse)) == 0)
        wfc_object->SetMergeRows(the_row, EVW_Merge_DriveResponse);
    else if (strcmp(imerge, evW_Merge_Type_String(EVW_Merge_CompareResponse)) == 0)
        wfc_object->SetMergeRows(the_row, EVW_Merge_CompareResponse);
    else if (strcmp(imerge, evW_Merge_Type_String(EVW_Merge_All)) == 0)
        wfc_object->SetMergeRows(the_row, EVW_Merge_All);
    else if (strcmp(imerge, "True") == 0)
        wfc_object->SetMergeRows(the_row, EVW_Merge_DriveCompare);
    else if (strcmp(imerge, "False") == 0)
        wfc_object->SetMergeRows(the_row, EVW_Merge_Unmerged);
    else
        wfc_object->SetMergeRows(the_row, EVW_Merge_Unmerged);


    return TRUE;
}
#endif
