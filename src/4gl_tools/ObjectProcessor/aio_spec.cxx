// HISTORY: 
//   07-16-97  RST  Adding Region Timer.


#include <stdio.h>

// #include "CodedString.hxx"
// #include "aio.hxx"
// #include "include/object_load.hxx"
// #include "aio.tab.h"
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/Spec.h"
#include "program_data/Mask.h"
#include "include/EVO_Mask.hxx"
#include "include/EVO_Spec.hxx"
#include <set>

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetMask function (which takes a Mask BaseSymbol object as input and
// outputs a ProgramData::Mask object) with the central dispatcher.
std::shared_ptr<ProgramData::Mask> GetMask(const BaseSymbol* object);
std::shared_ptr<ProgramData::Spec> GetSpec(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerMask(EV_MASK, GetMask);
    RegisterFactoryFunction registerSpec(EV_SPEC, GetSpec);
}

void CreateParameter()
{
}

void BaseSymbolLoadVisitor::visit(const ProgramData::Mask& programDataMask)
{
    if (object->GetType() != EV_MASK)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EVO_Mask* mask = static_cast<EVO_Mask*>(object);

    if (mask == nullptr || mask->IsLoaded())
        return;

    mask->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataMask, mask);

    for (auto&& paramMask : programDataMask.parameterMasks)
    {
        if (!paramMask || !paramMask->parameter)
            continue;

        EVO_Parameter::ParamExpression mask_value = EVO_Parameter::NO_PARAM_EXPR;

        // if (!msk->GetSubCatStr().empty())
        if (paramMask->subCategory)
        {
            mask_value = EVO_Parameter::GetParamExprTagValue(paramMask->subCategory->c_str());
            if (!(EVO_Parameter::IsSubcategory(mask_value) || (mask_value == EVO_Parameter::MEASURED)))
            {
                if (paramMask->subCategory)
                    ObjectProcessorError("Illegal subcat %s", paramMask->subCategory->c_str());
                continue;
            }
        }
        else
            continue;

        // EVA_ObjectRef Param(paramMask->parameter->c_str());
        // EVO_Parameter* param = (EVO_Parameter*)msk->GetParam();
        // EVO_Parameter* param = (EVO_Parameter*)Param.GetObjAndLoad();
        EVO_Parameter* param = static_cast<EVO_Parameter*>(TR_FindSymbol(paramMask->parameter->c_str(), EV_PARAM));

        if (!param)
        {
            if (programDataMask.name && paramMask->subCategory)
                ObjectProcessorAdvisory("\n%s's parameter, '%s', is undefined.", programDataMask.name->c_str(), paramMask->subCategory->c_str());
            continue;
        }

        if (EVO_Parameter::IsSubcategory(EVO_Parameter::ParamExpression(mask_value)) && paramMask->category)
        {
            EVO_Spec* parent = param->GetParentSpec();

            int cat = parent->LookupCategory(paramMask->category->c_str());

            if (cat >= 0)
                mask_value = EVO_Parameter::ParamExpression(EVO_Spec::GetMinIndex(cat) + int(EVO_Parameter::GetSubcategoryNumber(mask_value)));
        }

        mask->ChangeMask(param, mask_value);
    }

    if (programDataMask.maskDefault)
    {
        EVO_Parameter::ParamExpression defval = EVO_Parameter::GetParamExprTagValue(programDataMask.maskDefault->c_str());
        if (!EVO_Parameter::IsValidMask(defval))
        {
            ObjectProcessorError("Illegal mask default %s", programDataMask.maskDefault->c_str());
        }
        else
        {
            for (auto&& spec : programDataMask.specs)
            {
                if (!spec)
                    continue;

                // Specs load first so I'm relying on them to be loaded already
                EVO_Spec* evo_spec = static_cast<EVO_Spec*>(GetReferencedObject(*spec));
                if (!evo_spec && spec->name && programDataMask.name)
                    ObjectProcessorError("Spec %s specified in Mask %s does not exist", spec->name->c_str(), programDataMask.name->c_str());
                else if (!mask->MasksParamsInSpec(evo_spec))
                {
                    EVO_Parameter* param = evo_spec->GetParameter(0);
                    if (!param && spec->name && programDataMask.name)
                        ObjectProcessorError("Spec %s specified in Mask %s has no parameters.\n"
                                             "The reference to it in this mask will have no effect!!",
                                             spec->name->c_str(), programDataMask.name->c_str());
                    else
                        mask->ChangeMask(param, defval);
                }
            }

            mask->SetDefaultMask(defval);
        }
    }
    else if (programDataMask.specs.size() > 0)
        ObjectProcessorError("Mask %s has no default -- specifying "
                             "spec references in it will have no effect!!",
                             (programDataMask.name ? programDataMask.name->c_str() : ""));
}

std::shared_ptr<ProgramData::Mask> GetMask(const BaseSymbol* object)
{
    tr_check_shm_sem_c                 CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::Mask> rval = std::shared_ptr<ProgramData::Mask>(new ProgramData::Mask());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_MASK)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    const EVO_Mask* mask = static_cast<const EVO_Mask*>(object);

    bool hasDefaultMask = const_cast<EVO_Mask*>(mask)->HasDefaultMask();
    if (hasDefaultMask)
    {
        rval->maskDefault = EVO_Parameter::GetParamExprTag(EVO_Parameter::ParamExpression(const_cast<EVO_Mask*>(mask)->GetDefaultMask()));

        int numSpecs = const_cast<EVO_Mask*>(mask)->NumberOfSpecs();
        for (int ii = 0; ii < numSpecs; ++ii)
        {
            const char* specName = const_cast<EVO_Mask*>(mask)->GetSpec(ii)->GetName();
            if (specName != NULL)
            {
                ProgramData::Spec_Reference ref;
                ref.name = specName;
                rval->specs.push_back(ref);
            }
        }
    }

    int numParamMasks = const_cast<EVO_Mask*>(mask)->GetNumParameterMasks();
    for (int ii = 0; ii < numParamMasks; ++ii)
    {
        EVO_ParameterMask* pmask = const_cast<EVO_Mask*>(mask)->GetParameterMask(ii);

        if (pmask == NULL)
            continue;

        EVO_Parameter* param = pmask->GetParam();

        if (param == NULL)
            continue;

        string pMaskString = (param->GetName() != NULL ? param->GetName() : "");

        if (pMaskString.empty())
            continue;

        int paramMask   = pmask->GetMask();
        int defaultMask = const_cast<EVO_Mask*>(mask)->GetDefaultMask();
        if (!hasDefaultMask || paramMask != defaultMask)
        {
            EVO_Parameter::ParamExpression subcategory = param->GetSubcategory(paramMask);
            int                            category    = EVO_Parameter::GetCategory(paramMask);

            if (paramMask != EVO_Parameter::NO_PARAM_EXPR)
            {
                const char* subCatName = NULL;
                const char* catName    = NULL;

                if (paramMask >= EVO_Parameter::START_EXTERNAL_EXPRS)
                {
                    subCatName = EVO_Parameter::GetParamExprTag(subcategory);
                    catName    = (char*)param->EVO_Parameter::GetCategoryName(category);
                }
                else
                    subCatName = EVO_Parameter::GetParamExprTag(EVO_Parameter::ParamExpression(paramMask));

                ProgramData::Mask_ParameterMask rvalParamMask;

                rvalParamMask.parameter   = pMaskString;
                rvalParamMask.subCategory = subCatName;

                if (catName != NULL)
                    rvalParamMask.category = catName;

                rval->parameterMasks.push_back(rvalParamMask);
            }
            else
                ObjectProcessorError("Undefined parameter internal number %d", ii);
        }
    }

    return rval;
}

