#include <UnisonDriver.h>
#include "UTLDelayManager.h"
#include "UTLPropertyManager.h"
#include "dev/UTLViSupport.h"
#include "dev/UTLDeviceSetupSupport.h"
#include "UNO_DeviceSetupEnums.h"
#include "UNO_DeviceSetupEnums.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/ResourceMemory.h"

//#include "drvDebug.h"
#include <map>
#include <set>

using namespace std;

#if 1
////////////////////////////////////////////////////////////////////
//
#ifndef DOUT
#define DOUT_1(v1) \
            do \
            { \
                dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1 <<" = " << v1 << endl; \
            } while (0)

#define DOUT_2(v1,v2) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1 <<" = "<< v1 <<", "<< #v2<<" = "<< v2<< endl; \
            } while (0)

#define DOUT_3(v1,v2,v3) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1 <<" = "<< v1 <<", "<< #v2<<" = "<< v2<<", "<< #v3<<" = "<< v3<< endl; \
            } while (0)

#define DOUT_4(v1,v2,v3,v4) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1 <<" = "<< v1 <<", "<< #v2<<" = "<< v2<<", "<< #v3<<" = "<< v3<<", "<< #v4 <<" = "<< v4<< endl; \
            } while (0)

#define DOUT_5(v1,v2,v3,v4,v5) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1 <<" = "<< v1 <<", "<< #v2<<" = "<< v2<<", "<< #v3<<" = "<< v3<<", "<< #v4 <<" = "<< v4<<", "<< #v5 <<" = "<< v5<< endl; \
            } while (0)

#define DOUT_6(v1,v2,v3,v4,v5,v6) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1 <<" = "<< v1 <<", "<< #v2<<" = "<< v2<<", "<< #v3<<" = "<< v3<<", "<< #v4 <<" = "<< v4<<", "<< #v5 <<" = "<< v5<<", "<<  #v6 <<" = "<< v6 << endl; \
            } while (0)

#define DOUT_(_1, _2, _3, _4, _5, _6, N, ...) N
#define DOUT(...) DOUT_(__VA_ARGS__,DOUT_6,DOUT_5,DOUT_4,DOUT_3,DOUT_2,DOUT_1)(__VA_ARGS__)
#endif

#ifndef DTRACE
#define DTRACE() if (1) dout<< __FILE__<<":"<<__LINE__<<": "<<"info: "<<__FUNCTION__<<endl;
#endif

#endif
namespace LTXC
{
namespace PD3x
{

struct InvalidSetup : public std::string
{
    InvalidSetup(const char *format, ...);
};

///////////////////////////////////////////////////////////////////////////////
//
class PinTypeConstraintsCache
{
public:
    static PinTypeConstraintsCache* getInstance();
    double getMinVoltage(const utl_PinSRec &srec);
    double getMaxVoltage(const utl_PinSRec &srec);
    double getMinCurrent(const utl_PinSRec &srec);
    double getMaxCurrent(const utl_PinSRec &srec);

private:
    void getPinTypeConstraints(const utl_PinSRec &srec);
    PinTypeConstraintsCache();

    std::map<int, double> minVoltage;
    std::map<int, double> maxVoltage;
    std::map<int, double> minCurrent;
    std::map<int, double> maxCurrent;

