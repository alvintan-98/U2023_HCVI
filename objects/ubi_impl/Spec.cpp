/**
 * Spec.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "Spec.h"
#include "EVO_Spec.hxx"
#include "EVO_Mask.hxx"
#include "EVO_Variance.hxx"
#include "TestProg.hxx"
#include "UBIBaseSymbolCommon.h"

using namespace LTXC::UBI;


namespace
{
//
// This class is an abstract interface for UBIBaseSymbolLookupImpl
class UBISpecImplFactory : public UBIBaseSymbolFactory
{
public:
    UBISpecImplFactory()
        : UBIBaseSymbolFactory("Spec", EV_SPEC, UBISpec::uipcClassId) // registers with UBIBaseSymbolLookupImpl
    {
    }
    ~UBISpecImplFactory() {}

    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateImplClass(BaseSymbol* symbol)
    {
        return (std::shared_ptr<LTXC::Uipc::Servant>(new UBISpecImpl(symbol)));
    }

    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateBaseSymbol(const std::string& name, const std::string& /*existingName*/)
    {
        // TODO: support copy constructor
        BaseSymbol* newBaseSymbol = new (BASE_SHARED_SHMINFO) EVO_Spec(name.c_str());
        return (CreateImplClass(newBaseSymbol));
    }

    // static initialization will create and register this class upon library load
} factoryObject;
}

UBISpecImpl::UBISpecImpl(BaseSymbol* ptr)
    : UBIBaseSymbolImpl(ptr)
{
}

// Helper function to stuff parameter struct
LTXC::UBI::Parameter UBISpecImpl::FillParameter(EVO_Parameter* param, GetDataContext const& context)
{
    LTXC::UBI::Parameter rval;
    rval.IsActiveMasked = false; // TBD - we don't care about this yet
    rval.MaskedItem     = -1;    // TBD - we don't care about this yet
    rval.IsBlankRow     = (param == nullptr);

    if (!param)
        return rval;

    rval.Selected.Value       = GetExpressionValues(param->GetExpr(EVO_Parameter::SELECTED), context);
    rval.Selected.IsInherited = false;
    rval.Measured.Value       = GetExpressionValues(param->GetExpr(EVO_Parameter::MEASURED), context);
    rval.Measured.IsInherited = false;
    int catNumber             = GetSpec()->NumberOfCategories();
    for (int catIndex = 0; catIndex < catNumber; ++catIndex)
    {
        CategoryParameter newCat;
        newCat.Min.Value       = GetExpressionValues(param->GetExpr(catIndex * 3 + 0), context);
        newCat.Min.IsInherited = param->IsInheritedExpr(catIndex * 3 + 0);
        newCat.Typ.Value       = GetExpressionValues(param->GetExpr(catIndex * 3 + 1), context);
        newCat.Typ.IsInherited = param->IsInheritedExpr(catIndex * 3 + 1);
        newCat.Max.Value       = GetExpressionValues(param->GetExpr(catIndex * 3 + 2), context);
        newCat.Max.IsInherited = param->IsInheritedExpr(catIndex * 3 + 2);
        rval.CategoryValues.push_back(newCat);
    }
    getBaseData(param, rval);

    return rval;
}

// GetData function implementation
LTXC::UBI::AllSpecData UBISpecImpl::GetData(GetDataContext&& context)
{
    SharedMemory::lock     shmLock;
    LTXC::UBI::AllSpecData data = LTXC::UBI::AllSpecData();
    EVO_Spec*              spec = GetSpec();
    data.ActiveCatNum           = spec->GetActiveCategory();

    int catNumber = spec->NumberOfCategories();
    for (int i = 0; i < catNumber; ++i)
    {
        data.CatNames.push_back(spec->GetCategoryName(i) ?: "");
        data.CatInhPars.push_back(spec->GetCategoryInheritanceParent(i));
    }

    int parNumber = spec->NumberOfParameters(); // +1 for last blank row
    for (int index = 0; index < parNumber; ++index)
        data.Parameters.push_back(FillParameter(spec->GetParameter(index), context));

    // Put this last so that transactionId gets populated after all of the other calls
    getBaseData(data);

    return data;
}