namespace {
    void VisitCategory(EVO_Spec* spec, const ProgramData::Spec& programDataSpec, const int categoryNum, std::set<int>& loaded)
    {
        const ProgramData::Spec_Category& programDataCategory = *programDataSpec.categories[categoryNum];
        if (programDataCategory.inherit)
        {
            // Find the category we inherit from.
            int inheritedCat = -1;
            for (int i = 0; i < programDataSpec.categories.size(); i++)
            {
                if (programDataSpec.categories[i]->name && *programDataSpec.categories[i]->name == *programDataCategory.inherit)
                {
                    if (loaded.find(i) == loaded.end())
                        VisitCategory(spec, programDataSpec, i, loaded);
                    break;
                }
            }
            spec->InheritCategory(programDataCategory.inherit->c_str(), programDataCategory.name->c_str());
        }

        for (auto parameter : programDataCategory.parameters)
        {
            EVO_Parameter* param = static_cast<EVO_Parameter*>(TR_FindSymbol(parameter->name ? parameter->name->c_str() : NULL, EV_PARAM));
            if (param == NULL)
            {
                ObjectProcessorAdvisory("Parameter %s does not exist - did you neglect to specify it's type?",
                                        parameter->name ? parameter->name->c_str() : "");
                continue;
            }
            const char* specName       = EV_NS(spec->GetName());
            const char* parentSpecName = "";
            if (param->GetParentSpec())
                parentSpecName = EV_NS(param->GetParentSpec()->GetName());

            if (strcmp(parentSpecName, specName) != 0)
            {
                // parameter is not in this spec - warn the user
                ObjectProcessorAdvisory("Parameter %s of category %s is not the member of spec %s, it is defined in spec %s",
                                        parameter->name ? parameter->name->c_str() : "",
                                        programDataCategory.name ? programDataCategory.name->c_str() : "",
                                        specName,
                                        parentSpecName);
                continue;
            }

            int   cellIndex = EVO_Spec::GetMinIndex(categoryNum) + EVO_Parameter::GetSubcategoryNumber(EVO_Parameter::ParamExpression::TYPICAL);
            Expr* expr      = param->GetExpr(cellIndex);
            if (expr && parameter->typical)
            {
                // Clear the expr and clear its INHERITED status
                expr->Change(NULL);
                expr->ResetStatusFlag(INHERITED);
            }

            cellIndex = EVO_Spec::GetMinIndex(categoryNum) + EVO_Parameter::GetSubcategoryNumber(EVO_Parameter::ParamExpression::MINIMUM);
            expr      = param->GetExpr(cellIndex);
            if (expr && parameter->minimum)
            {
                // Clear the expr and clear its INHERITED status
                expr->Change(NULL);
                expr->ResetStatusFlag(INHERITED);
            }

            cellIndex = EVO_Spec::GetMinIndex(categoryNum) + EVO_Parameter::GetSubcategoryNumber(EVO_Parameter::ParamExpression::MAXIMUM);
            expr      = param->GetExpr(cellIndex);
            if (expr && parameter->maximum)
            {
                // Clear the expr and clear its INHERITED status
                expr->Change(NULL);
                expr->ResetStatusFlag(INHERITED);
            }
        }

        for (auto parameter : programDataCategory.parameters)
        {
            // In this syntax it is not possible for the parameter to not be named.
            // Find the param - we made it in the first pass over the global section above.
            EVO_Parameter* param = static_cast<EVO_Parameter*>(TR_FindSymbol(parameter->name ? parameter->name->c_str() : NULL, EV_PARAM));
            if (param == NULL)
                continue; // Advisory was issued first time through above.
            const char* specName       = EV_NS(spec->GetName());
            const char* parentSpecName = "";
            if (param->GetParentSpec())
                parentSpecName = EV_NS(param->GetParentSpec()->GetName());

            if (strcmp(parentSpecName, specName) != 0)
                continue; // Advisory was issued first time through above.

            if (parameter->typical)
            {
                int   cellIndex = EVO_Spec::GetMinIndex(categoryNum) + EVO_Parameter::GetSubcategoryNumber(EVO_Parameter::ParamExpression::TYPICAL);
                Expr* expr      = param->GetExpr(cellIndex);
                if (expr)
                {
                    // update the expr - note that the INHERITED status was reset the first time
                    // through above
                    expr->Change(parameter->typical->c_str());
                }
                else
                {
                    expr = param->AllocExpr(cellIndex);
                    if (expr)
                        expr->Load(parameter->typical->c_str(), NULL, NULL, ExprStatusType(0));
                }
            }

            if (parameter->minimum)
            {
                int   cellIndex = EVO_Spec::GetMinIndex(categoryNum) + EVO_Parameter::GetSubcategoryNumber(EVO_Parameter::ParamExpression::MINIMUM);
                Expr* expr      = param->GetExpr(cellIndex);
                if (expr)
                {
                    // update the expr - note that the INHERITED status was reset the first time
                    // through above
                    expr->Change(parameter->minimum->c_str());
                }
                else
                {
                    expr = param->AllocExpr(cellIndex);
                    if (expr)
                        expr->Load(parameter->minimum->c_str(), NULL, NULL, ExprStatusType(0));
                }
            }

            if (parameter->maximum)
            {
                int   cellIndex = EVO_Spec::GetMinIndex(categoryNum) + EVO_Parameter::GetSubcategoryNumber(EVO_Parameter::ParamExpression::MAXIMUM);
                Expr* expr      = param->GetExpr(cellIndex);
                if (expr)
                {
                    // update the expr - note that the INHERITED status was reset the first time
                    // through above
                    expr->Change(parameter->maximum->c_str());
                }
                else
                {
                    expr = param->AllocExpr(cellIndex);
                    if (expr)
                        expr->Load(parameter->maximum->c_str(), NULL, NULL, ExprStatusType(0));
                }
            }
        }
        loaded.insert(categoryNum);
    }
}

namespace
{
    // Deprecated and should be removed in 2109
    void visitVersion1(const ProgramData::Spec& programDataSpec, EVO_Spec* spec)
    {
        int i = -1;
        for(const auto & category : programDataSpec.categories)
        {
            ++i;
            int catNumber = category->number? *category->number : i;
            spec->InsertCategory(catNumber);
            spec->RenameCategory(catNumber, category->name ? category->name->c_str() : "");
        }

        for(const auto & param : programDataSpec.param)
        {
            if (param->name || param->reference)
            {
                ProgramData::Param* programDataParam = nullptr;
                if (param->reference)
                    programDataParam = static_cast<ProgramData::Param*>(param->reference->get());
                else if (param->name)
                    programDataParam = static_cast<ProgramData::Param*>(GetBaseObjectFromName(*param->name).get());

                if (!programDataParam)
                    continue;
                
                EVO_Parameter* parameter = static_cast<EVO_Parameter*>(GetReferencedObject(*param));
                if(parameter)
                    parameter->SetLoaded();

                EVO_Parameter* spptr = spec->AllocParameter(i, param->name ? param->name->c_str() : "");

                if (ExprType(programDataParam->type ? programDataParam->type->c_str() : "").GetType() == EXPR_STRING)
                {
                    spptr->GetExpr(EVO_Parameter::NO_PARAM_EXPR)->Jam(0.0);
                    spptr->GetExpr(EVO_Parameter::NO_PARAM_EXPR)->FixType((programDataParam->type ? programDataParam->type->c_str() : ""));
                }

                for(const auto & category: programDataParam->categories)
                {
                    int catNumber = category->index? *category->index : -1;
                    if (catNumber < 0)
                        catNumber = spec->LookupCategory(category->name ? category->name->c_str() : "");
                    if (catNumber >= 0)
                    {
                        int minIndex = EVO_Spec::GetMinIndex(catNumber);
                        Expr* expr  = NULL; 
                        if(category->min)
                        {
                            expr = spptr->AllocExpr(minIndex);
                            LoadExpression(expr, *category->min);
                        }
                        if(category->typ)
                        {
                            expr = spptr->AllocExpr(minIndex + EVO_Parameter::GetSubcategoryNumber(EVO_Parameter::TYPICAL));
                            LoadExpression(expr, *category->typ);
                        }
                        if(category->max)
                        {
                            expr = spptr->AllocExpr(minIndex + EVO_Parameter::GetSubcategoryNumber(EVO_Parameter::MAXIMUM));
                            LoadExpression(expr, *category->max);
                        }
                    }
                    // else
                        // EV_AIO_ERR_1("Bad category number %d", catNumber); FIXME
                }
                spptr->FixupExprTypes(ExprType(programDataParam->type ? programDataParam->type->c_str() : ""));
            }
        } 
        // now add the category inheritance
        for(const auto& inherit : programDataSpec.categoryInherit)
            spec->InheritCategory(inherit->from? inherit->from->c_str() : "", inherit->to? inherit->to->c_str() : "");
    }
}