    PinTypeConstraintsCache(const PinTypeConstraintsCache&);            // No copy constructor
    PinTypeConstraintsCache& operator=(const PinTypeConstraintsCache&);    // No assignment operator
};


///////////////////////////////////////////////////////////////////////////////
//
template<typename Type>
struct Cache
{
public:
    const int increment = 80;
    std::vector<Type> data;
};

///////////////////////////////////////////////////////////////////////////////
//
FloatM1D getCache(Cache<double> &cache, const utl_IPinML &pins);
double getCache(Cache<double> &cache, const utl_PinSRec &srec);

void setCache(Cache<double> &cache, int instance, double value);
void setCache(Cache<double> &cache, const utl_PinSRec &srec, double value);
void setCache(Cache<double> &cache, const utl_IPinML &pins, const FloatM1D &value);
void setCache(Cache<double> &cache, const utl_IPinML &pins, const FloatM &value);
void setCache(Cache<double> &cache, const utl_IPinML &pins, const FloatM &value, Cache<bool> &rtvFlags);

bool getCache(Cache<bool> &cache, int instance);
void setCache(Cache<bool> &cache, int instance, bool value);
void setCache(Cache<bool> &cache, const utl_IPinML &pins, bool value);

void setFlag(Cache<int> &cache ,int instance, int flag);
bool getFlag(Cache<int> &cache ,int instance, int flag);
bool getFlag(Cache<int> &cache ,int instance, int flag1, int flag2);
bool getFlag(Cache<int> &cache ,int instance, int flag1, int flag2, int flag3);

///////////////////////////////////////////////////////////////////////////////
//
typedef  Cache<double> CacheOfDoubles;
typedef  Cache<bool>   CacheOfBools;

///////////////////////////////////////////////////////////////////////////////
//
class VI_DEVICE_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
    enum
    {
        SetVoltage = (int) UTL_DeviceSetupTaskEnum::SetVoltage,
        MaxExpectedVoltage = (int) UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,
        MaxAllowedCurrent = (int) UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,
        MinAllowedCurrent = (int) UTL_DeviceSetupTaskEnum::MinAllowedCurrent,
        SetCurrent = (int) UTL_DeviceSetupTaskEnum::SetCurrent,
        MaxExpectedCurrent = (int) UTL_DeviceSetupTaskEnum::MaxExpectedCurrent,
        MaxAllowedVoltage = (int) UTL_DeviceSetupTaskEnum::MaxAllowedVoltage,
        MinAllowedVoltage = (int) UTL_DeviceSetupTaskEnum::MinAllowedVoltage,
        SupplyConnectMode = (int) UTL_DeviceSetupTaskEnum::SupplyConnectMode,
        RemoveSupply = (int) UTL_DeviceSetupTaskEnum::RemoveSupply,
    };


    struct Setup
    {
        std::map <int, std::string> pinName;
        struct
        {
            CacheOfDoubles vForce, iForce, vRange, iRange, vClampMin, iClampMin, vClampMax, iClampMax;
        } params;

        struct
        {
            std::vector<int> vForce, iForce, vRange, iRange, vClamps, iClamps;
            Cache<int> flags;
        } tasks;

        struct
        {
            LTXC::Core::ResourceMemory<double> vForce, iForce, vRange, iRange, vClampMin, iClampMin, vClampMax, iClampMax;
            LTXC::Core::ResourceMemory<VI_CONNECT_PATH> connectPath;
        } staticResources;

        struct
        {
            LTXC::Core::ResourceMemory<double> vForce, iForce, vRange, iRange, vClampMin, iClampMin, vClampMax, iClampMax;
        } rtvResources;


        struct
        {
            CacheOfBools vForce, iForce, vRange, iRange, vClampMin, iClampMin, vClampMax, iClampMax;
        } rtv;

    };

    std::map<uint64_t, Setup> Setups;

public:
    VI_DEVICE_SETUP(UTL_DRIVER* driver, int MaxResources);
    virtual ~VI_DEVICE_SETUP();
    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) override;

    ///////////////////////////////////////////////////////////////////////////
    //
    virtual void prepare(const UTL_DeviceSetupStruct &deviceSetup);
    virtual void execute(const UTL_DeviceSetupStruct &deviceSetup);
    virtual void remove(const UTL_DeviceSetupStruct &deviceSetup);
    virtual void dump(const UTL_DeviceSetupStruct &deviceSetup);

    ///////////////////////////////////////////////////////////////////////////
    //
    template<typename PROPERTY>
    bool validatePropetry(PROPERTY *property, const utl_IPinML &pins, const UTL::FloatM1D &values);

    virtual bool validateVForce(const utl_IPinML &pins, const UTL::FloatM1D &values);
    virtual bool validateIForce(const utl_IPinML &pins, const UTL::FloatM1D &values);
    virtual bool validateVRange(const utl_IPinML &pins, const UTL::FloatM1D &values);
    virtual bool validateIRange(const utl_IPinML &pins, const UTL::FloatM1D &values);
    virtual bool validateVClampMin(const utl_IPinML &pins, const UTL::FloatM1D &values);
    virtual bool validateIClampMin(const utl_IPinML &pins, const UTL::FloatM1D &values);
    virtual bool validateVClampMax(const utl_IPinML &pins, const UTL::FloatM1D &values);
    virtual bool validateIClampMax(const utl_IPinML &pins, const UTL::FloatM1D &values);

