#include "ShmooData.h"
#include "client_lib/ShmooDataInterface.h"
#include "EnumSupport.h"
#include "UTL_OA_Shmoo.h"
#include "ObjectManagerSupport.h"
#include "UTL_ShmooData.h"

#include <boost/foreach.hpp>
#include <boost/container/flat_map.hpp>
#include <boost/container/flat_set.hpp>
#include <boost/bind.hpp>

#include <memory>
#include <functional>

#include "UtlDatalogMethod.h"
#include "UNO_Shmoo.h"

#include "utl_ObjHdr.h"

#include "Axis.hxx"

namespace
{
    bool learning()
    {
        auto mode = UTLDatalogMethod::GetCharacterizationMode();
        return mode == UTLDatalogMethod::CHARACTERIZATION_LEARN;
    }
    struct EmptyReturnHandler
    {
        template <class T>
        bool operator()(T&&) const
        {
            return true;
        }
    };
}

namespace LTXC
{
    namespace ObjectAccess
    {
        namespace ShmooData
        {
            // Used to track that shmoo done was sent
            // MarginShmooExecute.cpp uses this to send errorOccurred
            // in case no shmoo was executed.
            bool & SentDoneEvent()
            {
                static bool value = false;
                return value;
            }

            class Publisher
            {
               public:
                Publisher() : clients() {}

                void handleShmooCallback(UTL::Shmoo const&, bool done);
                void eraseShmooData(UTL::Shmoo const& shmoo);

                typedef boost::container::flat_set<Callbacks> clients_type;
                clients_type clients;

                template <class T, class ReturnHandler = EmptyReturnHandler>
                void call(T&& func, ReturnHandler&& = EmptyReturnHandler());

                void sendSetupData(UTL::Shmoo const& shmoo,
                                   LTXC::Uipc::Object const& uipcShmoo,
                                   UTL::ShmooData const&);
                void sendPointData(LTXC::Uipc::Object const& uipcShmoo, UTL::ShmooData const&);
                void sendShmooDone(LTXC::Uipc::Object const&);

                void sendMarginBegin(LTXC::Uipc::Object const&);
                void sendMarginDone(LTXC::Uipc::Object const&);

                bool hasClients() { return !clients.empty(); }

                void addClient(LTXC::Uipc::Object const& cb) { clients.insert(cb); }
                void removeClient(LTXC::Uipc::Object const& cb) { clients.erase(cb); }

                static Publisher& instance()
                {
                    static Publisher* instance = new Publisher;
                    return *instance;
                }
            };

            // The below helper class provides a way to short-circuit
            // the call. F is the function, O is the object, R
            // is the return handler
            // If the return type of F is non-void, the return handler
            // is called with the value of f(o).
            // If the return handler returns false, the call stops.
            namespace
            {
                template <class T>
                struct CheckReturn
                {
                    template <class F, class O, class R>
                    bool operator()(F& f, O& o, R& r) const
                    {
                        return r(f(o));
                    }
                };
                template <>
                struct CheckReturn<void>
                {
                    template <class F, class O, class R>
                    bool operator()(F& f, O& o, R& r) const
                    {
                        f(o);
                        return true;
                    }
                };
            }

            template <class T, class ReturnHandler>
            void Publisher::call(T&& func, ReturnHandler&& retHandler)
            {
                if (clients.empty())
                    return;

                auto it = clients.begin();
                for (; it != clients.end();)
                {
                    try
                    {
                        // See comment above about CheckReturn
                        typedef typename T::result_type RT;
                        if (!CheckReturn<RT>()(func, *it, retHandler))
                            break;
                        ++it;
                    }
                    // If the callback failed, for any reason, remove it.
                    // A client that doesn't implement the callbacks correctly for these events
                    // is a pretty useless client to keep around
                    // Or if the client goes away during execution
                    catch (std::exception&)
                    {
                        it = clients.erase(it);
                    }
                }
            }