void BaseSymbolLoadVisitor::visit(const ProgramData::Spec& programDataSpec)
{
    if (object->GetType() != EV_SPEC)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EVO_Spec* spec = static_cast<EVO_Spec*>(object);

    if (spec == nullptr)
        return;

    spec->SetLoaded();
    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataSpec, spec);

    if (programDataSpec.syntaxVersion && *programDataSpec.syntaxVersion == 1)
    {
        // Deprecated and should be removed in 2109
        spec->SetSyntaxVersion(1);
        visitVersion1(programDataSpec, spec);
        return;
    }
    spec->SetSyntaxVersion(2);
    int numParams = 0;
    int p         = -1;
    for (auto parameterGlobal : programDataSpec.parameterGlobals)
    {
        ++p;
        if (!parameterGlobal) //__Blankline
        {
            ++numParams;
            continue;
        }

        if (!parameterGlobal->name || !parameterGlobal->expressionType)
            continue;

        BaseSymbol* ss = TR_FindSymbol(parameterGlobal->name->c_str());
        if (ss && ss->GetType() != EV_NULL_SYMBOL)
        {
            ObjectProcessorError("\nUnable to make %s as a(n) %s object.  "
                                 "%s already exists as a(n) %s object.",
                                 EV_NS(parameterGlobal->name->c_str()), EV_NS((parameterGlobal->expressionType->c_str())),
                                 EV_NS(ss->GetName()), EV_NS(ev_GetAsciiTypeStr(ss->GetType())));
            continue;
        }
        ExprType            exprType(parameterGlobal->expressionType->c_str());
        ExprFundementalType eType = exprType.GetType();
        if (eType == EXPR_ILLEGAL_TYPE)
        {
            ObjectProcessorError("Parameter %s does not have a valid type specified.", parameterGlobal->name->c_str());
            continue;
        }
        EVO_Parameter* param = spec->AllocParameterNamed(numParams++, parameterGlobal->name->c_str());
        if (eType != EXPR_NONE)
            param->FixupExprTypes(exprType);
    }
    int categorieNum = -1;
    for (auto categorie : programDataSpec.categories)
    {
        ++categorieNum;
        spec->InsertCategory(categorieNum);
        if (categorie->name)
            spec->RenameCategory(categorieNum, categorie->name->c_str());
    }

    std::set<int> loaded;
    int           i = 0;
    for (auto categorie : programDataSpec.categories)
    {
        if (loaded.find(i) == loaded.end())
            VisitCategory(spec, programDataSpec, i, loaded);
        ++i;
    }

    // Load the param global info.
    p = -1;
    for (auto parameterGlobal : programDataSpec.parameterGlobals)
    {
        ++p;
        const char* paramName = NULL;
        paramName             = parameterGlobal->name ? parameterGlobal->name->c_str() : NULL;
        EVO_Parameter* param  = NULL;
        if (parameterGlobal->comment || parameterGlobal->minimumConstraint || parameterGlobal->maximumConstraint)
            // Don't do the lookup unless we actually have one of the fields
            param = (EVO_Parameter*)TR_FindSymbol(paramName, EV_PARAM);
        if (param)
        {
            if (parameterGlobal->comment)
                param->PutComment(parameterGlobal->comment->c_str());

            // min/max constraint
            if (parameterGlobal->minimumConstraint)
            {
                Expr* expr = param->GetExpr(EVO_Parameter::MIN_CONSTRAINT);
                if (expr)
                    expr->Load(parameterGlobal->minimumConstraint->c_str(), NULL, NULL, ExprStatusType(0));
            }
            if (parameterGlobal->maximumConstraint)
            {
                Expr* expr = param->GetExpr(EVO_Parameter::MAX_CONSTRAINT);
                if (expr)
                    expr->Load(parameterGlobal->maximumConstraint->c_str(), NULL, NULL, ExprStatusType(0));
            }
        }
    }
    // Set the transaction count for all the params we created. The parameter set this
    // in it's constructor and would normally set it as needed in its SetChange
    // function. But that function is not called during load.
    for (p = 0; p < numParams; p++)
    {
        EVO_Parameter* param = spec->GetParameter(p);
        if (param)
            param->TransactionCount = ev_ExprAssignTransactionCount();
    }
}

namespace {
    void SaveParameter(EVO_Parameter* param, ProgramData::Spec_Category& rval, int catNum)
    {
        // Not saving anonymous params under the new syntax - spec gives warning.
        if (param->GetName() == NULL)
            return;

        if (catNum >= 0)
        {
            int min_index = EVO_Spec::GetMinIndex(catNum);

            // If there's only one expr defined in this category and its the TYPICAL value
            // then we output it in a simpler format.
            int                                 typIndex = param->ParamIndex(EVO_Parameter::TYPICAL, catNum);
            ProgramData::Spec_CategoryParameter rvalParameter;
            for (int ii = 0; ii < param->NumSubcategories(); ii++)
            {
                int   index = min_index + ii;
                Expr* expr  = param->GetExpr(index);
                if (expr && !param->IsInheritedExpr(index))
                {
                    rvalParameter.name = param->GetName() ?: "";
                    switch (param->GetSubcategory(index))
                    {
                    case EVO_Parameter::ParamExpression::TYPICAL:
                        rvalParameter.typical = expr->GetString();
                        break;
                    case EVO_Parameter::ParamExpression::MINIMUM:
                        rvalParameter.minimum = expr->GetString();
                        break;
                    case EVO_Parameter::ParamExpression::MAXIMUM:
                        rvalParameter.maximum = expr->GetString();
                        break;
                    default:
                        break;
                    }
                }
            }
            rval.parameters.push_back(rvalParameter);
        }
    }

    void SaveGlobalsParameter(EVO_Parameter* param, ProgramData::Spec_ParameterGlobal& rval)
    {
        // Not saving anonymous params under the new syntax - spec gives warning.
        if (param->GetName() == NULL)
            return;

        // Save name
        rval.name = param->GetName();

        // Save the type
        Expr* cell = param->GetExpr(EVO_Parameter::NO_PARAM_EXPR);
        if (cell)
            rval.expressionType = cell->GetExprType().PrintType();

        // Save the min/max constraint
        cell = param->GetExpr(EVO_Parameter::MIN_CONSTRAINT);
        if (cell && cell->GetString())
            rval.minimumConstraint = cell->GetString();
        cell = param->GetExpr(EVO_Parameter::MAX_CONSTRAINT);
        if (cell && cell->GetString())
            rval.maximumConstraint = cell->GetString();

        rval.comment = param->BaseSymbol::GetComment();
    }
}

std::shared_ptr<ProgramData::Spec> GetSpec(const BaseSymbol* object)
{
    tr_check_shm_sem_c                 CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::Spec> rval = std::shared_ptr<ProgramData::Spec>(new ProgramData::Spec());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_SPEC)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    EVO_Spec* spec = static_cast<EVO_Spec*>(const_cast<BaseSymbol*>(object));
    rval->syntaxVersion = spec->SyntaxVersion;
    // save the parameter expressions in each category
    for (int catnum = 0; catnum < spec->NumCategories; catnum++)
    {
        EVO_SpecCat* cat = spec->Category[catnum].dref();
        if (cat != NULL)
        {
            ProgramData::Spec_Category rvalCategory;
            const char*                catname = (cat->GetName());
            rvalCategory.name                  = catname ?: "";

            int inheritParent = spec->GetCategoryInheritanceParent(catnum);
            if (inheritParent >= 0)
            {
                const char* fromName = (spec->Category[inheritParent]->GetName());
                if (fromName != NULL)
                    rvalCategory.inherit = fromName;
            }

            for (int ii = 0; ii < spec->NumParameters; ii++)
            {
                EVO_Parameter* param = spec->Parameter[ii].dref();
                if (param != NULL)
                {
                    if (param->GetName() == NULL && catnum == 0)
                    { // Only Print the error out once per parameter
                        char buf[1024] = "";
                        sprintf(buf, "In spec named %s, parameter at row %d is not named and will not be saved!", spec->GetName(), ii);
                        tr_error_handler(ERR_CONTINUE, EV_OBJLOAD, TR, "ERROR_1_STR",
                                         0, __FILE__, __LINE__, buf);
                    }
                    else
                        SaveParameter(param, rvalCategory, catnum);
                }
            }
            rval->categories.push_back(rvalCategory);
        }
    }

    // save the global parameter values: comment, type, min/max constraint
    for (int ii = 0; ii < spec->NumParameters; ii++)
    {
        EVO_Parameter*                    param = spec->Parameter[ii].dref();
        ProgramData::Spec_ParameterGlobal rvalParameterGlobal;
        if (param != NULL)
        {
            // calling this with catnum = -1 makes it save the global info
            SaveGlobalsParameter(param, rvalParameterGlobal);
            rval->parameterGlobals.push_back(rvalParameterGlobal);
        }
        else
        {
            rval->parameterGlobals.push_back(rvalParameterGlobal);
            rval->parameterGlobals.back().reset();
        }
    }

    return rval;
}

