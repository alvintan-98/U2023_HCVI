#include <thread>
#include <boost/foreach.hpp>

#include "Shmoo.h"
#include "Margin.h"
#include "ShmooData.h"
#include "ExecThread.h"

#include "UNO_Shmoo.h"
#include "UNO_Margin.h"
#include "UTL_OA_Shmoo.h"
#include "UTL_OA_Margin.h"
#include "UTL_ShmooData.h"
#include "dev/PluginManager.h"

#include "client_lib/ShmooDataInterface.h"

namespace LTXC
{
    namespace ObjectAccess
    {
        namespace
        {
            struct NoCallback {};
            struct CallbackRegistration
            {
                CallbackRegistration(LTXC::Uipc::Object & cb) : cb(cb)
                {
                    ShmooData::RegisterCallback(cb);
                }
                ~CallbackRegistration()
                {
                    ShmooData::UnregisterCallback(cb);
                }
                LTXC::Uipc::Object & cb;
            };
            template<class T>
            struct ByCharToolContext
            {
                ByCharToolContext(T * ptr) : ptr(ptr)
                {
                    ptr->SetByCharTool(true);
                }
                ~ByCharToolContext()
                {
                    ptr->SetByCharTool(false);
                }
                T * ptr;
            };
            struct SendPluginEvent
            {
                SendPluginEvent() : oldExecMode(tr_sp->run_mode_flag)
                {
                    tr_sp->run_mode_flag = EVx_EXEC_RUN;
                    LTXC::RunTime::PluginManager::GetInstance()->ProcessEvent(LTXC::RunTime::PLUGIN_EVENT_PROGRAM_ENTER_RUNNING);
                }
                ~SendPluginEvent()
                {
                    LTXC::RunTime::PluginManager::GetInstance()->ProcessEvent(LTXC::RunTime::PLUGIN_EVENT_PROGRAM_LEAVE_RUNNING);
                    tr_sp->run_mode_flag = oldExecMode;
                }
                evx_exec_modes oldExecMode;
            };
            template<class T, class TInt>
            struct DoExecuteImpl
            {
                template<typename... Args>
                struct result { typedef void type; };
                template<typename... Args>
                void operator()(LTXC::Uipc::Object cb, uint32_t loops, Args && ...  args)
                {
                    try
                    {
                        ShmSemaphore sem;
                        CallbackRegistration cbr { cb };
                        ByCharToolContext<TInt> ctx(ptr);
                        SendPluginEvent event;
                        try
                        {
                            for(uint32_t it = 0; it < loops; ++it)
                            {
                                ShmooData::SentDoneEvent() = false;
                                Execute(args...);
                                if (!ShmooData::SentDoneEvent())
                                    throw std::runtime_error("No shmoo done event seen");
                                if (UNO_Shmoo::AbortedExecution())
                                    break;
                            }
                        }
                        catch(...)
                        {
                            ShmooData::Callbacks callback { cb };
                            callback.errorOccurred(uipcObj);
                        }
                    }
                    catch(std::exception &)
                    {
                        // Ignore any UIPC errors, etc.
                    }
                }
                // Execute the whole Shmoo
                void Execute()
                {
                    obj.Execute();
                }

                void Execute(LTXC::ObjectAccess::Margin const & margin)
                {
                    ShmooData::MarginContext ctx(margin);
                    obj.Execute();
                }

                struct ToShmooPoint
                {
                    ShmooPoint operator()(Point const & point) const
                    {
                        return ShmooPoint{point.x,point.y,point.z};
                    }
                };

                // Re-execute a point or selection of points
                template<typename P>
                void Execute(std::vector<P> const & points)
                {
                    std::vector<ShmooPoint> newPoints;
                    newPoints.reserve(points.size());

                    // Transform Point to ShmooPoint
                    std::transform(
                        points.begin(), points.end(),
                        std::back_inserter(newPoints),
                        ToShmooPoint());

                    ptr->ExecuteCoord(newPoints);
                }
                LTXC::Uipc::Object uipcObj;
                T obj;
                TInt * ptr;
            };

            // Wrapper function to construct the above type easier
            template<typename T, typename TInt>
            DoExecuteImpl<T,TInt> DoExecute(LTXC::Uipc::Object uipcObj, T & obj, TInt * ptr)
            {
                return DoExecuteImpl<T,TInt>{uipcObj, obj, ptr};
            }

            template<class T>
            ByCharToolContext<T> CharToolContext(T * ptr)
            {
                return ByCharToolContext<T>{ptr};
            }
        }
        void ShmooServantImpl::Execute(const LTXC::Uipc::Object & cb, uint32_t loops)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            auto * ptr = getUNO_Shmoo();
            // Validate will throw with the 2nd argument as false
            // if there is an error - no need to check the return value
            auto ctx = CharToolContext(ptr);
            ptr->Validate(true, false);
            if (GetFunction() != 0)
                throw std::runtime_error("System already executing");

            SetFunction(std::bind(DoExecute(*this, obj, ptr), cb, loops));
            ExecuteFunction();
        }
        void ShmooServantImpl::Execute(const LTXC::Uipc::Object &cb, const std::vector<LTXC::ObjectAccess::Point> &points)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            auto * ptr = getUNO_Shmoo();
            // Validate will throw with the 2nd argument as false
            // if there is an error - no need to check the return value
            auto ctx = CharToolContext(ptr);
            ptr->Validate(false, false);
            if (GetFunction() != 0)
                throw std::runtime_error("System already executing");

            SetFunction(std::bind(DoExecute(*this, obj, ptr), cb, 1, points));
            ExecuteFunction();
        }

        void MarginServantImpl::Execute(const LTXC::Uipc::Object & cb, uint32_t loops)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            auto * ptr = getUNO_Margin();
            // Validate will throw if there is an error
            auto ctx = CharToolContext(ptr);
            ptr->ValidateForTool();
            if (GetFunction() != 0)
                throw std::runtime_error("System already executing");

            LTXC::ObjectAccess::Margin clientObj(*this);
            SetFunction(std::bind(DoExecute(*this, obj, ptr), cb, loops, clientObj));
            ExecuteFunction();
        }
    }
}
