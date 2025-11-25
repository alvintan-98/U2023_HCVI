//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Fannie Ho
// Module: aio_bin.cxx
// Created: Jan 18, 1995
// Description:
//
// HISTORY:
//   07-16-97  RST  Adding Region Timer.


// #include "CodedString.hxx"
// #include <memory.h>
// #include <aio.hxx>
// #include "include/object_load.hxx"
// #include <aio.tab.h>
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/Bin.h"
#include "program_data/BinMap.h"
#include "include/Bin.hxx"
#include "include/TestProg.hxx"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetBin function (which takes a Bin BaseSymbol object as input and
// outputs a ProgramData::Bin object) with the central dispatcher.
std::shared_ptr<ProgramData::Bin>    GetBin(const BaseSymbol* object);
std::shared_ptr<ProgramData::BinMap> GetBinMap(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerBin(EV_BIN, GetBin);
    RegisterFactoryFunction registerBinMap(EV_BIN_MAP, GetBinMap);
}

void BaseSymbolLoadVisitor::visit(const ProgramData::Bin& programDataObject)
{
    if (object->GetType() != EV_BIN)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EVO_Bin* bin = static_cast<EVO_Bin*>(object);

    if (bin == nullptr)
        return;

    bin->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataObject, object);

    if (programDataObject.number)
        bin->PutSoftBinNumber(*programDataObject.number);

    if (programDataObject.maxCount)
        bin->PutMaxCount(*programDataObject.maxCount);

    if (programDataObject.checkOverFlow)
        bin->SetOverFlow(*programDataObject.checkOverFlow);

    // default is EVB_FAIL
    if (programDataObject.result && *programDataObject.result == true)
        bin->SetBinType(EVB_PASS);
    else
        bin->SetBinType(EVB_FAIL);

    if (programDataObject.color)
        bin->PutXColorMapIndex(*programDataObject.color);
}

std::shared_ptr<ProgramData::Bin> GetBin(const BaseSymbol* object)
{
    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);
    // don't save if NullBin
    const EVO_Bin* bin = static_cast<const EVO_Bin*>(object);
    if (!bin->GetEditable())
        return nullptr;

    std::shared_ptr<ProgramData::Bin> rval = std::shared_ptr<ProgramData::Bin>(new ProgramData::Bin());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_BIN)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    int number = bin->GetSoftBinNumber();
    if (number >= 0)
        rval->number = number;

    rval->result = (bin->GetBinType() == EVB_PASS);

    int maxCount = bin->GetMaxCount();
    if (maxCount != INT_MAX)
        rval->maxCount = maxCount;

    rval->checkOverFlow = bin->GetOverFlow();

    int color = bin->GetXColorMapIndex();
    if (color >= 0)
        rval->color = color;

    return rval;
}

void BaseSymbolLoadVisitor::visit(const ProgramData::BinMap& programDataObject)
{
    if (object->GetType() != EV_BIN_MAP)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EVO_BinMap* binMap = static_cast<EVO_BinMap*>(object);

    if (binMap == nullptr)
        return;

    // This will only happen when overlaying the active object
    bool restoreActive = (object == EV_CURTP->GetActiveBinMap());

    binMap->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataObject, object);

    for (const ProgramData::Field<ProgramData::BinMap_BinNumber>& binNumberField : programDataObject.binMap)
    {
        if (binNumberField)
        {
            const ProgramData::BinMap_BinNumber& binNumber = *binNumberField;
            if (binNumber.bin)
            {
                const EVO_Bin* bin = static_cast<const EVO_Bin*>(GetReferencedObject(*binNumber.bin));
                if (bin)
                    binMap->AddHWBin(*bin, binNumber.hwBinNumber.value_or(-1));
            }
        }
    }
    if (restoreActive)
        EV_CURTP->SetActiveBinMap(binMap);
}

std::shared_ptr<ProgramData::BinMap> GetBinMap(const BaseSymbol* object)
{
    tr_check_shm_sem_c                   CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::BinMap> rval = std::shared_ptr<ProgramData::BinMap>(new ProgramData::BinMap());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_BIN_MAP)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    const EVO_BinMap* binMap       = static_cast<const EVO_BinMap*>(object);
    int               numBinNumber = binMap->GetNumBins();
    for (int ii = 0; ii < numBinNumber; ii++)
    {
        EVO_Bin* bin = binMap->GetBin(ii);
        if (bin)
        {
            ProgramData::BinMap_BinNumber binNumber;
            ProgramData::ObjectReference  binReference = GetReferenceToBaseSymbol(bin);
            if (binReference.unisonType && *binReference.unisonType == ProgramData::UnisonType::Bin)
                binNumber.bin = static_cast<ProgramData::Bin_Reference*>(&binReference);
            binNumber.hwBinNumber = binMap->GetHWBin(*bin);
            rval->binMap.push_back(binNumber);
        }
    }
    return rval;
}

#ifdef LEGACY_ASCII