            namespace
            {
                Type ConvertType(UTL::ShmooData::VALUE_TYPE type)
                {
                    switch (type)
                    {
                        case UTL::ShmooData::VALUE_TMResultM:
                            return VALUE_TMResultM;
                        case UTL::ShmooData::VALUE_TMResultM1D:
                            return VALUE_TMResultM1D;
                        case UTL::ShmooData::VALUE_IntM:
                            return VALUE_IntM;
                        case UTL::ShmooData::VALUE_IntM1D:
                            return VALUE_IntM1D;
                        case UTL::ShmooData::VALUE_UnsignedM:
                            return VALUE_UnsignedM;
                        case UTL::ShmooData::VALUE_UnsignedM1D:
                            return VALUE_UnsignedM1D;
                        case UTL::ShmooData::VALUE_FloatM:
                            return VALUE_FloatM;
                        case UTL::ShmooData::VALUE_FloatM1D:
                            return VALUE_FloatM1D;
                        case UTL::ShmooData::VALUE_INVALID:
                            return VALUE_INVALID;
                    }
                    throw std::runtime_error("Unknown result type");
                }

                TM_RESULT ConvertType(UTL::TM_RESULT type)
                {
                    switch (type)
                    {
                        case UTL::TM_PASS:
                            return TM_PASS;
                        case UTL::TM_FAIL:
                            return TM_FAIL;
                        case UTL::TM_NOTEST:
                            return TM_NOTEST;
                        case UTL::TM_PARAM_FAIL:
                            return TM_PARAM_FAIL;
                        case UTL::TM_REPAIRABLE:
                            return TM_REPAIRABLE;
                        case UTL::TM_TIMEOUT:
                            return TM_TIMEOUT;
                    }
                    throw std::runtime_error("Unknown TM_RESULT value");
                }

                PinGroup ConvertPins(UTL::PinML const& pins)
                {
                    PinGroup ret{pins.GetName().operator const char*(), {}};

                    ret.pins.reserve(pins.GetNumPins());
                    for (auto it = pins.Begin(); !it.End(); ++it)
                    {
                        ret.pins.push_back((*it).GetName().operator const char*());
                    }

                    return ret;
                }

                PinGroup GetAxisPins(UTL::Shmoo const& shmoo)
                {
                    if (!shmoo.GetShmooByPin())
                        return {};

                    return ConvertPins(shmoo.GetAxis(0).GetPinFilter());
                }

                // Converts the start/stop FloatM's into a vector of AxisRange
                // for the provided sites
                std::vector<AxisRange> GetAxisRange(UTL::Axis const& axis, UTL::Sites const& sites)
                {
                    auto starts = axis.GetStartValue();
                    auto stops = axis.GetStopValue();

                    std::vector<AxisRange> ret;
                    ret.reserve(sites.GetNumSites());

                    UTL::SiteIter siter = sites.Begin();
                    for (; !siter.End(); ++siter)
                    {
                        auto site = *siter;
                        ret.push_back(AxisRange{starts[site], stops[site]});
                    }

                    return ret;
                }

                // Returns the name of the first variance sendto/parameter
                std::string GetAxisLabel(UTL::Axis const& obj)
                {
                    std::string label;
                    BaseSymbol* ptr = GetBaseSymbolFromObject(obj);
                    EVO_Axis* axis = static_cast<EVO_Axis*>(ptr);

                    // Get the label out of the variance
                    if (!axis)
                        return label;

                    EVO_Variance* var = axis->GetVariance(0);

                    if (!var)
                        return label;

                    label = var->GetVariableName(0) ?: "";
                    return label;
                }

                std::vector<Axis> GetAxes(UTL::Shmoo const& shmoo, UTL::Sites const& sites)
                {
                    std::vector<Axis> ret;
                    auto count = shmoo.GetNumberOfAxes();
                    ret.reserve(count);

                    for (decltype(count) it = 0; it < count; ++it)
                    {
                        auto axis = shmoo.GetAxis(it);

                        ret.push_back(Axis{axis.GetTitle().operator const char*(),
                                           GetAxisRange(axis, sites),
                                           axis.GetUnits().operator const char*(),
                                           GetAxisLabel(axis)});
                    }

                    return ret;
                }