void UBISpecImpl::SetCell(int row, int col, std::string&& str)
{
    throw runtime_error(string(__FUNCTION__) + " not implemented.");

    SharedMemory::lock shmLock;
    EVO_Spec*          spec    = GetSpec();
    EVO_Parameter*     specPar = spec->GetParameter(row);

    switch (col)
    {
    case 0:
    {
        if (TR_FindSymbol(str.c_str()) != NULL)
            throw std::runtime_error("That name is already in use, select another.");

        if (!specPar) // no param, alloc it
            specPar = spec->AllocParameter(row);

        // Temporary solution: Should be called commented version.
        //specPar->Rename(str.c_str());
        spec->RenameParam(specPar, str.c_str());
        break;
    }
    case 1:
    {
        if (!specPar)
            throw std::runtime_error("Invalid EVO_Parameter");

        // Temporary solution: Should be called commented version.
        //specPar->PutComment(str.c_str());
        spec->SetParamComment(specPar, str.c_str());
        break;
    }
    case 3:
    {
        if (!specPar)
            throw std::runtime_error("Invalid EVO_Parameter");

        Expr* expr = specPar->GetExpr(EVO_Parameter::MEASURED);
        if (expr == NULL)
            expr = specPar->AllocExpr(EVO_Parameter::MEASURED);
        if (expr)
            expr->Change(str.c_str());

        //why can not we just call this here??
        //specPar->ChangeExpr(EVO_Parameter::MEASURED, str.c_str());
        break;
    }
    default:
    {
        if (!specPar)
            throw std::runtime_error("Invalid EVO_Parameter");
        specPar->ChangeExpr(col, str.c_str());
        break;
    }
    }
}

void UBISpecImpl::InsertCategory(int catNum)
{
    throw runtime_error(string(__FUNCTION__) + " not implemented.");
    SharedMemory::lock shmLock;
    EVO_Spec*          spec = GetSpec();
    // User always see one category in editor, even if there is no any category in object.
    // So in case when there are no categories in object we have to add two at the time not to confuse user.
    if (spec->NumberOfCategories() == 0)
        spec->InsertCategory(catNum);

    spec->InsertCategory(catNum);
}

void UBISpecImpl::DeleteCategory(int catNum)
{
    throw runtime_error(string(__FUNCTION__) + " not implemented.");
    SharedMemory::lock shmLock;
    EVO_Spec*          spec = GetSpec();
    spec->DeleteCategory(catNum);
}

void UBISpecImpl::RenameCategory(int catNum, std::string&& str)
{
    throw runtime_error(string(__FUNCTION__) + " not implemented.");
    SharedMemory::lock shmLock;
    EVO_Spec*          spec = GetSpec();

    if (spec->NumberOfCategories() == 0)
        spec->InsertCategory(catNum);
    spec->RenameCategory(catNum, str.c_str());
}

void UBISpecImpl::SetActiveCategory(int catNum)
{
    throw runtime_error(string(__FUNCTION__) + " not implemented.");
    SharedMemory::lock shmLock;
    EVO_Spec*          spec = GetSpec();
    spec->SetActiveCategory(catNum);
}

void UBISpecImpl::InheritFromCategory(std::string&& fromName, std::string&& toName)
{
    throw runtime_error(string(__FUNCTION__) + " not implemented.");
    SharedMemory::lock shmLock;
    EVO_Spec*          spec = GetSpec();
    spec->InheritCategory(fromName.c_str(), toName.c_str());
}

void UBISpecImpl::UninheritFromCategory(std::string&& catInhParName, std::string&& catName)
{
    throw runtime_error(string(__FUNCTION__) + " not implemented.");
    SharedMemory::lock shmLock;
    EVO_Spec*          spec = GetSpec();
    spec->UninheritCategory(catInhParName.c_str(), catName.c_str());
}

LTXC::UBI::SpecMasks UBISpecImpl::GetMasksOfSpec()
{
    SharedMemory::lock   shmLock;
    LTXC::UBI::SpecMasks ret {};
    EVO_Spec*            spec = GetSpec();

    int maskCount = TR_GetNumOfNames(EV_MASK);
    if (maskCount)
    {
        EVO_Mask** allMasks = new EVO_Mask*[maskCount];
        EV_GetObjectPtrList((BaseSymbol**)allMasks, maskCount, EV_MASK);

        for (int i = 0; i < maskCount; i++)
        {
            int                xx = 0, xmax = 0;
            EVO_ParameterMask* bambi = NULL;
            xmax                     = allMasks[i]->GetNumParameterMasks();
            for (xx = 0; xx < xmax; xx++)
            {
                if ((bambi = allMasks[i]->GetParameterMask(xx)))
                {
                    if (bambi->GetParam()->GetParentSpec() == spec)
                    {
                        ret.Masks.push_back(allMasks[i]->GetName());
                        break;
                    }
                }
            }
        }
        delete[] allMasks;
    }

    if (spec->GetActiveMask() != NULL)
        ret.ActiveMask = spec->GetActiveMask()->GetName();

    return ret;
}