boolean EVA_NewBin::
Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);
    CodedString	buf;

    if (GetShmAddr() != NULL)
        return TRUE;

    TR_DEBUG0(EV_OBJLOAD, BIT_1, FALSE, "ENTER EVA_NewBin::Load()");

    EVO_Bin* bin = NULL;
    EVResource evr(EV_BIN);

    if (GetName() != NULL)
    {
       // object should already exist for new ObjectProcessor
        EVO_Bin* an_obj = (EVO_Bin*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;

       boolean request = FALSE;
       boolean overlay = FALSE;
       InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
       {
          an_obj->Destruct(TRUE);       // LTXtr11686 - add new overlay flag
            an_obj = new (BASE_SHMINFO) EVO_Bin(GetName());
            if (iov)
                iov->set_internal_value(an_obj);
        } // if request overlay and do overlay

        if (iov)
            delete iov;
        an_obj->ResetOverlay();

        if (an_obj->IsLoaded())
            return TRUE; // Already load, dont load again
        an_obj->SetLoaded();
        if (request && !overlay)
            return TRUE; // Ask for overlay, but dont want
       bin = an_obj;
    }
    else
    {
	TR_DEBUG1(EV_OBJLOAD, BIT_1, FALSE, "\tCreating %s",
		  ev_GetAsciiTypeStr(EV_BIN));
        bin = new (BASE_SHMINFO) EVO_Bin();
    }
    
    tr_assert(bin != NULL);
    SetShmAddr(bin);

    if (GetAioPath() != NULL)
	bin->PutAioPathName(GetAioPath());
    if (GetAioFile() != NULL)
	bin->PutAioFileName(GetAioFile());

    TR_DEBUG0(EV_OBJLOAD, BIT_1, FALSE, "\tPuting the Comment");
    if (GetComment() != NULL)
	bin->PutComment(buf.GetDecodeString(GetComment()));

    TR_DEBUG0(EV_OBJLOAD, BIT_1, FALSE, "\tPuting the FlavorFilter");    
    if (GetFlavorFilter() != NULL)
	bin->PutFlavorFilter(GetFlavorFilter());
    
    bin->SetUserPrivacy(GetPrivacy());
    
    TR_DEBUG1(EV_OBJLOAD, BIT_1, FALSE, "\tPuting the HWBinNum %d",
	      GetSBNum());
    if (GetSBNum() >= 0)
	bin->PutSoftBinNumber(GetSBNum());

    TR_DEBUG1(EV_OBJLOAD, BIT_1, FALSE, "\tPuting the BinType %d",
	      GetBinType());
    if (GetBinType() == TRUE)
	bin->SetBinType(EVB_PASS);
    else
	bin->SetBinType(EVB_FAIL);

    TR_DEBUG1(EV_OBJLOAD, BIT_1, FALSE, "\tPuting the GetMaxCount %d",
	      GetMaxCount());
    if (GetMaxCount() != INT_MAX)
	bin->PutMaxCount(GetMaxCount());

    TR_DEBUG1(EV_OBJLOAD, BIT_1, FALSE, "\tPuting the XColorIndex %d",
	      GetColor());
    if (GetColor() >= 0)
	bin->PutXColorMapIndex(GetColor());

    TR_DEBUG1(EV_OBJLOAD, BIT_1, FALSE, "\tPuting the CheckOverFlow %d",
	      GetCheckOverFlow());
    bin->SetOverFlow(GetCheckOverFlow());

    TR_DEBUG0(EV_OBJLOAD, BIT_1, FALSE, "EXIT EVA_NewBin::Load()");

    return TRUE;
}
    
void EVO_Bin::
Save__vtl(FILE* parent_file_ptr, int indent)
{
    // don't save if NullBin
    if (!Editable)
        return;

    CodedString  buf;

    tr_check_shm_sem_c CheckSem(__FILE__, __LINE__);
    EVResource KeyWord(EV_KEYWORD);

    const char* name_str     = GetName();
    FILE* obj_file_ptr = NULL;

    /* first, save the fields associated with base symbol */

    SaveCommonFields(parent_file_ptr, indent, &obj_file_ptr);

    if (obj_file_ptr == NULL)
	return;

    /* second, save the specific object's fields */

    fprintf(obj_file_ptr, "%s%s %s {\n", 
	    EV_NS(Indent(indent)), EV_NS(ev_GetAsciiTypeStr(GetType())),
	    EV_NS((name_str != NULL ? name_str : "")));

    if (GetComment() != NULL && *(GetComment()) != '\0')
	fprintf(obj_file_ptr, "%s%s = \"%s\";\n", 
                EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
		EV_NS(buf.GetEncodeString(GetComment())));

    if (GetFlavorFilter() != NULL && *(GetFlavorFilter()) != '\0')
	fprintf(obj_file_ptr, "%s%s = \"%s\";\n", 
                EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)),
		EV_NS(GetFlavorFilter()));

    if (GetUserPrivacy() != BaseSymbol::Privacy::Inherit)
        fprintf (obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent (indent+1)), EV_NS(MAKE_KEYWORD (UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());

    if (SoftBinNumber >= 0)
        fprintf(obj_file_ptr, "%s%s = %d;\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_NUMBER)), SoftBinNumber);

    fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent + 1)),
	    EV_NS(MAKE_KEYWORD(EVA_RESULT)),
	    MAKE_BOOL_STR(BinType == EVB_PASS));
    
    if (MaxCount != INT_MAX)
	fprintf(obj_file_ptr, "%s%s = %d;\n", 
                EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_MAX_COUNT)), MaxCount);

    fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent + 1)),
	    EV_NS(MAKE_KEYWORD(EVA_CHECK_OVERFLOW)),
	    MAKE_BOOL_STR(CheckOverFlow == TRUE));

    if (XColorIndex >= 0)
	fprintf(obj_file_ptr, "%s%s = %d;\n", 
                EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_COLOR)), XColorIndex);

    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
}

