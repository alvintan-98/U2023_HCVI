#pragma once
#include "Object.h"
#include "client_lib/AxisInterface.h"
#include "client_lib/Common.h"

namespace UTL { class Axis; }
class EVO_Axis;

namespace LTXC
{
    namespace ObjectAccess
    {
        class AxisServantImpl : virtual public LTXC::ObjectAccess::AxisServant, virtual public ObjectServantImpl
        {
        public:
            AxisServantImpl(BaseSymbol * ptr);
            virtual ~AxisServantImpl() {}
            virtual LTXC::ObjectAccess::ObjectData Clone(std::string const &);
            
            virtual AllAxisData GetData(GetDataContext const &);

            virtual void SetComment(const std::string &Comment);
            virtual void SetNumberOfSteps(int32_t NumSteps);
            virtual void SetNumberOfSteps (const std::string & NumStepsExpr);
            virtual void SetTitle(const std::string &title);
            virtual std::string GetUnits(int32_t VarIndex);
            virtual void ChangePinFilter(int32_t VarIndex, const std::string &str);
            virtual void SetStartValue(int32_t VarIndex, const std::string &str);
            virtual void SetStopValue(int32_t VarIndex, const std::string &str);
            virtual void SetIncrementValue(int32_t VarIndex, const std::string &str);
            virtual void SetAlgorithmValue(int32_t VarIndex, const std::string &str);
            virtual void SetTarget(int32_t VarIndex, int32_t TargetIndex, const std::string &name);
            virtual void InsertTarget(int32_t VarIndex, int32_t TargetIndex, const std::string &name);
            virtual void DeleteTarget(int32_t VarIndex, int32_t TargetIndex);
            virtual void DeleteVariance(int32_t variance);
            virtual void InsertVariance(int32_t variance);
            virtual void InsertVariance(int32_t VarIndex, const LTXC::ObjectAccess::AxisVarianceData &data);
            virtual void ReplaceVariance(int32_t VarIndex, const LTXC::ObjectAccess::AxisVarianceData &data);
            virtual void SwapVariances(int32_t Row1, int32_t Row2);
				    
            UTL::Axis & get();

            EVO_Axis * getEVO_Axis();
        };
    }
}