#ifdef LEGACY_ASCII
boolean EVA_Mask::Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);

EVO_Mask* mask     = NULL;
const char*     maskName = GetName();


    if (GetShmAddr() != NULL)
        return TRUE;

    if (maskName)
    {
        EVO_Mask* an_obj = (EVO_Mask*)TR_FindSymbol(maskName, GetObjType());
        if (an_obj == NULL)
            return FALSE;

        boolean              request = FALSE;
        boolean              overlay = FALSE;
        InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
        {
            an_obj->Destruct(TRUE); // LTXtr11686 - add new overlay flag
          an_obj = new (BASE_SHMINFO) EVO_Mask(maskName);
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
       mask = an_obj;
    }
    else
        mask = new (BASE_SHMINFO) EVO_Mask();
    EV_ASSERT0(mask != NULL, "Mask object not initialized.");
    SetShmAddr(mask);

    if (GetAioPath() != NULL)
        mask->PutAioPathName(GetAioPath());
    if (GetAioFile() != NULL)
        mask->PutAioFileName(GetAioFile());

    CodedString	buf;
    if (GetComment() != NULL)
        mask->PutComment(buf.GetDecodeString(GetComment()));
    if (GetFlavorFilter() != NULL)
        mask->PutFlavorFilter(GetFlavorFilter());

    for (int ii = 0; ii <= last_mask; ii++)
    {

        EVA_ParamMask* msk = Mask[ii];
        if (!msk)
            continue;

        EVO_Parameter::ParamExpression mask_value = EVO_Parameter::NO_PARAM_EXPR;

        if (!msk->GetSubCatStr().empty())
        {
            mask_value = EVO_Parameter::GetParamExprTagValue(msk->GetSubCatStr().c_str());
            if (!(EVO_Parameter::IsSubcategory(mask_value) || (mask_value == EVO_Parameter::MEASURED)))
            {
                EV_AIO_ERR_1("Illegal subcat %s", msk->GetSubCatStr().c_str());
                continue;
            }
        }
        else
            continue;

        EVO_Parameter* param = (EVO_Parameter*)msk->GetParam();

        if (!param)
        {
        EV_AIO_Advisory_2("\n%s's parameter, '%s', is undefined.", 
                                                    EV_NS(maskName), EV_NS(msk->GetName())); 
        continue;
        }

        if (EVO_Parameter::IsSubcategory(EVO_Parameter::ParamExpression(mask_value)) && msk->GetCat() != NULL)
        {
        EVO_Spec* parent = param->GetParentSpec();

        int cat = parent->LookupCategory(msk->GetCat());
        
            if (cat >= 0)
                mask_value = EVO_Parameter::ParamExpression(EVO_Spec::GetMinIndex(cat) + int(EVO_Parameter::GetSubcategoryNumber(mask_value)));
        }

      mask->ChangeMask(param, mask_value);
      }

    if (DefaultStr)
    {

        EVO_Parameter::ParamExpression defval = EVO_Parameter::GetParamExprTagValue(DefaultStr);
        if (!EVO_Parameter::IsValidMask(defval))
        {
            EV_AIO_ERR_1("Illegal mask default %s", DefaultStr);
        }
        else
    {
      // LTXun09050, D. Snitily, 10/2000:
      // If there are any specs in the spec list that we didn't have explicit
      // parameter masks for then we need to add this spec to the mask. The
      // easiest way to do that is just mask the first parameter with the default,
      // then when we set the default, all the rest will be taken care of.
      // Note if there's no default or no params in the spec then there's nothing
      // we can do with the reference to the spec.
      for (int i = 0; i < numSpecs; i++)
      {
	// Specs load first so I'm relying on them to be loaded already
                EVO_Spec* spec = (EVO_Spec*)TR_FindSymbol(specList[i]);
	if (spec == NULL)
                    EV_AIO_ERR_2("Spec %s specified in Mask %s does not exist", specList[i], maskName);
	else if (!mask->MasksParamsInSpec(spec))
	{
                    EVO_Parameter* param = spec->GetParameter(0);
	  if (param == NULL)
                        EV_AIO_ERR_2("Spec %s specified in Mask %s has no parameters.\n"
			   "The reference to it in this mask will have no effect!!",
                                     specList[i], maskName);
                    else
                        mask->ChangeMask(param, defval);
                }
            }

            mask->SetDefaultMask(defval);
        }
    }
    else if (numSpecs > 0)
        EV_AIO_ERR_1("Mask %s has no default -- specifying "
		     "spec references in it will have no effect!!",
		     maskName);
    

    return TRUE;
}

boolean EVA_Param::
Load()
{
    EVO_Parameter* param = (EVO_Parameter*)TR_FindSymbol(GetName(),
                                                         GetObjType());
    if (param == NULL)
        return FALSE;

    boolean              request = FALSE;
    boolean              overlay = FALSE;
    InternalObjectValue* iov
        = ObjectProcess::RequestOverlay(param, request, overlay);
    if (iov)
        delete iov;

    if (!param->IsLoaded())
        param->SetLoaded();
    if (TR_FindSymbol(PSpec.GetObjName(), EV_SPEC))
        return TRUE;

    if (GetShmAddr() != NULL)
        return TRUE;

    (void)PSpec.GetObjAndLoad();

    return TRUE;
}