                SetupData CreateSetupData(UTL::Shmoo const& shmoo, UTL::ShmooData const& data)
                {
                    auto sites = data.GetSitesList();
                    SetupData ret{data.GetNumberOfAxes(),
                                  data.GetMaxAxisCoordinate(0),
                                  data.GetMaxAxisCoordinate(1),
                                  data.GetMaxAxisCoordinate(2),
                                  data.GetMaxPinIndex(),
                                  {},
                                  {},
                                  GetAxisPins(shmoo),
                                  GetAxes(shmoo, sites)};

                    ret.sites.reserve(sites.GetNumSites());
                    UTL::SiteIter siter = sites.Begin();
                    for (; !siter.End(); ++siter)
                    {
                        ret.sites.push_back(ConvertSite(*siter));
                    }
                    ret.results.reserve(data.GetResultCount());
                    auto count = data.GetResultCount();
                    for (decltype(count) it = 0; it < count; ++it)
                    {
                        ret.results.push_back(ResultInfo{data.GetResultName(it),
                                                         ConvertType(data.GetResultType(it)),
                                                         ConvertPins(data.GetPins(it)),
                                                         data.GetResultUnits(it)});
                    }

                    return ret;
                }

                struct GetValueData
                {
                    unsigned resultIndex;
                    UTL::ShmooData const& shmoo;
                    unsigned x, y, z;
                    int pinIndex;
                    UTL::SITE site;
                };

                template <class T>
                struct SetValue
                {
                    template <typename... Args>
                    void operator()(Args&&...) const
                    {
                    }
                };
                template <>
                struct SetValue<TM_RESULT>
                {
                    void operator()(ValuesUnion& unionVal, GetValueData const& data) const
                    {
                        auto val = data.shmoo.GetTestResultValue(
                            data.resultIndex, data.site, data.x, data.y, data.z, data.pinIndex);
                        unionVal.result_value(ConvertType(val));
                    }
                };
                template <>
                struct SetValue<int>
                {
                    void operator()(ValuesUnion& unionVal, GetValueData const& data) const
                    {
                        auto val = data.shmoo.GetIntValue(data.resultIndex, data.site, data.x,
                                                          data.y, data.z, data.pinIndex);
                        unionVal.int_value(val);
                    }
                };
                template <>
                struct SetValue<unsigned>
                {
                    void operator()(ValuesUnion& unionVal, GetValueData const& data) const
                    {
                        auto val = data.shmoo.GetUnsignedValue(data.resultIndex, data.site, data.x,
                                                               data.y, data.z, data.pinIndex);
                        unionVal.uint_value(val);
                    }
                };
                template <>
                struct SetValue<double>
                {
                    void operator()(ValuesUnion& unionVal, GetValueData const& data) const
                    {
                        auto val = data.shmoo.GetFloatValue(data.resultIndex, data.site, data.x,
                                                            data.y, data.z, data.pinIndex);
                        unionVal.double_value(val);
                    }
                };
                template <>
                struct SetValue<std::vector<TM_RESULT> >
                {
                    void operator()(ValuesUnion& unionVal, GetValueData const& data) const
                    {
                        union
                        {
                            const UTL::TM_RESULT * uptr;
                            const TM_RESULT * ptr;
                        } start, stop;
                        data.shmoo.GetTestResultArrayValue(start.uptr, stop.uptr, data.resultIndex, data.site,
                                                           data.x, data.y, data.z, data.pinIndex);

                        unionVal.result1d_value(std::vector<TM_RESULT>(start.ptr, stop.ptr));
                    }
                };
                template <>
                struct SetValue<std::vector<int> >
                {
                    void operator()(ValuesUnion& unionVal, GetValueData const& data) const
                    {
                        const int* start, *stop;
                        data.shmoo.GetIntArrayValue(start, stop, data.resultIndex, data.site,
                                                    data.x, data.y, data.z, data.pinIndex);
                        unionVal.int1d_value(std::vector<int>(start, stop));
                    }
                };
                template <>
                struct SetValue<std::vector<unsigned> >
                {
                    void operator()(ValuesUnion& unionVal, GetValueData const& data) const
                    {
                        const unsigned* start, *stop;
                        data.shmoo.GetUnsignedArrayValue(start, stop, data.resultIndex, data.site,
                                                         data.x, data.y, data.z, data.pinIndex);
                        unionVal.uint1d_value(std::vector<unsigned>(start, stop));
                    }
                };
                template <>
                struct SetValue<std::vector<double> >
                {
                    void operator()(ValuesUnion& unionVal, GetValueData const& data) const
                    {
                        const double* start, *stop;
                        data.shmoo.GetFloatArrayValue(start, stop, data.resultIndex, data.site,
                                                      data.x, data.y, data.z, data.pinIndex);
                        unionVal.double1d_value(std::vector<double>(start, stop));
                    }
                };

