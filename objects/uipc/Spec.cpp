/**
 * Spec.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "Spec.h"
#include "UTL_OA_Spec.h"
#include "EVO_Spec.hxx"
#include "EVO_Mask.hxx"
#include "EVO_Parameter.hxx"
#include "EnumSupport.h"
#include "UTL_OA_Expression.h"
#include "UTL_OA_Parameter.h"
#include "EVO_ExprVariance.hxx"

#define SPEC_INFO_COLS_NUM 4
#define SPEC_DATA_COLS_NUM 3

namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<SPEC_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<SpecServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<SPEC_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_Spec(name.c_str());
        }

        SpecServantImpl::SpecServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {
        }

        LTXC::ObjectAccess::AllSpecData SpecServantImpl::GetData(GetDataContext const & context)
        {
            ShmSemaphore sem;
            if (!valid())
            {
                throw std::runtime_error("Invalid object");
            }

            LTXC::ObjectAccess::AllSpecData data = LTXC::ObjectAccess::AllSpecData();
            auto* spec = GetSpec();

            SetProcessTypeAsUI ui;

            data.activeCatNum = spec->GetActiveCategory();
            
            int catNumber = spec->NumberOfCategories();
            for(int i = 0; i < catNumber; ++i)
            {
                data.catNames.push_back(spec->GetCategoryName(i)?:"");
                data.catInhPars.push_back(spec->GetCategoryInheritanceParent(i));
            }

            int colNumber = SPEC_INFO_COLS_NUM + catNumber * SPEC_DATA_COLS_NUM;
            int parNumber = spec->NumberOfParameters() + 1; // +1 for last blank row
            EVO_Mask* activeMask = (EVO_Mask*)spec->GetActiveMask();
            data.rows.resize(parNumber); 
            for (int rowNumber = 0; rowNumber < parNumber; ++rowNumber)
            {
                EVO_Parameter* specPar = spec->GetParameter(rowNumber);
                LTXC::ObjectAccess::SpecRowData& specRowData = data.rows[rowNumber];
                specRowData.items.resize(colNumber);
                specRowData.isActiveMasked = false;

                if(!specPar)
                {
                    specRowData.isBlankRow = true;
                    specRowData.maskedItem = -1;

                    for (int col = 0; col < colNumber; ++col )
                    {
                        LTXC::ObjectAccess::SpecRowItem& rowItem = specRowData.items[col];
                        rowItem.isInherited = false;
                    }       
                                                                           
                }
                else
                {                                                        
                    specRowData.isBlankRow = false;
                    
                    if (activeMask == NULL)
                    { 
                        specRowData.maskedItem = SPEC_INFO_COLS_NUM + specPar->GetMaskIndex(); 
                        specRowData.isActiveMasked = true;
                    }
                    else
                    {
                        int where = activeMask->FindPMaskIndex ( specPar ); // see if mask directly calls param
                        if ( where >= 0 ) // -1 if not in mask
                        {
                            EVO_ParameterMask *pmm = activeMask->GetParameterMask( where );
                            if ( pmm )  // check in case the rug has been pulled out from under us...
                            {
                                int target_index = pmm->GetMask();
                                if ( target_index < 0 ) // its a floater ( i.e. MIN, TYP or MAX )
                                {
                                    if (target_index == -1)
                                    {
                                        specRowData.maskedItem = 3;
                                    }
                                    else
                                    {
                                        specRowData.maskedItem = SPEC_INFO_COLS_NUM + data.activeCatNum * SPEC_DATA_COLS_NUM + target_index + 5;
                                    }

                                }
                                else // fixed mask
                                {
                                    specRowData.maskedItem = SPEC_INFO_COLS_NUM + target_index;
                                } 
                            }
                            specRowData.isActiveMasked = true;
                        }
                        else
                        {
                            specRowData.maskedItem = SPEC_INFO_COLS_NUM + specPar->GetMaskIndex();
                        }
                    }
                    
                    for (int col = 0; col < colNumber; ++col )
                    {
                        LTXC::ObjectAccess::SpecRowItem& rowItem = specRowData.items[col];                        
                        rowItem.isInherited = false;
                        Expr* expr = NULL;                                            

                        switch (col)
                        {
                            case 0:
                            {                                
                                rowItem.value.Range = rowItem.value.Expr = specPar->GetName()?:"";                                
                                break;
                            }
                            case 1:
                            {                                
                                rowItem.value.Range = rowItem.value.Expr = specPar->GetComment()?:"";
                                break;
                            }
                            case 2:
                            {
                                expr = specPar->GetExpr(EVO_Parameter::SELECTED);
                                if(expr)
                                {
                                    auto data = GetExpressionValues(expr, context);
                                    rowItem.value.Valid = true;
                                    rowItem.value.Range = rowItem.value.Expr = data.Range;
                                }

                                rowItem.isInherited = specPar->IsInheritedExpr(specRowData.maskedItem - SPEC_INFO_COLS_NUM);

                                break;
                            }                                
                            case 3:
                            {
                                expr = specPar->GetExpr(EVO_Parameter::MEASURED);
                                if(expr)
                                {
                                    rowItem.value = GetExpressionValues(expr, context);
                                }
                                
                                break;
                            }                                
                            default:
                            {
                                expr = specPar->GetExpr(col - SPEC_INFO_COLS_NUM);
                                if (expr)
                                {
                                    rowItem.value = GetExpressionValues(expr, context);
                                }

                                rowItem.isInherited = specPar->IsInheritedExpr(col - SPEC_INFO_COLS_NUM);

                                break;
                            }
                        }
                    }
                }
            }

            data.Name = spec->GetName() ? : "";
            data.Comment = spec->GetComment() ? : "";
            // NOTE!! Transaction ID must be set last as Get methods aren't always const,
            // especially where Expressions are concerned.
            data.TransactionId = spec->GetTransactionId();

            return data;
        }

        void SpecServantImpl::SetCell(int row, int col, const std::string& str)
        {
            ShmSemaphore sem;            
            if(!valid())
            {
                throw std::runtime_error("Invalid object");
            }

            auto* spec = GetSpec();
            EVO_Parameter* specPar = spec->GetParameter(row);
     
            SetProcessTypeAsUI ui;
            switch (col) 
            {
                case 0:
                {
                    if(TR_FindSymbol(str.c_str()) != NULL)
                    {
                        throw std::runtime_error("That name is already in use, select another.");
                    }

                    if(!specPar) // no param, alloc it
                    {
                        specPar = spec->AllocParameter(row);
                    }

                    // Temporary solution: Should be called commented version.
                    //specPar->Rename(str.c_str());
                    spec->RenameParam(specPar, str.c_str());

                    break;
                }                
                case 1:
                {
                    if(!specPar)
                    {
                        throw std::runtime_error("Invalid EVO_Parameter");
                    }

                    // Temporary solution: Should be called commented version.
                    //specPar->PutComment(str.c_str());
                    spec->SetParamComment(specPar, str.c_str());                    

                    break;
                }                
                case 3:
                {
                    if(!specPar)
                    {
                        throw std::runtime_error("Invalid EVO_Parameter");
                    }

                    Expr* expr = specPar->GetExpr(EVO_Parameter::MEASURED);
                    if(expr == NULL)
                    {
                        expr = specPar->AllocExpr(EVO_Parameter::MEASURED );
                    }
                    if(expr)
                    {
                         expr->Change(str.c_str()); 
                    }

                    //why can not we just call this here??
                    //specPar->ChangeExpr(EVO_Parameter::MEASURED, str.c_str()); 

                    break;
                }                
                default:
                {
                    if(!specPar)
                    {
                        throw std::runtime_error("Invalid EVO_Parameter");
                    }

                    specPar->ChangeExpr(col - SPEC_INFO_COLS_NUM, str.c_str());

                    break;
                }                
            }
        }

        void SpecServantImpl::InsertCategory(int catNum)
        {
            ShmSemaphore sem;
                         
            if (!valid())
            {
                throw std::runtime_error("Invalid object");
            }

            auto* spec = GetSpec();
            SetProcessTypeAsUI ui;
            // User always see one category in editor, even if there is no any category in object.
            // So in case when there are no categories in object we have to add two at the time not to confuse user.
            if(spec->NumberOfCategories() == 0)
            {
                spec->InsertCategory(catNum);
            }

            spec->InsertCategory(catNum);
        }

        void SpecServantImpl::DeleteCategory(int catNum)
        {
            ShmSemaphore sem;
            if (!valid())
            {
                throw std::runtime_error("Invalid object");
            }

            auto* spec = GetSpec();
            SetProcessTypeAsUI ui;
            spec->DeleteCategory(catNum);
        }

        void SpecServantImpl::RenameCategory(int catNum, const std::string& str)
        {
            ShmSemaphore sem;
            if (!valid())
            {
                throw std::runtime_error("Invalid object");
            }

            auto* spec = GetSpec();
            SetProcessTypeAsUI ui;

            if(spec->NumberOfCategories() == 0)
            {
                spec->InsertCategory(catNum);
            }
            spec->RenameCategory(catNum, str.c_str());
        }

        void SpecServantImpl::SetActiveCategory(int catNum)
        {
            ShmSemaphore sem;
            if (!valid())
            {
                throw std::runtime_error("Invalid object");
            }

            auto* spec = GetSpec();
            SetProcessTypeAsUI ui;
            spec->SetActiveCategory(catNum);
        }

        void SpecServantImpl::InheritFromCategory(const std::string& fromName, const std::string& toName)
        {
            ShmSemaphore sem;
            if (!valid())
            {
                throw std::runtime_error("Invalid object");
            }

            auto* spec = GetSpec();
            SetProcessTypeAsUI ui;
            spec->InheritCategory(fromName.c_str(), toName.c_str());
        }

        void SpecServantImpl::UninheritFromCategory(const std::string& catInhParName, const std::string& catName)
        {
            ShmSemaphore sem;
            if (!valid())
            {
                throw std::runtime_error("Invalid object");
            }

            auto* spec = GetSpec();
            SetProcessTypeAsUI ui;
            spec->UninheritCategory(catInhParName.c_str(), catName.c_str());
        }

        LTXC::ObjectAccess::SpecMasks SpecServantImpl::GetMasksOfSpec()
        {
            ShmSemaphore sem;
            if (!valid())
            {
                throw std::runtime_error("Invalid object");
            }
            LTXC::ObjectAccess::SpecMasks ret {};
            auto* spec = GetSpec();

            SetProcessTypeAsUI ui;
            
            int maskCount = TR_GetNumOfNames(EV_MASK);
            if (maskCount)
            {
                EVO_Mask ** allMasks = new EVO_Mask*[maskCount];
                EV_GetObjectPtrList((BaseSymbol**)allMasks, maskCount, EV_MASK);
                
                for (int i = 0; i < maskCount; i++)
                {
                    int xx = 0, xmax = 0;
                    EVO_ParameterMask *bambi = NULL;
                    xmax = allMasks[i]->GetNumParameterMasks();
                    for ( xx=0; xx<xmax; xx++ )
                    {
                        if ( bambi = allMasks[i]->GetParameterMask(xx) )
                        {
                            if ( bambi->GetParam()->GetParentSpec() == spec )
                            {
                                ret.masks.push_back(allMasks[i]->GetName());
                                break;
                            }
                        }
                    }
                }
                delete [] allMasks;
            }
            
            if (spec->GetActiveMask() != NULL)
            {
                ret.activeMask = spec->GetActiveMask()->GetName();
            }

            return ret;
        }

        void SpecServantImpl::SetActiveMask(const std::string& maskName)
        {
            ShmSemaphore sem;
            if (!valid())
            {
                throw std::runtime_error("Invalid object");
            }

            auto* spec = GetSpec();

            SetProcessTypeAsUI ui;

            EVO_Mask* mask = (EVO_Mask*)TR_FindSymbol(maskName.c_str());
            if (mask != NULL)
            {
                mask->Register();
                mask->Setup(spec);
                //spec->SetActiveMask(mask);
            }
        }

        void SpecServantImpl::SetMask(int row, int ui_col)
        {
            ShmSemaphore sem;
            if (!valid())
            {
                throw std::runtime_error("Invalid object");
            }

            auto* spec = GetSpec();

            SetProcessTypeAsUI ui;
            int col = ui_col - SPEC_INFO_COLS_NUM;
            EVO_Parameter* specPar = spec->GetParameter(row);
            EVO_Mask* mask = (EVO_Mask*)spec->GetActiveMask();
            if (mask == NULL)
            {
                mask = new(BASE_SHMINFO) EVO_Mask();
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

        void SpecServantImpl::SetFixedMask(int row, int ui_col)
        {
            ShmSemaphore sem;
            if (!valid())
            {
                throw std::runtime_error("Invalid object");
            }

            auto* spec = GetSpec();

            SetProcessTypeAsUI ui;
            int col = ui_col - SPEC_INFO_COLS_NUM;
            EVO_Parameter* specPar = spec->GetParameter(row);
            if (specPar)
            {
                EVO_Mask* mask = (EVO_Mask*)spec->GetActiveMask();
                if (mask == NULL)
                {
                    mask = new(BASE_SHMINFO) EVO_Mask();
                }
                mask->ChangeMask( specPar, col ); // makes fixed mask
            }
        }

        void SpecServantImpl::SetMaskForColumn(int ui_col)
        {
            ShmSemaphore sem;
            if (!valid())
            {
                throw std::runtime_error("Invalid object");
            }

            auto* spec = GetSpec();

            EVO_Mask* mask = (EVO_Mask*)spec->GetActiveMask();
            if (mask == NULL)
            {
                mask = new(BASE_SHMINFO) EVO_Mask();
            }

            SetProcessTypeAsUI ui;
            int col = ui_col - SPEC_INFO_COLS_NUM;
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
                    if(specPar)
                    {
                        mask->ChangeMask(specPar, EVO_Parameter::MEASURED);
                    }
                }
            }
        }

        EVO_Spec* SpecServantImpl::GetSpec()
        {
            EVO_Spec* spec = static_cast<EVO_Spec*>(getBaseSymbol());
            if(!spec)
            {
                throw std::runtime_error("Invalid object");
            }
            return spec;
        }
    }
}