boolean EVA_Spec::
    Load()
{


    if (GetShmAddr() != NULL)
        return TRUE;

    EVO_Spec* spec = NULL;
    if (GetName() != NULL)
    {
        EVO_Spec* an_obj = (EVO_Spec*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;

        boolean              request = FALSE;
        boolean              overlay = FALSE;
        InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
        {
            an_obj->Destruct(TRUE); // LTXtr11686 - add new overlay flag
            an_obj = new (BASE_SHMINFO) EVO_Spec(GetName());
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
       spec = an_obj;
    }
    else
    {
        spec = new (BASE_SHMINFO) EVO_Spec();
    }
    EV_ASSERT0(spec != NULL, "Spec object not initialized.");
    SetShmAddr(spec);

    if (GetAioPath() != NULL)
        spec->PutAioPathName(GetAioPath());
    if (GetAioFile() != NULL)
        spec->PutAioFileName(GetAioFile());

    CodedString	buf;
    if (GetComment() != NULL)
        spec->PutComment(buf.GetDecodeString(GetComment()));
    if (GetFlavorFilter() != NULL)
        spec->PutFlavorFilter(GetFlavorFilter());

    // If we didn't set the SyntaxVersion, then either the spec is empty or
    // has no version specific fields. Set the version to 2 as the default.
    if (SyntaxVersion == 0)
      SyntaxVersion = 2;
    
    boolean status = FALSE;
    if (SyntaxVersion == 1)
      status =  LoadVersion1(spec);
    else if (SyntaxVersion == 2)
      status =  LoadVersion2(spec);

    if (status == TRUE)
      spec->SetSyntaxVersion(SyntaxVersion);

    return status;

    return true;
}

boolean EVA_Spec::LoadVersion1(EVO_Spec* spec)
{

    // first create all the categories
    int ii = 0;
    for (ii = 0; ii <= Cat.get_last(); ii++)
        if (Cat[ii])
    {
            EVA_CatLabel* cat        = Cat[ii];
        int cat_number    = (cat->GetNumber() >= 0 ? cat->GetNumber() : ii);
        spec->InsertCategory(cat_number);
            spec->RenameCategory(cat_number, cat->GetName());
    }

    for (ii = 0; ii <= Param.get_last(); ii++)
    {
        if (Param[ii] && Param[ii]->IsValid())
        {
            Param[ii]->SetOperationFlag();        /*mark the object to be loaded */
            EVA_Param* vpptr = (EVA_Param*)Param[ii]->GetObjPtr();
            if (vpptr != NULL)
            {
                const char*    param_name = vpptr->GetName();
                EVO_Parameter* spptr      = spec->AllocParameter(ii, param_name);
                vpptr->SetShmAddr(spptr);
                if (vpptr->GetAioPath() != NULL)
                    spptr->PutAioPathName(vpptr->GetAioPath());
                if (vpptr->GetAioFile() != NULL)
                    spptr->PutAioFileName(vpptr->GetAioFile());
                if (vpptr->GetType() != NULL)
                {
		  // LTXun20261 - if this is a string then need to jam 0 before we
		  // change the type. The parameter construction set this value to
		  // one and if we try to do anything with it as a string, the one
		  // will look like a valid string pointer to the expression.
		  if (ExprType(vpptr->GetType()).GetType() == EXPR_STRING)
		    spptr->GetExpr(EVO_Parameter::NO_PARAM_EXPR)->Jam(0.0);
                  spptr->GetExpr(EVO_Parameter::NO_PARAM_EXPR)->FixType(vpptr->GetType());
                }
		
		CodedString	buf;
                if (vpptr->GetComment() != NULL)
                    spptr->PutComment(buf.GetDecodeString(vpptr->GetComment()));
                if (vpptr->GetFlavorFilter() != NULL)
                    spptr->PutFlavorFilter(vpptr->GetFlavorFilter());
                int num = vpptr->GetNumCats();
                for (int jj = 0; jj < num; jj++)
                {
                    EVA_ParamCat* cat = vpptr->GetCat(jj);
                    if (cat != NULL)
                    {
                        int cat_number = cat->GetNumber();
                        if (cat_number < 0)
                            cat_number = spec->LookupCategory(cat->GetName());
                        if (cat_number >= 0)
                        {
                            int min_index = EVO_Spec::GetMinIndex(cat_number);
                            Expr* temp    = NULL; 
                            if ((cat->GetMin() != NULL)
                                && (cat->GetMin()->GetString() != NULL))
                            {
                                temp = spptr->AllocExpr(min_index);
                                if (temp != NULL)
                                    cat->GetMin()->Load(temp);
                            }
                            if ((cat->GetTyp() != NULL)
                                && (cat->GetTyp()->GetString() != NULL))
                            {
                                temp = spptr->AllocExpr(min_index
                                                        + EVO_Parameter::GetSubcategoryNumber(EVO_Parameter::TYPICAL));
                                if (temp != NULL)
                                    cat->GetTyp()->Load(temp);
                            }
                            if ((cat->GetMax() != NULL)
                                && (cat->GetMax()->GetString() != NULL))
                            {
                                temp = spptr->AllocExpr(min_index
                                                        + EVO_Parameter::GetSubcategoryNumber(EVO_Parameter::MAXIMUM));
                                if (temp != NULL)
                                    cat->GetMax()->Load(temp);
                            }
                        }
                        else
                        {
                            EV_AIO_ERR_1("Bad category number %d", cat_number);
			}
                    }
                }
                if (vpptr->GetType() != NULL)
                    spptr->FixupExprTypes(ExprType(vpptr->GetType()));
            }
        }
    }

    // now add the category inheritance
    for (ii = 0; ii <= CatInherit.get_last(); ii++)
        if (CatInherit[ii])
    {
            EVA_CatInherit* inherit = CatInherit[ii];
      spec->InheritCategory(inherit->GetFromName(), inherit->GetToName());
    }
    
    spec->SetActiveCategory(0);

    return TRUE;
}


boolean EVA_Spec::LoadVersion2(EVO_Spec* spec)
{

int numParams = 0;
int p;

  // D. Snitily, 11/99, LTXun07942:
  // Moved setup of parameter type to this first loop so the params all know their type
  // upfront. Otherwise, all the params that reference other params will be unresolved
  // and themselves as well as all their dependents will be reparsed and re-evaluated 
  // in the RetryExprLoad function.
  //
  // Also removed the last loop which did all the category inheritance because this
  // is now done in the new LoadVersion2Category function. 
      
  // create all the parameters

    for (p = 0; p < NumParamGlobalVals; p++)
    {

        if (ParamGlobalVals[p]->IsBlankLine())
        {
            numParams++;
            continue;
        }

        const char* paramName = ParamGlobalVals[p]->GetName();
        if (!paramName)
            continue;
        const char* paramType = ParamGlobalVals[p]->GetType();
        if (!paramType)
            continue;
    
    BaseSymbol* ss = TR_FindSymbol(paramName);
    
        if (ss && ss->GetType() != EV_NULL_SYMBOL)
        {

      EV_AIO_ERR_4("\nUnable to make %s as a(n) %s object.  "
                   "%s already exists as a(n) %s object.",
                   EV_NS(paramName),     EV_NS(paramType), 
                         EV_NS(ss->GetName()), EV_NS(ev_GetAsciiTypeStr(ss->GetType())));
      continue;
      }

    // don't create it if we don't have a valid type specified...
    // LTXun08468: remove restriction that the type not be EXPR_NONE. This will
    // happen if none of the parameter's columns were filled in.

     ExprType            exprType(ParamGlobalVals[p]->GetType());
     ExprFundementalType eType = exprType.GetType();

        if (eType == EXPR_ILLEGAL_TYPE)
        {

      EV_AIO_ERR_1("Parameter %s does not have a valid type specified.", paramName);
      
      continue;
      }

        EVO_Parameter* param = spec->AllocParameterNamed(numParams++, paramName);

        if (eType != EXPR_NONE)
            param->FixupExprTypes(exprType);
    }

  // diana, spr78623 - inheritance can result in a higher number category being loaded
  // first if it is the category being inherited from. This was resulting in
  // inserting the higher number category when all the lower numbers had not been
  // inserted yet, and that resulted in null entries in the spec's category array.
  // So first insert all of the categories in order to avoid these problems.
  int catNum = 0;
    for (catNum = 0; catNum <= SpecCat.get_last(); catNum++)
    {
        EVA_SpecCat* cat = SpecCat[catNum];
    spec->InsertCategory(catNum);
    if (cat->GetName())
      spec->RenameCategory(catNum, cat->GetName());
  }
  
  for (catNum = 0; catNum <= SpecCat.get_last(); catNum++)
        if (SpecCat[catNum] && !SpecCat[catNum]->IsLoaded())
      LoadVersion2Category(spec, catNum);

  // Load the param global info.
    for (p = 0; p < NumParamGlobalVals; p++)
    {
        const char* paramName = NULL;
    paramName = ParamGlobalVals[p]->GetName();
        EVO_Parameter* param  = NULL;
        if (paramName && (ParamGlobalVals[p]->GetComment() != NULL || ParamGlobalVals[p]->GetMin() != NULL || ParamGlobalVals[p]->GetMax() != NULL))
            // Don't do the lookup unless we actually have one of the fields
            param = (EVO_Parameter*)TR_FindSymbol(paramName, EV_PARAM);

        if (param)
        {
      // Comment
      CodedString buf;
      if (ParamGlobalVals[p]->GetComment() != NULL)
	param->PutComment(buf.GetDecodeString(ParamGlobalVals[p]->GetComment()));

      // min/max constraint
            if (ParamGlobalVals[p]->GetMin() != NULL)
            {
                Expr* expr = param->GetExpr(EVO_Parameter::MIN_CONSTRAINT);
	if (expr)
      expr->Load(ParamGlobalVals[p]->GetMin(), NULL, NULL, ExprStatusType(0));
      }
            if (ParamGlobalVals[p]->GetMax() != NULL)
            {
                Expr* expr = param->GetExpr(EVO_Parameter::MAX_CONSTRAINT);
	if (expr)
      expr->Load(ParamGlobalVals[p]->GetMax(), NULL, NULL, ExprStatusType(0));
      }
    }
  }

  // Set the transaction count for all the params we created. The parameter set this
  // in it's constructor and would normally set it as needed in its SetChange
  // function. But that function is not called during load.
    for (p = 0; p < numParams; p++)
    {
        EVO_Parameter* param = spec->GetParameter(p);
    if (param)
      param->TransactionCount = ev_ExprAssignTransactionCount();
  }
  

  return TRUE;
}


boolean EVA_Spec::LoadVersion2Category(EVO_Spec* spec, int catNum)
{

  // D. Snitily, 11/99, LTXun07942:
  // If this category inherits from another, then do the inheritance first.
  // This may require loading that category first as well.
  // If we don't do this then we can end up putting lots of expressions in the
  // unresolved list and processing them again at then end of loading the eva.
  // Better to incure the overhead of finding the categories here and loading
  // them in order. The disadvantage of this approach is that for all the expressions
  // explicitly defined by this category, we will parse/change them twice, once for
  // the initial inheritance and then again when the category's expressions are
  // loaded. Even so this approach was still a win.
    EVA_SpecCat* cat          = SpecCat[catNum];
  const char* inheritsFrom = cat->GetInheritFrom();
    if (inheritsFrom)
    {
    // Find the category we inherit from.
    int inheritedCat = -1;
    for (int i = 0; i <= SpecCat.get_last() && inheritedCat < 0; i++)
            if (SpecCat[i])
      if (strcmp(SpecCat[i]->GetName(), inheritsFrom) == 0)
	inheritedCat = i;

    // If we found it and it's not loaded, then load it.
    // If we didn't find it that's an error but the code trying to do the
    // inheritance will take care of that.
    if (inheritedCat >= 0  && !SpecCat[inheritedCat]->IsLoaded())
      LoadVersion2Category(spec, inheritedCat);

    spec->InheritCategory(inheritsFrom, cat->GetName());
  }
  
  // diana, 5/2008, spr119741
  // Before changing the expr being overriden in this category, first clear these
  // expr by calling Change with a NULL string -- don't want to use Reset here
  // because that sets the type to EXPR_NONE. But Parse when passed a NULL clears out 
  // the expr but leaves the type alone if it is FIXED.
  // This fixes a problem that can occur if an expression refers to one that hasn't
  // been changed yet, and the expr it inherits from causes the change to appear
  // circular. E.g. Changing a .Typ to refer to .Max, where the still inherited .Max
  // referes to .Typ, but the .Max in this category is also being overriden but
  // hasn't been changed yet and when it is changed there will be no circularity.
    for (int pIndex = 0; pIndex < cat->GetNumParams(); pIndex++)
    {
        EVA_SpecCatParam* catParam  = cat->GetParam(pIndex);
        const char*       paramName = catParam->GetName();
        EVO_Parameter*    param     = (EVO_Parameter*)TR_FindSymbol(paramName, EV_PARAM);
        if (param == NULL)
        {
	EV_AIO_Advisory_1("Parameter %s does not exist - did you neglect to specify it's type?",
		     EV_NS(paramName));
      continue;
    }

        const char* specName       = EV_NS(spec->GetName());
    const char* parentSpecName = "";
        if (param->GetParentSpec())
            parentSpecName = EV_NS(param->GetParentSpec()->GetName());

        if (strcmp(parentSpecName, specName) != 0)
        {
	// parameter is not in this spec - warn the user
	EV_AIO_Advisory_4("Parameter %s of category %s is not the member of spec %s, it is defined in spec %s",
			  EV_NS(paramName),
			  EV_NS(cat->GetName()),
			  specName,
			  parentSpecName);
        continue;
    }  
    
    EVO_Parameter::ParamExpression subCat = catParam->GetSubCategory();
        int                            cellIndex = EVO_Spec::GetMinIndex(catNum) + EVO_Parameter::GetSubcategoryNumber(subCat);
        Expr*                          expr      = param->GetExpr(cellIndex);
        if (expr)
        {
      // Clear the expr and clear its INHERITED status
      expr->Change(NULL);
      expr->ResetStatusFlag(INHERITED);
    }
  }

    for (int pIndex = 0; pIndex < cat->GetNumParams(); pIndex++)
    {
        EVA_SpecCatParam* catParam = cat->GetParam(pIndex);

        // In this syntax it is not possible for the parameter to not be named.
        const char* paramName = catParam->GetName();
        // Find the param - we made it in the first pass over the global section above.
        EVO_Parameter* param = (EVO_Parameter*)TR_FindSymbol(paramName, EV_PARAM);
        if (param == NULL)
        {
            // Advisory was issued first time through above.
            continue;
        }

        const char* specName       = EV_NS(spec->GetName());
        const char* parentSpecName = "";
        if (param->GetParentSpec())
            parentSpecName = EV_NS(param->GetParentSpec()->GetName());

        if (strcmp(parentSpecName, specName) != 0)
        {
            // Advisory was issued first time through above.
            continue;
        }

        EVO_Parameter::ParamExpression subCat    = catParam->GetSubCategory();
        int                            cellIndex = EVO_Spec::GetMinIndex(catNum) + EVO_Parameter::GetSubcategoryNumber(subCat);
        Expr*                          expr      = param->GetExpr(cellIndex);
        if (expr)
        {
      // update the expr - note that the INHERITED status was reset the first time
      // through above
      expr->Change(catParam->GetExpression());
    }
        else
        {
      expr = param->AllocExpr(cellIndex);
      if (expr)
         expr->Load(catParam->GetExpression(), NULL, NULL, ExprStatusType(0));
    }
  }
  
  cat->SetLoaded();
  

  return TRUE;
}


// EVO_Spec stuff
void EVO_Mask::
Save__vtl(FILE* parent_file_ptr, int indent)
{

    tr_check_shm_sem_c CheckSem(__FILE__, __LINE__);
    EVResource         KeyWord(EV_KEYWORD);
    
    const char* name_str     = GetName();
    FILE*       obj_file_ptr = NULL;
    // first, save the fields associated with base symbolMAKE_ENGINE
    SaveCommonFields(parent_file_ptr, indent, &obj_file_ptr);
    
    if (obj_file_ptr == NULL)
        return;
    
    // now save this object
    fprintf(obj_file_ptr, "%s%s %s {\n",
            EV_NS(Indent(indent)),
            EV_NS(ev_GetAsciiTypeStr(GetType())),
            EV_NS((name_str != NULL ? name_str : "")));

    CodedString	buf;
    const char* comment = GetComment();
    if (comment != NULL)
    {
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n",
                EV_NS(Indent(indent + 1)),
                EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
                 EV_NS(buf.GetEncodeString(comment)));
    }

    if (GetFlavorFilter() != NULL)
    {
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n",
                EV_NS(Indent(indent + 1)),
                EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)),
                 EV_NS(GetFlavorFilter()));
    }

     if (GetUserPrivacy() != BaseSymbol::Privacy::Inherit)
        fprintf (obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent (indent+1)), EV_NS(MAKE_KEYWORD (UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());

    if (HasDefaultMask())
    {
        const char* defname = EVO_Parameter::GetParamExprTag(EVO_Parameter::ParamExpression(DefaultMask));
        fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent + 1)),
	       EV_NS(MAKE_KEYWORD(EVA_MASK_DEFAULT)), EV_NS(defname));

      // LTXun09050, D. Snitily, 10/2000 --  Add references to all the specs.
        for (int i = 0; i < NumberOfSpecs(); i++)
        {
	// It should not be possible to have a spec with no name but make sure
            const char* specName = GetSpec(i)->GetName();
	if (specName)
                fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent + 1)),
		   EV_NS(ev_GetAsciiTypeStr(EV_SPEC)), specName);
      }
    }
    
    EVResource         evr(EV_SPEC);
    EVO_ParameterMask* pmask = NULL;
    EVO_Parameter*     param = NULL;
    for (int ii = 0; ii < NumParamMasks; ii++)
    {
        pmask = ParameterMask[ii].dref();
	//  EV_ASSERT0( pmask != NULL, "Parameter Mask object failed lookup.");
        if (pmask)
	  param = pmask->GetParam();
        else
            param = NULL;
	//  EV_ASSERT0( param != NULL, "Parameter reference missing from ParameterMask");
        // Having this assert needlessly terminates the save process. 
	// Because, had this section of the code continued, the user 
	// would have got a warning that the anonymous parameter would not
	// be saved, and not saving the mask for it here would be a moot point.
        // EV_ASSERT0( param->GetName() != NULL, "Parameter Name is missing");
        if (pmask != NULL && param != NULL && param->GetName() != NULL) // val_SUSTAINING_79030
	  {
	    // LTXun09050, D. Snitily, 10/2000:
	    // We don't need to save parameter masks that have the default anymore.
	    // They will be taken care of on load via the new spec reference.
	    int mask = pmask->GetMask();
            if (!HasDefaultMask() || mask != DefaultMask)
	      {
		EVO_Parameter::ParamExpression subcategory = param->GetSubcategory(mask); 
		int category = EVO_Parameter::GetCategory(mask);
		if (mask != EVO_Parameter::NO_PARAM_EXPR)
		  {
		    const char* subcatname = NULL;
		    const char* catname    = NULL; 
		    if (mask >= EVO_Parameter::START_EXTERNAL_EXPRS)
		      {
			subcatname = EVO_Parameter::GetParamExprTag(subcategory);
			catname    = (char*)param->EVO_Parameter::GetCategoryName(category); 
		      }
		    else
		      {
			subcatname = EVO_Parameter::GetParamExprTag(EVO_Parameter::ParamExpression(mask)); 
		      }
                    fprintf(obj_file_ptr, "%s%s = ",
                            EV_NS(Indent(indent + 1)), EV_NS(param->GetName()));
                    fprintf(obj_file_ptr, "%s", EV_NS(subcatname));
		    if (catname != NULL)
		      {
                        fprintf(obj_file_ptr, ".%s", EV_NS(catname));
		      }
		    fprintf(obj_file_ptr, ";\n");
		  }
		else
                    EV_AIO_ERR_1("Undefined parameter internal number %d", ii);
	      }
	  }
    }
    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
}


