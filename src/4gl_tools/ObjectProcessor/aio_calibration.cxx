//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
#include <stdio.h>
// #include <aio.hxx>
// #include "include/object_load.hxx"
// #include <aio.tab.h>
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "ObjectProcessorUtils.h"
#include "program_data/Calibration.h"
#include "include/Calibration.hxx"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetCalibration function (which takes a Calibration BaseSymbol object as input and
// outputs a ProgramData::Calibration object) with the central dispatcher.
std::shared_ptr<ProgramData::Calibration> GetCalibration(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerCalibration(EV_CALIBRATION, GetCalibration);
}

void BaseSymbolLoadVisitor::visit(const ProgramData::Calibration& programDataObject)
{
    if (object->GetType() != EV_CALIBRATION)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EVO_Calibration* calibration = static_cast<EVO_Calibration*>(object);
    if (calibration == nullptr || calibration->IsLoaded())
        return;

    calibration->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataObject, calibration);

    // While this is an expression in the ascii file, the load function just uses it as a string
    if (programDataObject.calibrationFile && programDataObject.calibrationFile->inputString)
        calibration->SetFileName(programDataObject.calibrationFile->inputString->c_str());

    if (!programDataObject.compositeObjects.empty())
    {
        calibration->SetIsaComposite(true);
        for (auto compositeObject : programDataObject.compositeObjects)
        {
            if (compositeObject)
            {
                EVO_Calibration* calObj = static_cast<EVO_Calibration*>(GetReferencedObject(*compositeObject));
                if (calObj)
                    calibration->AppendCompCalObject(calObj);
                else
                    ObjectProcessorError("Calibration object %s referenced in the composite section of %s does not exist.",
                                         compositeObject->name.value_or("").c_str(), programDataObject.name.value_or("").c_str());
            }
        }
    }
}

std::shared_ptr<ProgramData::Calibration> GetCalibration(const BaseSymbol* object)
{
    tr_check_shm_sem_c                        CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::Calibration> rval = std::shared_ptr<ProgramData::Calibration>(new ProgramData::Calibration());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_CALIBRATION)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object
    const EVO_Calibration* calibration = static_cast<const EVO_Calibration*>(object);

    const Expr& fileExpr(calibration->GetFileExpr());
    if (fileExpr.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) == FALSE)
        rval->calibrationFile = GetExpression(&fileExpr);

    int numCompCalObjects(calibration->GetNumCompCalObjects());
    for (int i = 0; i < numCompCalObjects; i++)
    {
        EVO_Calibration* calObj = const_cast<EVO_Calibration*>(calibration)->GetCompCalObject(i);
        if (calObj)
        {
            ProgramData::Calibration_Reference reference;
            reference.name = calObj->GetName();
            rval->compositeObjects.push_back(reference);
        }
    }
    return rval;
}
#ifdef LEGACY_ASCII

boolean EVA_Calibration::
    Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);
    if (GetShmAddr() != NULL)
        return TRUE;

    EVO_Calibration* cal = NULL;
    if (GetName() != NULL)
    {
        EVO_Calibration* an_obj = (EVO_Calibration*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;

        boolean              request = FALSE;
        boolean              overlay = FALSE;
        InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
        {
            an_obj->Destruct(TRUE); // LTXtr11686 - add new overlay flag
            an_obj = new (BASE_SHMINFO) EVO_Calibration(GetName());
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
        cal = an_obj;
    }
    else
    {
        cal = new (BASE_SHMINFO) EVO_Calibration();
    }

    tr_assert(cal != NULL);
    SetShmAddr(cal);

    if (GetAioPath() != NULL)
        cal->PutAioPathName(GetAioPath());
    if (GetAioFile() != NULL)
        cal->PutAioFileName(GetAioFile());

    if (GetFlavorFilter() != NULL)
        cal->PutFlavorFilter((const char*)GetFlavorFilter());

    cal->SetUserPrivacy(GetPrivacy());
    
    if (FileName != NULL)
    {
        cal->SetFileName(FileName->GetString());
    }

    if (CalCompositeObjects.get_last() >= 0)
    {
        cal->SetIsaComposite(true);
        for (int ii = 0; ii <= CalCompositeObjects.get_last(); ii++)
        {
            char*            calName = CalCompositeObjects[ii];
            EVO_Calibration* calObj  = (EVO_Calibration*)TR_FindSymbol(calName, EV_CALIBRATION);
            if (calObj != NULL)
                cal->AppendCompCalObject(calObj);
            else
                ObjectProcessorError("Calibration object %s referenced in the composite section of %s does not exist.",
                                     calName, GetName());
        }
    }


    return TRUE;
}


void EVO_Calibration::
    Save__vtl(FILE* parent_file_ptr, int indent)
{

    tr_check_shm_sem_c CheckSem(__FILE__, __LINE__);
    EVResource         KeyWord(EV_KEYWORD);

    const char* name_str     = GetName();
    FILE*       obj_file_ptr = NULL;
    /* first, save the fields associated with base symbol */
    SaveCommonFields(parent_file_ptr, indent + 1, &obj_file_ptr);

    if (obj_file_ptr == NULL)
        return;

    fprintf(obj_file_ptr,
            "%s%s %s {\n",
            EV_NS(Indent(indent)),
            EV_NS(ev_GetAsciiTypeStr(GetType())),
            EV_NS((name_str != NULL ? name_str : "")));

    if (GetFlavorFilter() != NULL)
    {
        fprintf(obj_file_ptr,
                "%s%s = \"%s\";\n",
                EV_NS(Indent(indent + 1)),
                EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)),
                EV_NS(GetFlavorFilter()));
    }

    if (GetUserPrivacy() != BaseSymbol::Privacy::Inherit)
        fprintf (obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent (indent+1)), EV_NS(MAKE_KEYWORD (UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());

    if (FileName.IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) == FALSE)
    {
        fprintf(obj_file_ptr,
                "%s%s = ",
                EV_NS(Indent(indent + 1)),
                EV_NS(MAKE_KEYWORD(EVA_FILE)));
        FileName.Save(obj_file_ptr, indent + 1);
    }

    if (IsaComposite())
    {
        fprintf(obj_file_ptr, "%s%s {\n", Indent(indent + 1), MAKE_KEYWORD(EVA_COMPOSITE));
        for (int i = 0; i < GetNumCompCalObjects(); i++)
        {
            EVO_Calibration* calObj  = GetCompCalObject(i);
            const char*      calName = NULL;
            if (calObj != NULL)
                calName = calObj->GetName();
            if (calName != NULL)
                fprintf(obj_file_ptr, "%s%s;\n", Indent(indent + 2),
                        GetCompCalObject(i)->GetName());
        }
        fprintf(obj_file_ptr, "%s}\n", Indent(indent + 1));
    }

    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
}
#endif