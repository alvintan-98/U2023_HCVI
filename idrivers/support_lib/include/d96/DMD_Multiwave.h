#pragma once
///////////////////////////////////////////////////////
// Common Helpers to AWGMW and DIGMW physical idrivers for MULTIWAVE on Diamond
///////////////////////////////////////////////////////

// This is intentionally a non self contained header file
// in order to minimize header files dependencies.
// This is acceptable with header files non visible to the user.
#include <set>
#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "templates/Traits.h"

// SPR152656 :
// do not use serializer because it is twice slower than existing code on 1 site
// results in ~dlam/tp/SPR152656/mwPte/SPR152656pte.xlsx sheet mwPte (rows with "rebase")
// MWCLOCK_USE_SERIALIZER & MWCLOCK_RESOLVE_ONCE code in /main/UTL_integration/dlam_U1709_152656/8
// turn on MWCLOCK_RESOLVE_ONCE because it is faster than existing code on 1 and 4 sites
// results in ~dlam/tp/SPR152656/mwPte/SPR152656pte.xlsx sheet mwPte (rows with "Resolve")
// replace map<osr> by property cache because it is faster than existing code on 1 and 4 sites
// results in ~dlam/tp/SPR152656/mwPte/SPR152656pte.xlsx sheet mwPte (rows with "mwPteProto1MuxDDsResolveOnceMixedhwtypesOsrmapC7")

char const BOARD_NAME_DMD[] = "DMD_MULTIWAVE";
csc::teInstrumentType const DMD_TYPE(csc::keInstrumentType_MULTI_WAVE);
unsigned int const DEFAULT_OSR = 1;
int const RESOURCE_CHANNEL_OFFSET(1);
int const MAX_LOGICAL_SLOTS(64);
// returns a per-pin indexer
UTL_PROPERTY_PINBASE_INDEXER const &indexerDef(UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
UTL_SERIALIZER_ITER::MODE const serModes[] = {UTL_SERIALIZER_ITER::PARALLEL_GROUPS, UTL_SERIALIZER_ITER::SERIAL_GROUP};

// **********
// ********** General purpose helpers **********
// helper to convert from internal UTL_WAVEFORM_TYPE to user DSP_WAVEFORM_TYPE
DSPWaveformTypeS UTL2DSPWaveformType(UTL_WAVEFORM_TYPE utlType);

// helper to return true if there are any pins of a given hwtype in the filtered pins
bool isAnyFilteredPin(utl_IPinML const &pins);

// cache helpers to synchronize per channel (not a cache per side)
#define PRINT_CACHE_2(Property, Instance, IsPrint) {                      \
  int instance(Instance & 0xfffffffe);								  			  \
  std::cout << ", " << #Property << "=" << Property->GetCache(instance);  \
  if (IsPrint)                                                            \
    std::cout << ",i1=" << instance<< ",i2=" << (instance + 1);           \
  if (Property->GetCache(instance) != Property->GetCache(instance + 1)) { \
    if (!IsPrint)                                                         \
      std::cout << ",i1=" << instance << ",i2=" << (instance + 1);        \
    std::cout << "F";                                                     \
  }                                                                       \
}

#define PRINT_CACHE_8(Property, Instance, IsPrint) {                         \
  int instance(Instance & 0xfffffff8);								  				 \
  std::cout << ", " << #Property << "=" << Property->GetCache(instance);     \
  if (IsPrint) std::cout << ",i1=" << instance << "..i8=" << (instance + 7); \
  for (int idx(1); idx < 8; ++idx, ++instance)                               \
    if (Property->GetCache(instance) != Property->GetCache(instance + 1)) {  \
      if (!IsPrint)                                                          \
        std::cout << ",i" << idx << "=" << instance                          \
                  << ",i" << (idx + 1) << "=" << (instance + 1);             \
      std::cout << "F";                                                      \
    }                                                                        \
}

// **********
// ********** Resource Descriptor helpers **********
template<int const CHANNEL_OFFSET_TB>
class UTL_RESOURCE_DSP_MW_DESCRIPTOR : public UTL_RESOURCE_DSP_DESCRIPTOR
{
public:
  UTL_RESOURCE_DSP_MW_DESCRIPTOR(std::string const &resource_type_name,
                                 int num_channels_per_board,
                                 int num_resources_per_channel,
                                 int channel_offset,
                                 evC_PinResourceType legacy_resource_type) :
    UTL_RESOURCE_DSP_DESCRIPTOR(resource_type_name, num_channels_per_board, num_resources_per_channel, channel_offset, legacy_resource_type) {
  }

  virtual ~UTL_RESOURCE_DSP_MW_DESCRIPTOR() {}