    virtual bool validateIForceSetup(const utl_IPinML &pins, CacheOfDoubles  &force, CacheOfDoubles &range);
    virtual bool validateVForceSetup(const utl_IPinML &pins, CacheOfDoubles  &force, CacheOfDoubles &range);

    virtual void promoteVForce(const utl_IPinML &pins, CacheOfDoubles &cache);
    virtual void promoteIForce(const utl_IPinML &pins, CacheOfDoubles &cache);
    virtual void promoteVRange(const utl_IPinML &pins, CacheOfDoubles &cache);
    virtual void promoteIRange(const utl_IPinML &pins, CacheOfDoubles &cache);
    virtual void promoteVClamp(const utl_IPinML &pins, CacheOfDoubles &clampMin, CacheOfDoubles &clampMax, Cache<int>& flags);
    virtual void promoteIClamp(const utl_IPinML &pins, CacheOfDoubles &clampMin, CacheOfDoubles &clampMax, Cache<int>& flags);

    virtual void setStaticResourses(const utl_IPinML &pins, LTXC::Core::ResourceMemory<VI_CONNECT_PATH> &memory, VI_CONNECT_PATH value);
    virtual void setStaticResourses(const utl_IPinML &pins, LTXC::Core::ResourceMemory<double> &memory, CacheOfDoubles &cache, CacheOfBools& rtvFlags);
    virtual void setRtvResourses(const utl_IPinML &pins,  LTXC::Core::ResourceMemory<double> &memory, CacheOfDoubles &cache, CacheOfBools& rtvFlags);


    virtual void setVForce(Core::Register &reg, const LTXC::Core::ResourceMemory<double> &memory);
    virtual void setIForce(Core::Register &reg, const LTXC::Core::ResourceMemory<double> &memory);
    virtual void setVRange(Core::Register &reg, const LTXC::Core::ResourceMemory<double> &memory);
    virtual void setIRange(Core::Register &reg, const LTXC::Core::ResourceMemory<double> &memory);
    virtual void setVClamp(Core::Register &reg, const LTXC::Core::ResourceMemory<double> &clampMin, const LTXC::Core::ResourceMemory<double> &clampMax);
    virtual void setIClamp(Core::Register &reg, const LTXC::Core::ResourceMemory<double> &clampMin, const LTXC::Core::ResourceMemory<double> &clampMax);
    virtual void setDisconnected(Core::Register &reg,const LTXC::Core::ResourceMemory<VI_CONNECT_PATH> &memory);

    template<typename PROPERTY>
    void updatePropertyCache(const utl_IPinML &pins, PROPERTY *property, CacheOfDoubles& cache);

    template<typename PROPERTY, typename T>
    void updatePropertyCache(const utl_IPinML &pins, PROPERTY *property, T value);

    ///////////////////////////////////////////////////////////////////////////

    std::string tostr(const char *format, ...);
    ///////////////////////////////////////////////////////////////////////////
    //
    UTL_PROPERTY_STRUCT_PINML *prForceVSetup;
    UTL_PROPERTY_FLOAT_PM1D *prVForce;
    UTL_PROPERTY_FLOAT_PM1D *prVForceRange;
    UTL_PROPERTY_FLOAT_PM1D *prIClampMin;
    UTL_PROPERTY_FLOAT_PM1D *prIClampMax;

    UTL_PROPERTY_STRUCT_PINML *prForceISetup;
    UTL_PROPERTY_FLOAT_PM1D *prIForce;
    UTL_PROPERTY_FLOAT_PM1D *prIForceRange;
    UTL_PROPERTY_FLOAT_PM1D *prVClampMin;
    UTL_PROPERTY_FLOAT_PM1D *prVClampMax;

    UTL_PROPERTY_STRUCT_PINML *prConnectSetup;
    UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE> *prGateState;
    UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH> *prConnectPath;
    UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE> *prConnectMode;
    UTL_PROPERTY_ENUM_PM1D<VI_FORCE_TYPE> *prForceType;

    UTL_PROPERTY_STRUCT_PINML *prMeasureSetup;
    UTL_PROPERTY_MANAGER *propMgr;
    UTL_DRIVER *drv;

    static VI_DEVICE_SETUP *ptr;
};

}
}