boolean EVA_BinMap::
    Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);
   if (GetShmAddr() != NULL)
        return TRUE;

    TR_DEBUG0(EV_OBJLOAD, BIT_1, FALSE, "ENTER EVA_BinMap::Load()");

    boolean  overlay_active = FALSE;
    EVO_BinMap* BMap = NULL;
    EVResource evr(EV_BIN_MAP);

    if (GetName() != NULL)
    {
       // object should already exist for new ObjectProcessor
        EVO_BinMap* an_obj = (EVO_BinMap*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;

       boolean request = FALSE;
       boolean overlay = FALSE;
       InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
       {
            if (EV_CURTP->GetActiveBinMap() == an_obj)
                overlay_active = TRUE;
            an_obj->Destruct(TRUE); // LTXtr11686 - add new overlay flag
            an_obj = new (BASE_SHMINFO) EVO_BinMap(GetName());
            if (iov)
                iov->set_internal_value(an_obj);
        } // if request overlay and do overlay

        if (iov)
            delete iov;
        an_obj->ResetOverlay();

        if (an_obj->IsLoaded())
            return TRUE; // Already load, dont load again
        an_obj->SetLoaded();
        if (request && !overlay)
            return TRUE; // Ask for overlay, but dont want
       BMap = an_obj;
    }
    else
    {
	TR_DEBUG1(EV_OBJLOAD, BIT_1, FALSE, "\tCreating %s",
		  ev_GetAsciiTypeStr(EV_BIN_MAP));
        BMap = new (BASE_SHMINFO) EVO_BinMap();
    }
    
    tr_assert(BMap != NULL);
    SetShmAddr(BMap);

    if (GetAioPath() != NULL)
	BMap->PutAioPathName(GetAioPath());
    if (GetAioFile() != NULL)
	BMap->PutAioFileName(GetAioFile());

    TR_DEBUG0(EV_OBJLOAD, BIT_1, FALSE, "\tPuting the Comment");
    if (GetComment() != NULL)
	BMap->PutComment(GetComment());

    TR_DEBUG0(EV_OBJLOAD, BIT_1, FALSE, "\tPuting the FlavorFilter");    
    if (GetFlavorFilter() != NULL)
        BMap->PutFlavorFilter((const char*)GetFlavorFilter());
    
    for (int ii = 0; ii < NumBinDefs; ii++)
    {
        char* SBin = SBinArr[ii];
        if (SBin != NULL)
        {
            EVA_ObjectRef ORef(SBin);
            if (ORef.IsValid())
                ORef.SetOperationFlag(); /*mark the object to be loaded */
            BaseSymbol* SBinObj = ORef.GetObjAndLoad();
	    if (SBinObj != NULL)	
                BMap->AddHWBin(*((EVO_Bin*)SBinObj), HBinArr[ii]);
	}
    }

    if (overlay_active)
        EV_CURTP->SetActiveBinMap(BMap);
    return TRUE;
}

/* ***************************************************************************** */

void EVO_BinMap::
    Save__vtl(FILE* parent_file_ptr, int indent)
{
    tr_check_shm_sem_c CheckSem(__FILE__, __LINE__);

    const char* name_str     = GetName();
    FILE*       obj_file_ptr = NULL;

    /* first, save the fields associated with base symbol */

    SaveCommonFields(parent_file_ptr, indent, &obj_file_ptr);

    if (obj_file_ptr == NULL)
        return;

    /* second, save the specific object's fields */

    fprintf(obj_file_ptr, "%s%s %s {\n", EV_NS(Indent(indent)), EV_NS(ev_GetAsciiTypeStr(GetType())), EV_NS((name_str != NULL ? name_str : "")));
    int NumBins = SoftBins.LargestDefined() + 1;
    for (int ii = 0; ii < NumBins; ii++)
    {
        EVO_Bin* Bin = GetBin(ii);
        if ((Bin != NULL) && (Bin->GetName() != NULL))
            fprintf(obj_file_ptr, "%s%s %s = %d;\n", EV_NS(Indent(indent + 1)), EV_NS(ev_GetAsciiTypeStr(EV_BIN)),
                    EV_NS(Bin->GetName()), BinNumbers[ii]);
    }
    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
}
#endif