                Results CreateResultData(UTL::ShmooData const& data,
                                         UTL::SITE site,
                                         int pinIndex,
                                         unsigned x,
                                         unsigned y,
                                         unsigned z)
                {
                    // Get the TM_RESULT for the first result
                    // if it is TM_PARAM_FAIL, check for an error message
                    std::string errorMessage;
                    if (data.IsValueValid(0, site, x, y, z, pinIndex)) {
                        auto val = data.GetTestResultValue(0, site, x, y, z, pinIndex);
                        if (val == UTL::TM_PARAM_FAIL)
                        {
                            try
                            {
                                errorMessage = data.GetErrorMessage(site, x, y, z, pinIndex);
                            }
                            catch(std::exception & ex)
                            {
                                // If there was an exception, there is no error message
                                // for this point, so don't change errorMessage.
                            }
                        }
                    }

                    Results res{ConvertSite(site), pinIndex, x, y, z, {}, errorMessage};
                    GetValueData getValData {0, data, x, y, z, pinIndex, site, };

                    unsigned count = data.GetResultCount();
                    res.data.resize(count);
                    for (unsigned it = 0; it < count; ++it)
                    {
                        getValData.resultIndex = it;
                        auto type = data.GetResultType(it);
                        auto& resData = res.data[it];
                        resData.valid = data.IsValueValid(it, site, x, y, z, pinIndex);

                        // If the value is not valid, go to the next
                        if (!resData.valid)
                            continue;

                        switch (type)
                        {
                            case UTL::ShmooData::VALUE_TMResultM:
                            {
                                typedef TM_RESULT type;
                                SetValue<type>()(resData.data, getValData);
                                break;
                            }
                            case UTL::ShmooData::VALUE_TMResultM1D:
                            {
                                typedef std::vector<TM_RESULT> type;
                                SetValue<type>()(resData.data, getValData);
                                break;
                            }
                            case UTL::ShmooData::VALUE_IntM:
                            {
                                typedef int type;
                                SetValue<type>()(resData.data, getValData);
                                break;
                            }
                            case UTL::ShmooData::VALUE_IntM1D:
                            {
                                typedef std::vector<int> type;
                                SetValue<type>()(resData.data, getValData);
                                break;
                            }
                            case UTL::ShmooData::VALUE_UnsignedM:
                            {
                                typedef unsigned type;
                                SetValue<type>()(resData.data, getValData);
                                break;
                            }
                            case UTL::ShmooData::VALUE_UnsignedM1D:
                            {
                                typedef std::vector<unsigned> type;
                                SetValue<type>()(resData.data, getValData);
                                break;
                            }
                            case UTL::ShmooData::VALUE_FloatM:
                            {
                                typedef double type;
                                SetValue<type>()(resData.data, getValData);
                                break;
                            }
                            case UTL::ShmooData::VALUE_FloatM1D:
                            {
                                typedef std::vector<double> type;
                                SetValue<type>()(resData.data, getValData);
                                break;
                            }
                            default:
                                throw std::runtime_error("Unknown result type");
                        }
                    }
                    return res;
                }
            }