void UBISpecImpl::SetActiveMask(std::string&& maskName)
{
    throw runtime_error(string(__FUNCTION__) + " not implemented.");
    SharedMemory::lock shmLock;

    EVO_Spec* spec = GetSpec();
    EVO_Mask* mask = (EVO_Mask*)TR_FindSymbol(maskName.c_str());
    if (mask != NULL)
    {
        mask->Register();
        mask->Setup(spec);
        //spec->SetActiveMask(mask);
    }
}

void UBISpecImpl::SetMask(int row, int ui_col)
{
    throw runtime_error(string(__FUNCTION__) + " not implemented.");

    SharedMemory::lock shmLock;
    EVO_Spec*          spec = GetSpec();

    int            col     = ui_col;
    EVO_Parameter* specPar = spec->GetParameter(row);
    EVO_Mask*      mask    = (EVO_Mask*)spec->GetActiveMask();
    if (mask == NULL)
    {
        mask = new (BASE_SHMINFO) EVO_Mask();
    }
    if (specPar)
    {
        if (col >= 0)
        {
            int cat_num = spec->GetCategoryNumber(col);
            /// local_mask->ChangeMask( param, col ); // makes fixed mask
            if (cat_num == spec->GetActiveCategory()) // make a floater...
            {
                mask->ChangeMask(specPar, EVO_Parameter::GetSubcategory((EVO_Parameter::ParamExpression)col)); // makes fixed mask
            }
        }
        else if (col == -1)
        {
            mask->ChangeMask(specPar, EVO_Parameter::MEASURED);
        }
    }
}

void UBISpecImpl::SetFixedMask(int row, int ui_col)
{
    throw runtime_error(string(__FUNCTION__) + " not implemented.");

    SharedMemory::lock shmLock;
    EVO_Spec*          spec = GetSpec();

    int            col     = ui_col;
    EVO_Parameter* specPar = spec->GetParameter(row);
    if (specPar)
    {
        EVO_Mask* mask = (EVO_Mask*)spec->GetActiveMask();
        if (mask == NULL)
        {
            mask = new (BASE_SHMINFO) EVO_Mask();
        }
        mask->ChangeMask(specPar, col); // makes fixed mask
    }
}

void UBISpecImpl::SetMaskForColumn(int ui_col)
{
    throw runtime_error(string(__FUNCTION__) + " not implemented.");

    SharedMemory::lock shmLock;
    EVO_Spec*          spec = GetSpec();
    EVO_Mask*          mask = (EVO_Mask*)spec->GetActiveMask();
    if (mask == NULL)
        mask = new (BASE_SHMINFO) EVO_Mask();

    int col = ui_col;
    if (col >= 0)
    {
        for (int row = 0; row < spec->NumberOfParameters(); row++)
        {
            EVO_Parameter* specPar = spec->GetParameter(row);
            if (specPar)
            {
                int cat_num = spec->GetCategoryNumber(col);
                if (cat_num == spec->GetActiveCategory()) // make a floater...
                {
                    mask->ChangeMask(specPar, EVO_Parameter::GetSubcategory((EVO_Parameter::ParamExpression)col)); // makes mask
                }
            }
        }
    }
    else if (col == -1)
    {
        for (int row = 0; row < spec->NumberOfParameters(); row++)
        {
            EVO_Parameter* specPar = spec->GetParameter(row);
            if (specPar)
            {
                mask->ChangeMask(specPar, EVO_Parameter::MEASURED);
            }
        }
    }
}

EVO_Spec* UBISpecImpl::GetSpec()
{
    EVO_Spec* spec = static_cast<EVO_Spec*>(getPtr());
    if (!spec)
        throw std::runtime_error("Invalid object");
    if (EV_CURTP->GetProtectedProgram())
        throw runtime_error(std::string("Spec object ") + spec->GetFullName() + " is not allowed to access.");
    return spec;
}
