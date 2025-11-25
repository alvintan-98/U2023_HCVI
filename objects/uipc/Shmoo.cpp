#include "Shmoo.h"
#include "Axis.h"
#include "ObjectManager.h"

#include "ExecThread.h"

#include "UTL_OA_Shmoo.h"
#include "UTL_OA_Axis.h"

#include "UNO_Shmoo.h"
#include "EVO_ExprVariance.hxx"
#include "TestProg.hxx"

#include "UTL_ShmooData.h"

#include "dev/PluginManager.h"

#include <boost/foreach.hpp>

namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<SHMOO_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<ShmooServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<SHMOO_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) UNO_Shmoo(name.c_str());
        }

        UTL::Shmoo & ShmooServantImpl::get()
        {
            return cast<UTL::Shmoo>();
        }

        UNO_Shmoo * ShmooServantImpl::getUNO_Shmoo()
        {
            UNO_Shmoo * shmoo = static_cast<UNO_Shmoo*>(getBaseSymbol());
            if (!shmoo)
                throw std::runtime_error("Invalid object");
            return shmoo;
        }

        ShmooServantImpl::ShmooServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        ObjectData ShmooServantImpl::Clone(std::string const & name)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            if (!IsValidObjectName(name))
                throw std::runtime_error(std::string("Object with that name already exists: ") + name);

            auto * clone = getUNO_Shmoo()->Clone(name);
            auto data = GetObjectData(*uipcGetServer(), clone);
            if (!data)
                throw std::runtime_error("Failed to clone object");
            return data->first;
        }

        namespace
        {
            std::vector<ShmooRow> GetAxesVector(UNO_Shmoo const * ptr, UTL::Shmoo const & obj)
            {
                std::vector<ShmooRow> ret;
                auto count = obj.GetNumberOfAxes();
                ret.reserve(count);
                for(decltype(count) it = 0; it < count; ++it)
                {
                    UTL::Axis axis = obj.GetAxis(it);
                    if (axis.Valid() && axis.GetName().Length())
                    {
                        auto axisData = ObjectManagerServantImpl::instance()->serve(axis);
                        ret.push_back(ShmooRow { axisData, ptr->GetAxisId(it) });
                    }

                }
                return ret;
            }
        }

        AllShmooData ShmooServantImpl::GetData(GetDataContext const &)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = getUNO_Shmoo();
            auto & obj = get();

            AllShmooData ret = AllShmooData();

            ret.Name = obj.GetName().operator const char *();
            ret.Comment = obj.GetComment().operator const char *();
            ret.Title = obj.GetTitle().operator const char *();

            ret.Axes = GetAxesVector(ptr, obj);

            switch(obj.GetExecType())
            {
                case UTL::SHMOO_TESTGROUP:
                    ret.ExecType = LTXC::ObjectAccess::SHMOO_TESTGROUP;
                    break;
                case UTL::SHMOO_CALLBACK:
                    ret.ExecType = LTXC::ObjectAccess::SHMOO_CALLBACK;
                    break;
                default:
                    break;
            }
            
            ret.TestGroupName = obj.GetTestGroup().operator const char *();
            auto tgName = ret.TestGroupName;
            auto dotPos = tgName.find(".");
            if (dotPos != std::string::npos)
                tgName = tgName.substr(0, dotPos);

            auto tgobj = UTL::Object::Find(tgName.c_str());
            if (tgobj.Valid() && tgobj.GetType() == UTL::OBJ_TEST)
            {
                ret.TestGroupObject = ObjectManagerServantImpl::instance()->serve(tgobj);
            }
            ret.ShmooByPin = obj.GetShmooByPin();

            // Algorithms
            ret.Algorithm = obj.GetAlgorithm().operator const char *();

            {
                UTL::StringS1D array = obj.GetAvailableAlgorithms();
                ret.AvailableAlgorithms.reserve(array.GetSize());

                UTL::RStringS1DIter it = array.Begin();
                for(; !it.End(); ++it)
                {
                    ret.AvailableAlgorithms.emplace_back((*it).operator const char *());
                }
            }

            // Formatters
            ret.Formatter = obj.GetFormatter().operator const char *();

            {
                UTL::StringS1D array = obj.GetAvailableFormatters();
                ret.AvailableFormatters.reserve(array.GetSize());

                UTL::RStringS1DIter it = array.Begin();
                for(; !it.End(); ++it)
                {
                    ret.AvailableFormatters.emplace_back((*it).operator const char *());
                }
            }
            
            ret.TransactionId = ptr->GetTransactionId();

            return ret;
        }

        void ShmooServantImpl::SetTitle(const std::string &Title)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            SetProcessTypeAsUI ui;
            obj.SetTitle(Title.c_str());
        }
        void ShmooServantImpl::SetComment(const std::string &Comment)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            SetProcessTypeAsUI ui;
            obj.SetComment(Comment.c_str());
        }
        void ShmooServantImpl::SetAxis(uint32_t Index, const LTXC::Uipc::Object &Axis)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            std::shared_ptr<LTXC::Uipc::Servant> servant = uipcGetServer()->getServant(Axis.uipcGetObjectId());
            if (!servant)
                throw std::runtime_error("Invalid Axis");
            auto axis = dynamic_cast<AxisServantImpl*>(servant.get());
            if (!axis)
                throw std::runtime_error("Invalid Axis");

            SetProcessTypeAsUI ui;
            obj.SetAxis(Index, axis->get());
        }
        void ShmooServantImpl::SetAxis(uint32_t Index, const std::string &Axis)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();

            UTL::Axis axis(UTL::Axis::Find(Axis.c_str()));
            if (!axis.Valid())
                throw std::runtime_error("Invalid Axis");
            
            SetProcessTypeAsUI ui;
            obj.SetAxis(Index, axis);
        }
        void ShmooServantImpl::DeleteAxis(int32_t Row)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            auto * shmoo = getUNO_Shmoo();

            SetProcessTypeAsUI ui;
            shmoo->DeleteAxis(Row);
        }
        void ShmooServantImpl::InsertAxis(int32_t Row, const LTXC::Uipc::Object &Axis, IndexOption Option)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            auto * shmoo = getUNO_Shmoo();

            std::shared_ptr<LTXC::Uipc::Servant> servant = uipcGetServer()->getServant(Axis.uipcGetObjectId());
            if (!servant)
                throw std::runtime_error("Invalid Axis");
            auto axis = dynamic_cast<AxisServantImpl*>(servant.get());
            if (!axis)
                throw std::runtime_error("Invalid Axis");
            
            auto axisPtr = axis->getEVO_Axis();
            if (!axisPtr)
                throw std::runtime_error("Invalid Axis");

            SetProcessTypeAsUI ui;
            shmoo->InsertAxis(Row, axisPtr, Option == BEFORE);
        }
        void ShmooServantImpl::InsertAxis(int32_t Row, const std::string &Axis, IndexOption Option)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto * shmoo = getUNO_Shmoo();

            UTL::Axis axis(UTL::Axis::Find(Axis.c_str()));
            if (!axis.Valid())
                throw std::runtime_error("Invalid Axis");

            EVO_Axis * axisPtr = static_cast<EVO_Axis*>(GetBaseSymbolFromObject(axis));
            if (!axisPtr)
                throw std::runtime_error("Invalid Axis");

            SetProcessTypeAsUI ui;
            shmoo->InsertAxis(Row, axisPtr, Option == BEFORE);
        }
        void ShmooServantImpl::SwapAxes(int32_t Row1, int32_t Row2)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            if (Row1 == Row2)
                return;

            auto * shmoo = getUNO_Shmoo();

            SetProcessTypeAsUI ui;
            shmoo->SwapAxes(Row1,Row2);
        }
        void ShmooServantImpl::MoveAxis(int32_t FromRow, int32_t ToRow, IndexOption Option)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * shmoo = getUNO_Shmoo();

            SetProcessTypeAsUI ui;
            shmoo->MoveAxis(FromRow, ToRow, Option == BEFORE);
        }
        void ShmooServantImpl::SetExecType(LTXC::ObjectAccess::ShmooExecType ExecType)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            SetProcessTypeAsUI ui;
            switch (ExecType)
            {
                case LTXC::ObjectAccess::SHMOO_TESTGROUP:
                    obj.SetExecType(UTL::SHMOO_TESTGROUP);
                    break;
                case LTXC::ObjectAccess::SHMOO_CALLBACK:
                    obj.SetExecType(UTL::SHMOO_CALLBACK);
                    break;
                default:
                    throw std::runtime_error("Invalid exec type");
            }
        }
        void ShmooServantImpl::SetTestGroup(const std::string &GroupName)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            SetProcessTypeAsUI ui;
            obj.SetTestGroup(GroupName.c_str());
        }
        void ShmooServantImpl::SetShmooByPin(bool PinMode)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            SetProcessTypeAsUI ui;
            obj.SetShmooByPin(PinMode);
        }
        void ShmooServantImpl::SetAlgorithm(const std::string &Algorithm)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            SetProcessTypeAsUI ui;
            obj.SetAlgorithm(Algorithm.c_str());
        }
        void ShmooServantImpl::SetFormatter(const std::string &Formatter)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            SetProcessTypeAsUI ui;
            obj.SetFormatter(Formatter.c_str());
        }

        namespace
        {
            struct DoRestore
            {
                void operator()()
                {
                    ShmSemaphore sem;
                    SetProcessTypeAsUI ui;
                    obj.Restore();
                }
                UTL::Shmoo obj;
            };
            struct DoCleanup
            {
                void operator()()
                {
                    ShmSemaphore sem;
                    SetProcessTypeAsUI ui;
                    obj.Cleanup();
                }
                UTL::Shmoo obj;
            };
        }
        void ShmooServantImpl::Restore()
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();

            if (GetFunction() != 0)
                throw std::runtime_error("System already executing");

            SetFunction(DoRestore{obj});
            ExecuteFunction();
        }
        void ShmooServantImpl::Cleanup()
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();

            if (GetFunction() != 0)
                throw std::runtime_error("System already executing");

            SetFunction(DoCleanup{obj});
            ExecuteFunction();
        }

        namespace
        {
            std::string ExprToString(Expr const & expr)
            {
                const char * units = expr.GetUnit() ? : "";
                std::stringstream strm;

                std::string ret;
                ev_SiteIterator Iter(EV_CURTP->GetLoadedSites());
                if (expr.IsStatusFlagSet(MULTI_VALUED))
                {
                    strm << "Site(";
                    ev_SiteNumber site = Iter.Start();
                    for (bool first = true; !Iter.Done(); site = Iter.Next())
                    {
                        if (!first)
                        {
                            strm << "<";
                            first = true;
                        }
                        strm << expr.GetValue(site) << units;
                    }
                    strm << ")";
                }
                else
                {
                    ev_SiteNumber site = Iter.Start();
                    strm << expr.GetValue(site) << units;
                }
                ret = strm.str();

                return ret;
            }
            void SetVariance(EVO_ExprVariance & variance, size_t startStep, size_t stopStep)
            {
                Expr const & expr = variance.GetFunctionExpr();
                variance.JamStep(startStep);
                std::string start = ExprToString(expr);
                variance.JamStep(stopStep);
                std::string stop = ExprToString(expr);
                variance.JamStep(0);

                variance.ChangeStart(start.c_str());
                variance.ChangeStop(stop.c_str());
            }

            void SetAxis(EVO_Axis & axis, size_t startStep, size_t stopStep)
            {    
                axis.SetCreatedByObjectAccessor();
                auto count = axis.GetNumVariances();
                for(decltype(count) it = 0; it < count; ++it)
                {
                    EVO_Variance * variance = axis.GetVariance(it);
                    if (!variance)
                        continue;
                    if ( variance->GetType() != EVO_Variance::EXPRESSION )
                        continue;
                    SetVariance(*(variance->CastToExprVariance()), startStep, stopStep);
                }
                if (startStep == stopStep)
                    axis.ChangeNumberOfSteps(0);
            }

            void IterateAxes(UNO_Shmoo & shmoo, Point const & min, Point const & max)
            {
                size_t startSteps[] = {min.x, min.y, min.z};
                size_t stopSteps[] = {max.x, max.y, max.z};

                auto count = shmoo.GetNumAxes();
                for(decltype(count) it = 0; it < count; ++it)
                {
                    EVO_Axis * axis = shmoo.GetAxis(it);
                    if (!axis)
                        continue;

                    SetAxis(*axis, startSteps[it], stopSteps[it]);
                }
            }
        }

        ObjectData ShmooServantImpl::Zoom(Point const & min, Point const & max)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            SetProcessTypeAsUI ui;

            std::string newName = BaseSymbol::MakeNewName(GetName().c_str());

            auto * clone = getUNO_Shmoo()->CloneTemporary(newName);
            auto data = GetObjectData(*uipcGetServer(), clone);
            if (!data)
                throw std::runtime_error("Failed to clone object");

            clone->SetCreatedByObjectAccessor();
            IterateAxes(*clone, min, max);


            return data->first;
        }
        std::vector<ObjectData> ShmooServantImpl::GetAxes()
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto const & obj = get();

            std::vector<ObjectData> ret;
            auto count = obj.GetNumberOfAxes();
            ret.reserve(count);
            for(decltype(count) it = 0; it < count; ++it)
            {
                UTL::Axis axis = obj.GetAxis(it);
                if (axis.Valid() && axis.GetName().Length())
                    ret.push_back(ObjectManagerServantImpl::instance()->serve(axis));
            }

            return ret;
        }
        void ShmooServantImpl::expandChildren(ObjectData & data)
        {
            data.children = std::move(GetAxes());
        }
    }
}
