#include <sstream>
#include <string>
#include "Axis.h"
#include "UTL_OA_Axis.h"
#include "UTL_OA_Expression.h"
#include "UTL_OA_Parameter.h"
#include "symtab.hxx"
#include "Axis.hxx"
#include "EVO_ExprVariance.hxx"
#include "EnumSupport.h"
#include <boost/bind.hpp>

namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<AXIS_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<AxisServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<AXIS_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_Axis(name.c_str());
        }

        UTL::Axis & AxisServantImpl::get()
        {
            return cast<UTL::Axis>();
        }

        EVO_Axis * AxisServantImpl::getEVO_Axis()
        {
            EVO_Axis * axis = static_cast<EVO_Axis*>(getBaseSymbol());
            if (!axis)
                throw std::runtime_error("Invalid object");
            return axis;
        }

        AxisServantImpl::AxisServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        ObjectData AxisServantImpl::Clone(std::string const & name)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            if (!IsValidObjectName(name))
                throw std::runtime_error(std::string("Object with that name already exists: ") + name);
            
            auto * ptr = getEVO_Axis();

            auto * clone = new(BASE_SHMINFO) EVO_Axis(*ptr);
            clone->Rename(name.c_str());

            auto data = GetObjectData(*uipcGetServer(), clone);
            if (!data)
                throw std::runtime_error("Failed to clone object");
            return data->first;
        }
        namespace
        {
            AxisRow GetAxisVarianceRow(EVO_Variance * ptr, GetDataContext const & context)
            {
                AxisRow ret {};
                if (!ptr)
                    return ret;

                // Guaranteed to be unique per variance
                ret.Id = reinterpret_cast<uint64_t>(ptr);

                ret.Units = ptr->GetVarianceUnit() ? : "";

                Expr* pinFilterExpr = ptr->GetPinFilterExpr();
                ret.PinFilter = GetExpressionValues(pinFilterExpr, context);

                ret.StartValue = GetExpressionValues(ptr->GetStartExpr(), context);
                ret.StopValue = GetExpressionValues(ptr->GetStopExpr(), context);
                ret.Increment = GetExpressionValues(ptr->GetIncrementExpr(), context);

                if ( ptr->GetType() == EVO_Variance::EXPRESSION )
                {
                    EVO_ExprVariance *ev = ptr->CastToExprVariance();
                    ret.Algorithm = GetExpressionValues(ev->GetAlgorithmExpr(), context);
                }

                auto targetCount = ptr->GetNumVariables();
                ret.Targets.reserve(targetCount);
                for(decltype(targetCount) it = 0; it < targetCount; ++it)
                {
                    ret.Targets.emplace_back(ptr->GetVariableName(it) ? : "");
                }

                return ret;
            }

            std::vector<AxisRow> GetAxisVarianceRows(EVO_Axis * ptr, UTL::Axis & obj, GetDataContext const & context)
            {
                std::vector<AxisRow> ret;

                auto count = ptr->GetNumVariances();
                ret.reserve(count);

                for(decltype(count) it = 0; it < count; ++it)
                {
                    EVO_Variance * var = ptr->GetVariance(it);
                    ret.push_back(GetAxisVarianceRow(var, context));
                }

                return ret;
            }
        }

        AllAxisData AxisServantImpl::GetData(GetDataContext const & context)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = getEVO_Axis();
            auto & obj = get();

            AllAxisData ret = AllAxisData();

            ret.Name = obj.GetName().operator const char *();
            ret.Comment = obj.GetComment().operator const char *();
            ret.Title = obj.GetTitle().operator const char *();

            ret.NumberOfSteps = GetExpressionValues(ptr->GetNumberOfStepsExpr(), context);

            ret.Variances = GetAxisVarianceRows(ptr, obj, context);
            
            ret.TransactionId = ptr->GetTransactionId();

            return ret;
        }

        void AxisServantImpl::SetComment(const std::string &Comment)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            SetProcessTypeAsUI ui;
            obj.SetComment(Comment.c_str());
        }
        void AxisServantImpl::SetNumberOfSteps(int32_t NumSteps)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            SetProcessTypeAsUI ui;
            obj.SetNumberOfSteps(NumSteps);
        }
        void AxisServantImpl::SetNumberOfSteps(const std::string & NumSteps)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto * axis = getEVO_Axis();

            SetProcessTypeAsUI ui;
            axis->ChangeNumberOfSteps(NumSteps.c_str());
        }

        void AxisServantImpl::SetTitle(const std::string &title)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            SetProcessTypeAsUI ui;
            obj.SetTitle(title.c_str());
        }
        std::string AxisServantImpl::GetUnits(int32_t VarIndex)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto const & obj = get();
            return obj.GetUnits(VarIndex).operator const char *();
        }

        //  use the EVO_Axis for access

        void AxisServantImpl::ChangePinFilter(int32_t VarIndex, const std::string &str)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * axis = getEVO_Axis();
            EVO_Variance *var = axis->GetVariance( VarIndex );
            
            if (!var)
                throw std::runtime_error("Invalid variance");

            SetProcessTypeAsUI ui;
            var->SetPinFilter(str.c_str());
        }

        void AxisServantImpl::SetStartValue(int32_t VarIndex, const std::string &str)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * axis = getEVO_Axis();
            EVO_Variance *var = axis->GetVariance( VarIndex );
            
            if (!var)
                throw std::runtime_error("Invalid variance");

            SetProcessTypeAsUI ui;
            var->ChangeStart (str.c_str());
        }

        void AxisServantImpl::SetStopValue(int32_t VarIndex, const std::string &str)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * axis = getEVO_Axis();
            EVO_Variance *var = axis->GetVariance( VarIndex );
            
            if (!var)
                throw std::runtime_error("Invalid variance");

            SetProcessTypeAsUI ui;
            var->ChangeStop(str.c_str());
        }

        void AxisServantImpl::SetTarget(int32_t VarIndex, int32_t TargetIndex, const std::string &name)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * axis = getEVO_Axis();
            EVO_Variance *var = axis->GetVariance( VarIndex );
            
            if (!var)
                throw std::runtime_error("Invalid variance");

            SetProcessTypeAsUI ui;
            var->SetVariableName(TargetIndex, name.c_str());
        }

        void AxisServantImpl::InsertTarget(int32_t VarIndex, int32_t TargetIndex, const std::string &name)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * axis = getEVO_Axis();
            EVO_Variance *var = axis->GetVariance( VarIndex );
            
            if (!var)
                throw std::runtime_error("Invalid variance");

            SetProcessTypeAsUI ui;
            var->InsertVariableName(TargetIndex, name.c_str());
        }

        void AxisServantImpl::DeleteTarget(int32_t VarIndex, int32_t TargetIndex)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * axis = getEVO_Axis();
            EVO_Variance *var = axis->GetVariance( VarIndex );
            
            if (!var)
                throw std::runtime_error("Invalid variance");

            SetProcessTypeAsUI ui;
            var->DelVariable(TargetIndex);
        }

        void AxisServantImpl::SetIncrementValue(int32_t VarIndex, const std::string &str)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * axis = getEVO_Axis();
            EVO_Variance *var = axis->GetVariance(VarIndex);
            
            if (!var)
                throw std::runtime_error("Invalid variance");

            SetProcessTypeAsUI ui;
            var->ChangeIncrement (str.c_str());
        }

        void AxisServantImpl::SetAlgorithmValue(int32_t VarIndex, const std::string &str)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * axis = getEVO_Axis();
            EVO_Variance *var = axis->GetVariance(VarIndex);
            
            if (!var)
                throw std::runtime_error("Invalid variance");

            if ( var->GetType() != EVO_Variance::EXPRESSION )
                throw std::runtime_error("Can not set algorithm on non-Expression variance");

            EVO_ExprVariance *ev = var->CastToExprVariance();
            if (!ev)
                throw std::runtime_error("Invalid variance");

            SetProcessTypeAsUI ui;
            ev->ChangeAlgorithm(str.c_str());
        }

        void AxisServantImpl::InsertVariance(int32_t VarIndex)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto & obj = get();
            auto * axis = getEVO_Axis();

            SetProcessTypeAsUI ui;
            axis->InsertVariance(VarIndex);
            axis->AllocVariance(EVO_Variance::EXPRESSION, VarIndex);
        }

        void AxisServantImpl::DeleteVariance(int32_t variance)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * axis = getEVO_Axis();

            SetProcessTypeAsUI ui;
            axis->DeleteVariance(variance);
        }

        namespace
        {
            void SetVariance(EVO_Variance * var, LTXC::ObjectAccess::AxisVarianceData const & data)
            {
                var->SetPinFilter(data.pins.c_str());
                var->ChangeStart(data.start.c_str());
                var->ChangeStop(data.stop.c_str());
                var->ChangeIncrement(data.increment.c_str());

                EVO_ExprVariance *ev = var->CastToExprVariance();
                if (ev)
                {
                    ev->ChangeAlgorithm(data.algorithm.c_str());
                }

                auto it = data.targets.begin(), end = data.targets.end();
                for(; it != end; ++it)
                {
                    var->AddVariableNamed(it->c_str());
                }
            }
        }

        void AxisServantImpl::InsertVariance(int32_t VarIndex, LTXC::ObjectAccess::AxisVarianceData const & data)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto & obj = get();
            auto * axis = getEVO_Axis();

            SetProcessTypeAsUI ui;

            axis->InsertVariance(VarIndex);
            axis->AllocVariance(EVO_Variance::EXPRESSION, VarIndex);
            EVO_Variance *var = axis->GetVariance(VarIndex);
            if (!var)
                throw std::runtime_error("Could not create variance");

            SetVariance(var, data);
        }
   
        void AxisServantImpl::ReplaceVariance(int32_t VarIndex, LTXC::ObjectAccess::AxisVarianceData const & data)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto & obj = get();
            auto * axis = getEVO_Axis();

            SetProcessTypeAsUI ui;

            axis->DeleteVariance(VarIndex);
            axis->InsertVariance(VarIndex);
            axis->AllocVariance(EVO_Variance::EXPRESSION, VarIndex);
            EVO_Variance *var = axis->GetVariance(VarIndex);
            if (!var)
                throw std::runtime_error("Could not create variance");

            SetVariance(var, data);
        }

        void AxisServantImpl::SwapVariances(int32_t Row1, int32_t Row2)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            if (Row1 == Row2)
                return;
            
            auto * axis = getEVO_Axis();

            SetProcessTypeAsUI ui;
            axis->SwapVariances(Row1, Row2);
        }

    }
}