  void Initialize(int the_res_type_id, int the_first_instance_id) {
      // Call the base class Initialize(), then fix the channel id.
      UTL_RESOURCE_DESCRIPTOR::Initialize(the_res_type_id, the_first_instance_id);
      for(int idx(0); idx < my_ResourceNum; ++idx) { 
          RESOURCE_DATA &rDat(my_Instances[idx]);
          int instance(idx % (GetNumResourcesPerChannel() * GetNumChannelsPerBoard()));
          int chan((instance / GetNumResourcesPerChannel()) * GetNumResourcesPerChannel() + CHANNEL_OFFSET_TB);
          rDat.SetSlotChan(rDat.GetSlot(), chan);
      }
  }
  void GetSlotAndAdapterChannel( int resource, int &slot, int &channel ) const {
      UTL_RESOURCE_DESCRIPTOR::GetSlotAndChannel( resource, slot, channel );
      channel /= GetNumResourcesPerChannel();
      channel += GetChannelOffset();
  }
};
typedef UTL_RESOURCE_DSP_MW_DESCRIPTOR<0> UTL_RESOURCE_AWGMW_DESCRIPTOR;
typedef UTL_RESOURCE_DSP_MW_DESCRIPTOR<1> UTL_RESOURCE_DIGMW_DESCRIPTOR;

// **********
// ********** Idriver Property helpers **********
template<typename TBase, typename TValue>
class UTL_MW_PR_NUM_MUX_PM1D : public TBase
{
  typedef typename TBase::TFund TFund;
public:
  UTL_MW_PR_NUM_MUX_PM1D(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, TFund mini, TFund maxi, TFund init, unsigned muxMax) :
    TBase(propertyId, usageFlags, maxChannels, init, muxMax),
    _min(mini), _max(maxi)
  {}

  void GetConstraints(TFund &mini, TFund &maxi) const
  { mini = _min; maxi = _max; }
  
  // trick to be able to define template<> void xxx::Write(...)
  void Write(utl_IPinML const &pins, TValue const &value) {
    TBase::Write(pins, value);
  }

private:
  TFund _min, _max;
};
typedef UTL_MW_PR_NUM_MUX_PM1D<UTL_PROPERTY_FLOAT_MUX_PM1D, UTL::FloatM1D> UTL_MW_PR_FLOAT_MUX_PM1D;

template<typename Tenum>
class UTL_MW_PR_ENUM_MUX_PM1D : public UTL_PROPERTY_ENUM_MUX_PM1D<Tenum>
{
public:
  UTL_MW_PR_ENUM_MUX_PM1D(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, Tenum init, unsigned muxMax, std::vector<Tenum> const &constraints) :
    UTL_PROPERTY_ENUM_MUX_PM1D<Tenum>(propertyId, usageFlags, maxChannels, init, muxMax, constraints) {
  }
  
  // trick to be able to define template<> void xxxMW_PR_RESOLUTION::Write
  void Write(utl_IPinML const &pins, EnumM1D<Tenum> const &value) {
    UTL_PROPERTY_ENUM_MUX_PM1D<Tenum>::Write(pins, value);
  }
};

// Connect
typedef UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> UTL_MW_PR_CONNECT_STATE;
typedef UTL_PROPERTY_ENUM_MUX_PM1D<DSP_CONNECT_MODE> UTL_MW_PR_CONNECT_MODE;

typedef UTL_MW_PR_ENUM_MUX_PM1D<DSP_RESOLUTION> UTL_MW_PR_RESOLUTION;

// Sample Clock
typedef UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_SOURCE> UTL_MW_PR_CLOCK_SOURCE;
typedef UTL_PROPERTY_ENUM_MUX_PM1D<DSP_CLOCK_REF> UTL_MW_PR_CLOCK_REF;

// Trigger
typedef UTL_PROPERTY_ENUM_MUX_PM1D<CONNECT_STATE> UTL_MW_PR_TRIGGER_STATE;
typedef UTL_PROPERTY_ENUM_MUX_PM1D<DSP_TRIGGER_EVENT> UTL_MW_PR_TRIGGER_EVENT;
typedef UTL_PROPERTY_ENUM_MUX_PM1D<DSP_TRIGGER_SOURCE> UTL_MW_PR_TRIGGER_SOURCE;
class UTL_MW_PR_TRIGGER_SYNCREF : public UTL_PROPERTY_STRING_MUX_PM1D
{
public:
  UTL_MW_PR_TRIGGER_SYNCREF(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxChannels, unsigned muxMax, StringS init = "") :
    UTL_PROPERTY_STRING_MUX_PM1D(property_id, description, maxChannels, init, muxMax)
  {}

  bool Validate(utl_IPinML const &pins, StringM1D const &value) const;
  bool Validate(int hwType, StringS const &value) const;
};
typedef UTL_MW_PR_NUM_MUX_PM1D<UTL_PROPERTY_INT_MUX_PM1D, IntM1D> UTL_MW_PR_INT_MUX_PM1D;

// Miscellaneous
class UTL_MW_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
public:
  UTL_MW_PR_TIMEOUT(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, double mini, double maxi, double init) :
    UTL_PROPERTY_FLOAT_S(propertyId, usageFlags, init),
    _min(mini), _max(maxi)
  {}

  void GetConstraints(double &mini, double &maxi) const
  { mini = _min; maxi = _max; }

private:
  double _min, _max;
};

// Waveform
typedef UTL_PROPERTY_ENUM_MUX_PM1D<DSP_FILTER_TYPE> UTL_MW_PR_FILTER_TYPE;