void EVO_Parameter::
Save__vtl(FILE* parent_file_ptr, int indent)
{

    tr_check_shm_sem_c CheckSem(__FILE__, __LINE__);

    EVO_Spec* parent = (EVO_Spec*)Parent.dref();
    EV_ASSERT0(parent != NULL, "Can't have a NULL parent spec sheet!");

    // LTXun08884: Update error handling for anonymous parent spec
    if (parent->GetName() == NULL)
    {
      // We only want to issue the error once for this spec so keep track of the 
      // spec name that had an error
      int reportError = 1;
        const char*  specName      = parent->GetFullName();
        static char* savedSpecName = NULL;
        if (savedSpecName == NULL)
        {
	savedSpecName = new char[strlen(specName) + 1];
	strcpy(savedSpecName, specName);
      }
        else if (strcmp(savedSpecName, specName) == 0)
        {
	reportError = 0;
      }

      if (reportError)
	 EV_AIO_ERR_1("Parameter %s has anonymous parent spec sheet.\nNone of the parameters in this spec will be saved!", GetName());

      return;
    }

    // Only parameter SyntaxVersion 1 writes the parameter as a top level symbol.
    // For Version 2 (and beyond?) the spec calls EVO_Parameter::SaveVersion2Syntax
    if (parent->GetSyntaxVersion() != 1)
      return;

    EVResource KeyWord(EV_KEYWORD);

    const char* name_str     = GetName();
    FILE*       obj_file_ptr = NULL;
    // first, save the fields associated with base symbol
    SaveCommonFields(parent_file_ptr, indent, &obj_file_ptr);

    if (obj_file_ptr == NULL)
        return;

    // second, save the specific object's fields
    fprintf(obj_file_ptr, "%s%s %s {\n",
            EV_NS(Indent(indent)),
            EV_NS(ev_GetAsciiTypeStr(GetType())),
            EV_NS((name_str != NULL ? name_str : "")));

    CodedString	buf;
    const char* comment = BaseSymbol::GetComment();
    if (comment != NULL)
    {
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n",
                EV_NS(Indent(indent + 1)),
                EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
                 EV_NS(buf.GetEncodeString(comment)));
    }
    if (GetFlavorFilter() != NULL)
    {
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n",
                EV_NS(Indent(indent + 1)),
                EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)),
                 EV_NS(GetFlavorFilter()));
    }

    if (GetUserPrivacy() != BaseSymbol::Privacy::Inherit)
        fprintf (obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent (indent+1)), EV_NS(MAKE_KEYWORD (UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());

    
    Expr* cell = GetExpr(NO_PARAM_EXPR);
    fprintf(obj_file_ptr, "%s%s = %s;\n",
            EV_NS(Indent(indent + 1)),
            EV_NS(MAKE_KEYWORD(EVA_TYPE)),
             EV_NS(cell->GetExprType().PrintType()));
    
    if (name_str != NULL)
        // I am not anonymous
    {
        fprintf(obj_file_ptr, "%s%s = %s;\n",
                EV_NS(Indent(indent + 1)),
                EV_NS(ev_GetAsciiTypeStr(EV_SPEC)),
                EV_NS(parent->GetName()));
    }
    
    EVResource evr(EV_SPEC);
    cell = GetExpr(MEASURED);
    if ((!cell->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        && (cell->GetValue() != TR_NO_FLOAT))
    {
        fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent + 1)),
                 EV_NS(GetParamExprTag(MEASURED)));
        cell->Save(obj_file_ptr, indent);
    }

    int old_cat = -1;
    int cat     = -1;
    
    int size    = Value.LargestDefined() + 1;
    for (int ii = 0; ii < size; ii++)
    {
        Expr* ee = GetExpr(ii);
        if (ee != NULL && !IsInheritedExpr(ii))
        {
            EVO_Parameter::ParamExpression subcat = EVO_Parameter::GetSubcategory(ii); 
            cat                                   = EVO_Parameter::GetCategory(ii);
            if (cat != old_cat)
            {
                if (old_cat != -1)
                {
                    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent + 1)));
                }
                const char* cat_name = (char*)EVO_Parameter::GetCategoryName(cat);
                if ((cat_name != NULL) && (*cat_name != '\0'))
                {
                    fprintf(obj_file_ptr, "%s%s {\n", 
                            EV_NS(Indent(indent + 1)),
                            EV_NS(cat_name));
                }
                else
                {
                    fprintf(obj_file_ptr, "%s%s[%d] {\n", 
                            EV_NS(Indent(indent + 1)),
                            EV_NS(MAKE_KEYWORD(EVA_CAT)),
                            GetCategory(ii));
                }
                old_cat = cat;
            }
            fprintf(obj_file_ptr, "%s%s = ", 
                    EV_NS(Indent(indent + 2)),
                    EV_NS(EVO_Parameter::GetParamExprTag(subcat)));
            ee->Save(obj_file_ptr, indent);
        }
    }
    if (old_cat != -1)
    {
        fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent + 1)));
    }
    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
}