            namespace
            {
                struct ShmooSetupReturnHandler
                {
                    bool operator()(bool val) const
                    {
                        if (!val)
                        {
                            UNO_Shmoo::AbortExecution(false);
                            return false;
                        }
                        
                        return true;
                    }
                };
            }

            void Publisher::sendSetupData(UTL::Shmoo const& shmoo,
                                          LTXC::Uipc::Object const& uipcShmoo,
                                          UTL::ShmooData const& data)
            {
                auto setupData = CreateSetupData(shmoo, data);
                call(boost::bind(&Callbacks::setup, _1, std::ref(uipcShmoo), std::ref(setupData)),
                    ShmooSetupReturnHandler());
            }

            void Publisher::sendPointData(LTXC::Uipc::Object const& uipcShmoo,
                                          UTL::ShmooData const& data)
            {
                std::vector<Results> res;

                auto sites = data.GetSitesList();
                auto numSites = sites.GetNumSites();
                UTL::UnsignedM x = data.GetAxisCoordinate(0);
                UTL::UnsignedM y = data.GetAxisCoordinate(1);
                UTL::UnsignedM z = data.GetAxisCoordinate(2);

                auto pinIndex = data.GetPinIndex();
                res.reserve(numSites);

                UTL::SiteIter siter = sites.Begin();
                for (; !siter.End(); ++siter)
                {
                    auto site = *siter;
                    res.push_back(
                        CreateResultData(data, site, pinIndex, x[site], y[site], z[site]));
                }

                call(boost::bind(&Callbacks::pushResult, _1, std::ref(uipcShmoo), std::ref(res)));
            }

            void Publisher::sendShmooDone(LTXC::Uipc::Object const& uipcShmoo)
            {
                call(boost::bind(&Callbacks::shmooDone, _1, std::ref(uipcShmoo)));
                // Track that shmoo done was sent
                // MarginShmooExecute.cpp uses this to send errorOccurred
                // in case no shmoo was executed.
                SentDoneEvent() = true;
            }
            void Publisher::sendMarginBegin(LTXC::Uipc::Object const& uipcMargin)
            {
                call(boost::bind(&Callbacks::marginBegin, _1, std::ref(uipcMargin)));
            }
            void Publisher::sendMarginDone(LTXC::Uipc::Object const& uipcMargin)
            {
                call(boost::bind(&Callbacks::marginDone, _1, std::ref(uipcMargin)));
            }

            // subscribe will keep track of the shmoo the client cares about
            void RegisterCallback(const LTXC::Uipc::Object& cb)
            {
                Publisher::instance().addClient(cb);
            }
            void UnregisterCallback(const LTXC::Uipc::Object& cb)
            {
                Publisher::instance().removeClient(cb);
            }

            void Publisher::handleShmooCallback(UTL::Shmoo const& shmoo, bool done)
            {
                // If the shmoo is not being tracked, return immediately
                if (!hasClients())
                    return;
                ShmSemaphore sem;
                auto servant = GetClientFromObject(shmoo);
                if (!servant)
                    return;
                auto& client = *servant;
                // Shmoo has completed, send notification and return
                if (done)
                {
                    sendShmooDone(client);
                    return;
                }

                // New data point
                auto const& data = shmoo.GetData();
                // First run send shmoo setup
                if (learning())
                    sendSetupData(shmoo, client, data);
                
                if (UNO_Shmoo::AbortedExecution())
                    return;
                
                // Send point data
                sendPointData(client, data);
            }

            MarginContext::MarginContext(LTXC::Uipc::Object const& obj) : obj(obj)
            {
                Publisher::instance().sendMarginBegin(obj);
            }
            MarginContext::~MarginContext() { Publisher::instance().sendMarginDone(obj); }
        }
    }
}

namespace
{
    void Handler(UTL::Shmoo const& shmoo, bool done)
    {
        LTXC::ObjectAccess::ShmooData::Publisher::instance().handleShmooCallback(shmoo, done);
    }

    bool InstallHandler()
    {
        UNO_Shmoo::RegisterCallback(Handler);

        return false;
    }
    bool dummyVar = InstallHandler();
}