template<typename TBase, typename TValue>
class UTL_MW_PR_NUM_PM1D_IF : public TBase
{
protected:
  static const UTL::SV_TYPE ITER_SVTYPE = TValue::TYPE;
  typedef typename TBase::TFund TFund;
  //typedef typename TBase::TValue TValue;

public:
  UTL_MW_PR_NUM_PM1D_IF(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, TFund min1, TFund max1, TFund min2, TFund max2, TFund init, unsigned muxMax, UTL_MW_PR_RESOLUTION *const PRresolution) :
    TBase(propertyId, usageFlags, maxChannels, init, muxMax),
    min1(min1), max1(max1), min2(min2), max2(max2),
    PRresolution(PRresolution)
  {}
  virtual ~UTL_MW_PR_NUM_PM1D_IF() {}

  virtual void GetConstraints(utl_IPinML const &pins, TValue &mini, TValue &maxi) const {
    DSPResolutionM1D resM1D;
    if (PRresolution->GetScalar(pins, resM1D)) {
      DSP_RESOLUTION res = resM1D.GetScalarValue();
      mini = (DSP_RESOLUTION_HR == res) ? min1 : min2;
      maxi = (DSP_RESOLUTION_HR == res) ? max1 : max2;
    }
    else {
      utl_IPinMLIter pinItr;
      utl_IREnumM1DIter resItr(resM1D, pinItr);
      utl_IRWDataM1DIter<ITER_SVTYPE> minItr(mini, pinItr);
      utl_IRWDataM1DIter<ITER_SVTYPE> maxItr(maxi, pinItr);
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        *minItr = (DSP_RESOLUTION_HR == *resItr) ? min1 : min2;
        *maxItr = (DSP_RESOLUTION_HR == *resItr) ? max1 : max2;
      }
    }
  }

protected:
  UTL_MW_PR_RESOLUTION *const PRresolution;

private:
  TFund min1, max1, min2, max2;
};
typedef UTL_MW_PR_NUM_PM1D_IF<UTL_PROPERTY_FLOAT_MUX_PM1D, UTL::FloatM1D> UTL_MW_PR_FLOAT_PM1D_IF;

// **********
// ********** DDS Clock helpers **********
// These should be in $DMD, no idrivers
double const MW_DDS2PLL_RATIO = 10.0;
// need to use long double for best precision because long long(DDS / MW_DDS_RATIO) is a very big number (as close as possible to 2^28)
long double const MW_DDS_LSB = 1e9L / (1LL << 46); // = 10 * 400e6 / 2^48

unsigned long long dds2idds(long double dds) { return static_cast<unsigned long long>(static_cast<long long>(dds / MW_DDS_LSB)); }
long double idds2dds(unsigned long long idds) { return idds * MW_DDS_LSB; }
long double const MW_DDS_MIN = idds2dds(dds2idds(350e6L)); // retrieve real value
long double const MW_DDS_MAX = idds2dds(dds2idds(390e6L)); // retrieve real value
double const MW_DDS_DEF = MW_DDS_MAX; // highest freq for best jitter
long double dds2pll(long double dds) { return dds * MW_DDS2PLL_RATIO; }

int const MAX_DDS_REF(2);

class DMD_MWClock {
public:
  static DMD_MWClock *instance();

  void setAwgProperties(int hwType, UTL_MW_PR_RESOLUTION *PRresolution, UTL_MW_PR_CLOCK_REF *PRsampleClockRef);
  void setDigProperties(int hwType, UTL_MW_PR_RESOLUTION *PRresolution, UTL_MW_PR_CLOCK_REF *PRsampleClockRef, UTL_PROPERTY_UNSIGNED_MUX_PM1D *prOsr);

  // Resolve the frequency of the DDS clocks for all sample clocks of all waveforms with AWGMW and DIGMW pins
  bool resolveDdsClock();
  double getDdsClock(int refIdx, int slot) const;
  bool isDdsClockSet(int refIdx, int slot) const;
  void ddsClockIsSet(int refIdx, int slot);
  void init();

private:
  int awgHwType;
  UTL_MW_PR_RESOLUTION *awgPRresolution;
  UTL_MW_PR_CLOCK_REF *awgPRsampleClockRef;
  int digHwType;
  UTL_MW_PR_RESOLUTION *digPRresolution;
  UTL_MW_PR_CLOCK_REF *digPRsampleClockRef;
  UTL_PROPERTY_UNSIGNED_MUX_PM1D *digPrOsr;

  bool isResolved;
  UTL_WAVEFORM_MANAGER *waveformMgr;
  typedef std::set<double> ClockSet;
  double ddsClocks[MAX_DDS_REF][MAX_LOGICAL_SLOTS];
  bool isSetDdsClocks[MAX_DDS_REF][MAX_LOGICAL_SLOTS];

  DMD_MWClock();
  ~DMD_MWClock() {}

  double fgcd(double f1, double f2) const;
  double flcm(double f1, double f2) const;
  long double resolveDdsClock(long double sampleClock);
  // Resolve the frequency of the DDS clock for a list of sample clocks
  double resolveDdsClock(ClockSet const &sampleClocks);
};