void EVO_Parameter::SaveVersion2Syntax(int category, FILE* obj_file_ptr, int indent)
{
    EVResource KeyWord(EV_KEYWORD);
  
  // Not saving anonymous params under the new syntax - spec gives warning.
  if (GetName() == NULL)
    return;

    if (category >= 0)
    {
    // Save category expressions
    int min_index = EVO_Spec::GetMinIndex(category);

    // first see how many expr are defined for this param in the given category
    int numDefined = 0;
    int ii = 0;
        for (ii = 0; ii < NumSubcategories(); ii++)
      if (GetExpr(min_index + ii))
	numDefined++;
 
    // If there's only one expr defined in this category and its the TYPICAL value
    // then we output it in a simpler format.
    int typIndex = ParamIndex(TYPICAL, category);
        for (ii = 0; ii < NumSubcategories(); ii++)
        {
            int   index = min_index + ii;
            Expr* expr  = GetExpr(index);
            if (expr && !IsInheritedExpr(index))
            {
	if (numDefined == 1  && index == typIndex)
	  // The TYPICAL expression is the default so we don't need to add the subcat.
	  fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent)), GetName(),
		  expr->GetString());
	else
	  fprintf(obj_file_ptr, "%s%s.%s = \"%s\";\n", EV_NS(Indent(indent)), GetName(),
		  GetParamExprTag(GetSubcategory(index)), expr->GetString());
      }
    }
  }
    else
    {
    // Save parameter global info
    fprintf(obj_file_ptr, "%s%s {", EV_NS(Indent(indent + 1)), GetName());

    // Save the type
        Expr* cell = GetExpr(EVO_Parameter::NO_PARAM_EXPR);
        fprintf(obj_file_ptr, " %s = %s;",
                EV_NS(MAKE_KEYWORD(EVA_TYPE)), EV_NS(cell->GetExprType().PrintType()));
    
    // Save the min/max constraint
    cell = GetExpr(EVO_Parameter::MIN_CONSTRAINT);
    if (cell && cell->GetString() != NULL)
      fprintf(obj_file_ptr, " %s = \"%s\";", EV_NS(MAKE_KEYWORD(EVA_PARAM_MIN)),
	      cell->GetString());
    cell = GetExpr(EVO_Parameter::MAX_CONSTRAINT);
    if (cell && cell->GetString() != NULL)
      fprintf(obj_file_ptr, " %s = \"%s\";", EV_NS(MAKE_KEYWORD(EVA_PARAM_MAX)),
	      cell->GetString());

    // save the comment
    CodedString	buf;
        const char* comment = BaseSymbol::GetComment();
    if (comment != NULL)
            fprintf(obj_file_ptr, " %s = \"%s\";", EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
	       EV_NS(buf.GetEncodeString(comment)));

    fprintf(obj_file_ptr, " }\n");
  }
}


void EVO_Spec::SaveVersion1Syntax(FILE* obj_file_ptr, int indent)
{
    EVResource KeyWord(EV_KEYWORD);

    int ii = 0;
    for (ii = 0; ii < NumCategories; ii++)
    {
        EVO_SpecCat* catname = Category[ii].dref();
        if (catname != NULL)
        {
            const char* name = catname->GetName();
            if ((name != NULL)
                && (*name != '\0'))
            {
                fprintf(obj_file_ptr, "%s%s[%d] = %s;\n",
                        EV_NS(Indent(indent + 1)),
                        EV_NS(MAKE_KEYWORD(EVA_CAT)),
                         ii,
                         EV_NS(name));
            }
        }
    }
    
    for (ii = 0; ii < NumCategories; ii++)
    {
        int inheritParent = GetCategoryInheritanceParent(ii);
        if (inheritParent >= 0)
        {
            const char* toName   = (Category[ii]->GetName());
            const char* fromName = (Category[inheritParent]->GetName());
	    if (toName != NULL  &&  fromName != NULL)
                fprintf(obj_file_ptr, "%s%s %s %s;\n", EV_NS(Indent(indent + 1)),
			toName, EV_NS(MAKE_KEYWORD(EVA_Inherit)), fromName);
	}
    }
    
    for (ii = 0; ii < NumParameters; ii++)
    {
        EVO_Parameter* param = Parameter[ii].dref();
        if (param != NULL)
        {
            fprintf(obj_file_ptr, "%s%s[%d] = ",
                    EV_NS(Indent(indent + 1)),
                    EV_NS(ev_GetAsciiTypeStr(EV_PARAM)),
                     ii);
            if (param->GetName() != NULL)
                fprintf(obj_file_ptr, "%s;\n", EV_NS(param->GetName()));
            else
                param->Save(obj_file_ptr, indent + 1);
        }
    }
}


void EVO_Spec::SaveVersion2Syntax(FILE* obj_file_ptr, int indent)
{
    EVResource KeyWord(EV_KEYWORD);

  // save the parameter expressions in each category
    for (int catnum = 0; catnum < NumCategories; catnum++)
    {
        EVO_SpecCat* cat = Category[catnum].dref();
        if (cat != NULL)
        {
            const char* catname = (cat->GetName());
      fprintf(obj_file_ptr, "%s%s %s {\n", EV_NS(Indent(indent)),
                    EV_NS(MAKE_KEYWORD(EVA_CAT)), catname ? catname : "");

      int inheritParent = GetCategoryInheritanceParent(catnum);
            if (inheritParent >= 0)
            {
                const char* fromName = (Category[inheritParent]->GetName());
	if (fromName != NULL)
	  fprintf(obj_file_ptr, "%s%s %s;\n", EV_NS(Indent(indent + 1)),
		  EV_NS(MAKE_KEYWORD(EVA_Inherit)), fromName);
      }

            for (int ii = 0; ii < NumParameters; ii++)
            {
                EVO_Parameter* param = Parameter[ii].dref();
                if (param != NULL)
                {
                    if (param->GetName() == NULL && catnum == 0)
                    { // Only Print the error out once per parameter
	    char  buf[1024] = "";
            sprintf(buf, "In spec named %s, parameter at row %d is not named and will not be saved!", GetName(), ii);
                        tr_error_handler(ERR_CONTINUE, EV_OBJLOAD, TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__, buf);
	  }
	  else
                        param->SaveVersion2Syntax(catnum, obj_file_ptr, indent + 1);
	}
      }
      fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
    }
  }

  // save the global parameter values: comment, type, min/max constraint
  boolean didGlobalHeader = FALSE;
    for (int ii = 0; ii < NumParameters; ii++)
    {
        EVO_Parameter* param = Parameter[ii].dref();
        if (param != NULL)
        {
            if (!didGlobalHeader)
            {
	fprintf(obj_file_ptr, "%s%s {\n", EV_NS(Indent(indent)),
		EV_NS(MAKE_KEYWORD(EVA_PARAM_GLOBALS)));
	didGlobalHeader = TRUE;
      }
      // calling this with catnum = -1 makes it save the global info
            param->SaveVersion2Syntax(-1, obj_file_ptr, indent + 1);
    } 
    else 
            fprintf(obj_file_ptr, "%s %s ;\n", EV_NS(Indent(indent + 1)),
                    EV_NS(MAKE_KEYWORD(EVA_BLANK_LINE)));
  }

  if (didGlobalHeader)
    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
}


void EVO_Spec::Save__vtl(FILE* parent_file_ptr, int indent)
{

    tr_check_shm_sem_c CheckSem(__FILE__, __LINE__);

    EVResource KeyWord(EV_KEYWORD);

    const char* name_str     = GetName();
    FILE*       obj_file_ptr = NULL;

    // first, save the fields associated with base symbol */
    SaveCommonFields(parent_file_ptr, indent, &obj_file_ptr);

    if (obj_file_ptr == NULL)
        return;

    // second, save the specific object's fields
    fprintf(obj_file_ptr, "%s%s %s {\n",
            EV_NS(Indent(indent)),
            EV_NS(ev_GetAsciiTypeStr(GetType())),
            EV_NS((name_str != NULL ? name_str : "")));

    CodedString	buf;
    const char* comment = BaseSymbol::GetComment();
    if (comment != NULL)
    {
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n",
                EV_NS(Indent(indent + 1)),
                EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
                 EV_NS(buf.GetEncodeString(comment)));
    }
    if (GetFlavorFilter() != NULL)
    {
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n",
                EV_NS(Indent(indent + 1)),
                EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)),
                 EV_NS(GetFlavorFilter()));
    }
    if (GetUserPrivacy() != BaseSymbol::Privacy::Inherit)
        fprintf (obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent (indent+1)), EV_NS(MAKE_KEYWORD (UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());


    if (GetSyntaxVersion() == 1)
      SaveVersion1Syntax(obj_file_ptr, indent);
    else if (GetSyntaxVersion() == 2)
        SaveVersion2Syntax(obj_file_ptr, indent + 1);

    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
}
#endif