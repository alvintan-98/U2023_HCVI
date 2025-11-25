#pragma once
/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "dev/UnisonDriver.h"
#include "hcviProperties.h"
#include "vi/support/hcvi/config/hcviCalData.h"


class HCVI_DRIVER;

namespace LTXC {
  namespace PHX_HCVI {
    constexpr double EPSILON = 1.0e-12;

    enum GANG_MULTIPLIER: int {
      GANG_X1 = 1,
      GANG_X2,
      GANG_X3,
      GANG_X4,
      GANG_MAX = GANG_X4,
      GANG_XINVALID = 0,
    };

    // Forward declarations
    class M1dPortABBase;

    // Common Helper Functions
    FloatS addUnitForVIvalue(double value, const StringS& unit);
    int getInstanceFromRsrcItem(const Core::ResourceItem &rsrcItem);
    bool checkNoSlave(const utl_IPinML& pins, const char* errMsg);
    int getAnotherPortInstance(int instance);
    void getRelativePortsInstance(int instance, int &portAInstance, int &portBInstance, int &portABInstance);
    bool checkPortsHaveTheSameValue(const utl_IPinML& pins, const std::vector<M1dPortABBase*> dataList, const bool isReportError = true);
    bool checkIsOnlyOnePortOfChannel(const utl_IPinML& pins, const std::string property, const bool isReportError = true/*false reportWarning*/);
    UTL_ERR_CODE changeErrorCodeForDiags(const UTL_ERR_CODE &currentErrCode);
    Core::Resource detectAllAwgBusyRsrcs(const Core::Resource& rsrcs);
    std::string rsrcItem2ErrStr(const Core::ResourceItem& rsrcItem);
    std::string iPinMLIter2ErrStr(const utl_IPinMLIter& pinItr);
    void iPinML2ErrSS(const utl_IPinML& pins, std::stringstream& ss);
    Core::Resource detectAllCaptureBusyRsrcs(const Core::Resource& rsrcs);
    Core::Resource waitForCaptureBusy(const Core::Resource& rsrcs, const int usTimeout);
    bool getFlowInfo(std::ostringstream &stm, bool prependNewLine = true);

    const std::vector<std::string> CAPTURE_BSY_ITEMS{"CAPTURE_BSY_CH1", "CAPTURE_BSY_CH2"};

    constexpr double TOLERANCE(0.999);
    constexpr unsigned CH_FDAC_F_DATA_ZERO(0x8000); // zero value for CH_FDAC_F_DATA register

    // waveform trigger timer
    constexpr double AWG_TRG_TIMER_VAL_MIN(4e-6);  // min wf sample period
    constexpr double AWG_TRG_TIMER_VAL_LSB(10e-9); // wf sample period step

    struct RangeInfo {
      unsigned const calIdx;  // index of the range in the HCVICalData
      double const dval;      // sw max range [-dval, +dval]
      double const fullScale; // dac fullscale max range [-fullScale, +fullScale]
      double const lsb;       // dac lsb
      unsigned const uval;    // range register value
    };

    struct RangeCalInfo {
      unsigned const idx;     // index = unique id
      double const dval;      // sw max range [-dval, +dval]
      double const fullScale; // dac fullscale max range [-fullScale, +fullScale]
      double const lsb;       // dac lsb
      double const offset;    // cal offset
      double const gain;      // cal gain
      unsigned const uval;    // range register value
    };

    extern std::vector<RangeInfo> const rangesFI;
    extern std::vector<RangeInfo> const rangesFV;
    extern std::vector<RangeCalInfo> const rangesCI;
    extern RangeCalInfo const rangeC60V;

    // used for CH_FDAC_F_DATA and AWG_RAMDAT_VAL
    unsigned d2uFDAC(double fval, Cosmos::ConstArrayOfDouble const &calCoeff, double fullLsb);
    // used for CH_CDAC
    unsigned d2uCDAC(double fval, RangeCalInfo const &range);
    // cannot be called from Validate because there is no protection against out of range (TTR)
    double getActualRange(double userRange, double multiplier, std::vector<RangeInfo> const &ranges);

    bool check30AmodeAvailable(const utl_IPinMLIter &pinItr, const HCVI_PR_CONNECT_SETUP *prConnectSetup, const HCVI_PR_RAILS_MODE *prRailsMode, bool skipPortABCheck = false);

    // This function is providing all HCVI resources through HWAttr.
    // It should be only invoked after HCVI_DRIVER::Initialize() is complete.
    const Core::Resource &getAllHcviInstanceRsrcs();

    // cannot be called from Validate because there is no protection against out of range (TTR)
    template<typename RangeType>
    RangeType const &getHwRange(double userRange, std::vector<RangeType> const &ranges) { // userRange unganged (not checked)
      // TODO not really taking into account lsb (see padps1 getHwRangeI() as example)
      userRange = fabs(userRange) * TOLERANCE;
      for (RangeType const &range : ranges) {
        if (userRange <= range.dval)
          return range;
      }
      return ranges.back(); // last entry is default RangeInfo
    }

    class FmtStrBuffer {
    public:
      template <typename ... Args>
      FmtStrBuffer(char const *const fmt, Args const & ... args) {
        int n = snprintf(arBuf, SZ, fmt, args...);
        bOK = (n < SZ) && (n > 0);
      }

      friend std::ostream& operator << (std::ostream& os, const FmtStrBuffer& obj) {
        os << obj.getBuf();
        return os;
      }

      const char *getBuf() const { return arBuf; }
      bool isValid() const { return bOK; }

    private:
      enum {SZ = 1024};
      char arBuf[SZ];
      bool bOK;
    };

    //singleton
    class BasicTableInfo {
    public:

      //allow the external tables to be resized and be initialized at the same time as BasicTableInfo.
      class ExtInitHelper_Instance {
      protected:
        friend BasicTableInfo;
        ExtInitHelper_Instance() { getInstanceNC().externalInstanceTables.push_back(this); }
        virtual void resize(int sz) = 0;
        virtual void initElem(const utl_PinSRec& pinSRec) = 0;
      };
      class ExtInitHelper_RsrcNum {
      protected:
        friend BasicTableInfo;
        ExtInitHelper_RsrcNum() { getInstanceNC().externalRsrcNumTables.push_back(this); }
        virtual void resize(int sz) = 0;
        virtual void initElem(const Core::ResourceItem& rsrcItem) = 0;
      };
      class ExtInitHelper_AbsChnId {
      protected:
        friend BasicTableInfo;
        ExtInitHelper_AbsChnId() { getInstanceNC().externalAbsChnIdTables.push_back(this); }
        virtual void resize(int sz) = 0;
        virtual void initElem(const Core::ResourceItem& rsrcItem) = 0;
      };
      class ExtInitHelper_SegUid {
      protected:
        friend BasicTableInfo;
        ExtInitHelper_SegUid() { getInstanceNC().externalSegUidTables.push_back(this); }
        virtual void resize(int sz) = 0;
        //no initElem()
      };

    private:
      static BasicTableInfo& _getInstance() {
        static BasicTableInfo instance;
        return instance;
      }
    public:
      static BasicTableInfo& getInstanceNC() {
        return _getInstance();
      }
      static const BasicTableInfo& getInstance() {
        return _getInstance();
      }

      class InitDelegator {
        friend HCVI_DRIVER; //only the driver can correctly determine the time of initialization.
        InitDelegator(const Core::Resource& allHcviRsrcs) {
          if (!BasicTableInfo::getInstance().isInitialized())
              BasicTableInfo::getInstanceNC().initialize(allHcviRsrcs);
        }
      };
            
      bool isInitialized() const { return m_bInit; }

      //R: "R"srcNum   
      //N: Uniq"N"dx.   0, 1, 2, ....., n
      //I: "I"nstance  
      //C: Abs"C"hnId.  slotId * 32 + relChnId(0-based)
      //B: Abs"B"ankId. AbsChnId / 4
      //S: Abs"S"egId   AbsChnId / 16  .NOTICE: it's NOT SegUid.

      //fundemental mapping
      //mapping: R->N  bijection
      //mapping: N->I  bijection
      //mapping: N->C  surjection. portA and portB of a channel are related to the same absolute channel id.
      //mapping: C->N  injection.  The image is the subset of N for all portA resources.
      //mapping: C->S  surjection.
      //mapping: S->C  injection.  The image is the subset of C, the first channels of all the segments.
      int fRN(int in) const { return vR2N[in]; }
      int fNR(int in) const { return vN2R[in]; }
      int fNI(int in) const { return vN2I[in]; }
      int fIN(int in) const { return vI2N[in]; }
      int fCN(int in) const { return vC2N[in]; }
      int fNC(int in) const { return vN2C[in]; }
      int fCS(int in) const { return in / PHX_HCVI::NUM_CHANNELS_PER_SEGMENT_HCVI; }
      int fSC(int in) const { return in * PHX_HCVI::NUM_CHANNELS_PER_SEGMENT_HCVI; }
      //composite mapping
      int fRI(int in) const { return fNI(fRN(in)); }
      int fIR(int in) const { return fNR(fIN(in)); }
      int fRC(int in) const { return fNC(fRN(in)); }
      int fCR(int in) const { return fNR(fCN(in)); }
      int fIC(int in) const { return fNC(fIN(in)); }
      int fCI(int in) const { return fNI(fCN(in)); }
      //utility
      //0-based
      int fAbsChn2RelChn(int absChn) const { return absChn % PHX_HCVI::NUM_CHANNELS_PER_BOARD_HCVI; }

      int getMaxInstance() const {return maxInstance;}
      int getMaxRsrcNum () const {return maxRsrcNum ;}
      int getMaxUniqNdx () const {return maxUniqNdx ;}
      int getMaxSlotNum () const {return maxSlotNum ;}
      int getMaxSegUid  () const {return maxSegUid  ;}
      int getMaxAbsChannelId() const { return maxAbsChannelId ; }
      int getMaxAbsSegId    () const { return maxAbsSegId     ; }

      const std::vector<int>& getAllSegUid() const { return allSegUid; }
      const std::vector<int>& getAllSlotId() const { return allSlotId; }

      //get the index for accessing segUidTable from SegUid
      int fSegUid2Ndx(int segUid) const { return segUid2Ndx[segUid]; }

      //0-based
      int fN2SegRelChn(int uniqNdx) const {
        enum { numRsrcsPerSegment = NUM_RESOURCES_PER_CHANNEL_HCVI * NUM_CHANNELS_PER_SEGMENT_HCVI };
        //TODO: [HHS] if the resource layout changes, the tableOffset needs being updated.
        static const int tableOffset[numRsrcsPerSegment] = {0, 0, 1, 1, 0, 1}; //1A, 1B, 2A, 2B, 1AB, 2AB;
        return tableOffset[uniqNdx % numRsrcsPerSegment];
      } 

      //application mapping
      const Core::ResourceItem* fNRsrcItemPtr(int uniqNdx) const { return vN2RsrcItemPtr[uniqNdx]; }
            

    private:
      //used to initialize the private members and external tables.
      //only HCVI_DRIVER has the permission to do it.
      void initialize(const Core::Resource& allHcviRsrcs);
      bool m_bInit = false;
      int maxInstance = 0;
      int maxRsrcNum  = 0;
      int maxUniqNdx  = 0;
      int maxSlotNum  = 0;
      int maxSegUid   = 0;
      int maxAbsChannelId = 0;
      int maxAbsSegId     = 0;
      std::vector<int> segUid2Ndx; //value is the index for accessing segUidTable
      std::vector<int> slotId2Ndx; 
      std::vector<int> allSegUid; // value is the hcvi segment uid.
      std::vector<int> allSlotId; // value is the hcvi slot id.
      //fundemental table
      //R: "R"srcNum
      //N: Uniq"N"dx
      //I: "I"nstance
      //C: Abs"C"hnId
      std::vector<int> vR2N, vN2R, vN2I, vI2N, vC2N, vN2C;
      //application table
      std::vector<const Core::ResourceItem*> vN2RsrcItemPtr;
      //reference to external tables for initialization
      std::vector<ExtInitHelper_Instance *> externalInstanceTables ;
      std::vector<ExtInitHelper_RsrcNum  *> externalRsrcNumTables  ;
      std::vector<ExtInitHelper_AbsChnId *> externalAbsChnIdTables ;
      std::vector<ExtInitHelper_SegUid   *> externalSegUidTables   ;

    private:
      ~BasicTableInfo() = default;
      BasicTableInfo() = default;
      BasicTableInfo(const BasicTableInfo&) = delete;
      BasicTableInfo& operator = (const BasicTableInfo&) = delete;
    };


    //WARNING: all objects of the classes drived from those in N_BasicTableDerivative namespace are REQUIRED to
    //  be instantiated before UTL_DRIVER_EVENT_PROGRAM_PINMAP event handled in the driver (HCVI_DRIVER::ProcessEvent).
    namespace N_BasicTableDerivative
    {

      //class interfaces for applications
      template <typename T>
      class RsrcNumTable: protected BasicTableInfo::ExtInitHelper_RsrcNum {
      public:
        RsrcNumTable(const RsrcNumTable&) = delete;
        RsrcNumTable& operator = (const RsrcNumTable&) = delete;

        RsrcNumTable(const T& initVal = T())
          : initVal(initVal)
        {   }

        unsigned size() const { return arr.size(); }
            
        typename std::vector<T>::reference operator[](typename std::vector<T>::size_type rsrcNum)  {
          return arr[(BasicTableInfo::getInstance().fRN(rsrcNum))];
        };

        typename std::vector<T>::const_reference operator[](typename std::vector<T>::size_type rsrcNum) const {
          return arr[(BasicTableInfo::getInstance().fRN(rsrcNum))];
        };

        typename std::vector<T>::reference operator[](const Core::ResourceItem& rsrcItem)  {
          return operator[](rsrcItem.getRsrcNum());
        };

        typename std::vector<T>::const_reference operator[](const Core::ResourceItem& rsrcItem) const {
          return operator[](rsrcItem.getRsrcNum());
        };

        typename std::vector<T>::reference operator[](const Core::Resource& rsrc)  {
          return operator[](rsrc.getFirstResourceItem());
        };

        typename std::vector<T>::const_reference operator[](const Core::Resource& rsrc) const {
          return operator[](rsrc.getFirstResourceItem());
        };

        const T initVal;
            
      protected:
        //called by BasicTableInfo::Initialize()
        void initElem(const Core::ResourceItem& rsrcItem) override { }
      private:
        //called by BasicTableInfo::Initialize()
        void resize(int sz) final { arr = (std::vector<T>(sz, initVal)); }
        std::vector<T> arr;
      };


      template <typename T>
      class InstanceTable: protected BasicTableInfo::ExtInitHelper_Instance {
      public:
        InstanceTable(const InstanceTable&) = delete;
        InstanceTable& operator = (const InstanceTable&) = delete;

        InstanceTable(const T& initVal = T())
          : initVal(initVal)
        {   }

        unsigned size() const { return arr.size(); }

        void reset() { resize(arr.size()); }

        typename std::vector<T>::reference operator[](int instance)  {
          return arr[instance];
        };

        typename std::vector<T>::const_reference operator[](int instance) const {
          return arr[instance];
        };

        const T initVal;
            
      protected:
        //called by BasicTableInfo::Initialize()
        void initElem(const utl_PinSRec& pinSRec) override { }
      private:
        //called by BasicTableInfo::Initialize()
        void resize(int sz) override final { arr = (std::vector<T>(sz, initVal)); }
        std::vector<T> arr;
      };

      template <typename T>
      class AbsChnIdTable: protected BasicTableInfo::ExtInitHelper_AbsChnId {
      public:
        AbsChnIdTable(const AbsChnIdTable&) = delete;
        AbsChnIdTable& operator = (const AbsChnIdTable&) = delete;

        AbsChnIdTable(const T& initVal = T())
          : initVal(initVal)
        {   }

        unsigned size() const { return arr.size(); }

        void reset() { resize(arr.size()); }

        typename std::vector<T>::reference operator[](const Core::ResourceItem& rsrcItem)  {
          return arr[getArrNdx(rsrcItem)];
        };

        typename std::vector<T>::const_reference operator[](const Core::ResourceItem& rsrcItem) const {
          return arr[getArrNdx(rsrcItem)];
        };
            
        const T initVal;
            
      protected:
        //called by BasicTableInfo::Initialize()
        void initElem(const Core::ResourceItem&) override { }
        unsigned getArrNdx(const Core::ResourceItem& rsrcItem) const {
          enum { numRsrcsPerSegment = NUM_RESOURCES_PER_CHANNEL_HCVI * NUM_CHANNELS_PER_SEGMENT_HCVI };
          auto& t = BasicTableInfo::getInstance();
          unsigned uniqN = t.fRN(rsrcItem.getRsrcNum());
          return uniqN / numRsrcsPerSegment * NUM_CHANNELS_PER_SEGMENT_HCVI + t.fN2SegRelChn(uniqN);
        }
      private:
        //called by BasicTableInfo::Initialize()
        void resize(int sz) override final { arr = (std::vector<T>(sz, initVal)); }
        std::vector<T> arr;
      };

      template <typename T>
      class SegUidTable: private std::vector<T>, protected BasicTableInfo::ExtInitHelper_SegUid {
      public:
        SegUidTable(const T& initVal = T())
          : initVal(initVal)
        {   }

        SegUidTable(const SegUidTable&) = delete;
        SegUidTable& operator = (const SegUidTable&) = delete;

        unsigned size() const { return arr.size(); }

        void reset() { resize(arr.size()); }

        typename std::vector<T>::reference operator[](int segUid)  {
          auto& t = BasicTableInfo::getInstance();
          return arr[t.fSegUid2Ndx(segUid)];
        };

        typename std::vector<T>::const_reference operator[](int segUid)  const {
          auto& t = BasicTableInfo::getInstance();
          return arr[t.fSegUid2Ndx(segUid)];
        };

        typename std::vector<T>::reference operator[](const Core::ResourceItem& rsrcItem) {
          auto& t = BasicTableInfo::getInstance();
          return arr[t.fSegUid2Ndx(rsrcItem.getRegisterBus().getUid())];
        };

        typename std::vector<T>::const_reference operator[](const Core::ResourceItem& rsrcItem)  const {
          auto& t = BasicTableInfo::getInstance();
          return arr[t.fSegUid2Ndx(rsrcItem.getRegisterBus().getUid())];
        };

        const T initVal;
            
      private:
        //called by BasicTableInfo::Initialize()
        void resize(int sz) override final { arr = (std::vector<T>(sz, initVal)); }
        std::vector<T> arr;
      };
    }// end of N_BasicTableDerivative

    class InstanceToRsrcItemPtrTable: public N_BasicTableDerivative::InstanceTable<const Core::ResourceItem *> {
    protected:
      void initElem(const utl_PinSRec& pinSRec) override {
        operator[](pinSRec.GetInstance()) = &pinSRec.GetTesterBusResourceItem();
      }
    } static instance2RsrcItemPtr;

    class InstanceToResourceTable: public N_BasicTableDerivative::InstanceTable<Core::Resource> {
    protected:
      void initElem(const utl_PinSRec& pinSRec) override {
        operator[](pinSRec.GetInstance()) = pinSRec.GetTesterBusResourceItem();
      }
    } static instance2Resource;

    class RsrcItemToInstance: public N_BasicTableDerivative::RsrcNumTable<int> {
    protected:
      void initElem(const Core::ResourceItem& rsrcItem) override {
        operator[](rsrcItem) = BasicTableInfo::getInstance().fRI(rsrcItem.getRsrcNum());
      }
    } static rsrcItem2Instance;

    class MeasureHelperInterface {
    public:
      //pass the needed properties to the helpers through hcviDriver.cpp
      static void setProperties(UTL_PROPERTY_FLOAT_MUX_PM1D                 const *prInvalidMeasureValue       ,
                                UTL_PROPERTY_ENUM_MUX_PM1D<VI_MEASURE_TYPE> const *prMeasureType               ,
                                HCVI_PR_FLOAT_MUX_PM1D                      const *prMeasureIRange             ,
                                HCVI_PR_FLOAT_MUX_PM1D                      const *prMeasureVRange             ,
                                HCVI_PR_UNSIGNED_MUX_PM1D                   const *prMeasureSamples            ,
                                HCVI_PR_UNSIGNED_MUX_PM1D                   const *prMeasureSamplesAverageCount,
                                HCVI_PR_TIMEOUT                                   *prTimeout                   ,
                                UTL_PROPERTY_FLOAT_MUX_PM1D                       *prLastMeasureVValue         ,
                                UTL_PROPERTY_FLOAT_MUX_PM1D                       *prLastMeasureIValue         
                                );
    };
    

    //This is a template class and must be fully defined in the header file (not in a .cpp file)
    template<class T>
    T addUnitForVIvalue(const T& value, const StringS& unit)
    {
      if (value == UTL_VOID) return value;
      T retValue(value);
      retValue.SetUnitsIfUndefined(unit);
      return retValue;
    }

    // LbPresentChecker
    unsigned constexpr STATUS_LB_NOT_PRESENT(1);
    unsigned constexpr STATUS_LB_PRESENT_ERR(2);

    class LbPresentChecker {
    public:
      static LbPresentChecker& getInstance();

      void setProperties(HCVI_PR_GATE_STATE *lprGateState, HCVI_PR_CONNECT_SETUP *lprConnectSetup);
      unsigned checkLbPresent(Core::HWContext &hwc);
      
    private:
      LbPresentChecker();
      ~LbPresentChecker() = default;
      LbPresentChecker(const LbPresentChecker&) = delete;
      LbPresentChecker& operator = (const LbPresentChecker&) = delete;

      HCVI_PR_GATE_STATE *prGateState;
      HCVI_PR_CONNECT_SETUP *prConnectSetup;
    };

    class ExitState
    {
    public:
      bool isNoError() const;
      explicit operator bool () const;
      ExitState& operator += (bool bV );

    private:
      unsigned short errCount = 0;
      bool lastIsFail = false;
    };

    enum PROMOTE_TYPE {
      NO_PROMOTE = 1,
      FV_RANGE,
      IRANGE,
      MV_RANGE,
    };

    class M1dPortABBase{
    public:
      M1dPortABBase(const BasicVar& m1d, const std::string str, const PROMOTE_TYPE type = PROMOTE_TYPE::NO_PROMOTE);
      virtual bool isPortABValueSame(const SITE thisSite, const int thisPinIdx, SITE anotherSite, const int anotherPinIdx, const int gangFactor) const = 0;
      virtual void reportError(const utl_PinSRec* pinItr, const StringS anotherPinName, const SITE thisSite, const int thisPinIdx, SITE anotherSite, const int anotherPinIdx) const = 0;
      virtual void reportWarning(const utl_PinSRec* pinItr, const StringS anotherPinName, const SITE thisSite, const int thisPinIdx, SITE anotherSite, const int anotherPinIdx) const = 0;
      virtual bool isScalar() const = 0;

    protected:
      virtual UTL::SV_TYPE getType() const = 0;
      virtual BasicVar getValue(SITE site, int pinIdx) const = 0;
      const PROMOTE_TYPE promoteType;
      const BasicVar& m1dVal;
      const std::string dataStr;
    };

    class HwIRangeInfo {
    public:
      HwIRangeInfo(double userValue, unsigned gangFactor = 1);
      unsigned getRegVal() const; 
      double getGangRange() const;
      double getRange() const;

    private:
      unsigned arrNdx;
      unsigned gangFactor;
    };

    class HwFVRangeInfo {
    public:
      HwFVRangeInfo(double userValue);
      unsigned getRegVal() const;
      double getRange() const;
      
    private:
      unsigned arrNdx;
    };

    class HwMVRangeInfo {
    public:
      HwMVRangeInfo(double userValue);
      unsigned getRegVal() const;
      double getRange() const;

    private:
      int arrNdx;
    };

    enum EMPTY_ENUM {};
    //This is a template class and must be fully defined in the header file (not in a .cpp file)
    template <typename ENUM_TYPE = EMPTY_ENUM>
    class M1dPortABChecker : public M1dPortABBase
    {
    public:
      M1dPortABChecker(const BasicVar& m1d, const std::string str, const PROMOTE_TYPE type = PROMOTE_TYPE::NO_PROMOTE) :
        M1dPortABBase(m1d, str, type)
      {
        if (m1d != UTL_VOID) {
          if (SV_ARRAY_M1D != m1dVal.GetConfig()) {
            UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                            "No other than M1D array will be accepted (M1dPortABChecker::Constructor), notify driver developer",
                            NO_SITES,
                            UTL_VOID,
                            __FILE__, __LINE__);
          }
          if (UTL::SV_INT   != getType() &&
              UTL::SV_UINT  != getType() &&
              UTL::SV_FLOAT != getType() &&
              UTL::SV_BOOL  != getType() &&
              UTL::SV_ENUM  != getType())
          {
            UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_SETUP),
                            "SV_TYPE not acceptable (M1dPortABChecker::Constructor), notify driver developer",
                            NO_SITES,
                            UTL_VOID,
                            __FILE__, __LINE__);
          }
        }
      }

      bool isScalar() const override
      { 
        return m1dVal == UTL_VOID || SV_SCALAR_S == m1dVal.GetDataConfig(); 
      }

      UTL::SV_TYPE getType() const override
      {
        return m1dVal.GetType();
      }

      bool isPortABValueSame(const SITE thisSite, const int thisPinIdx, SITE anotherSite, const int anotherPinIdx, const int gangFactor = 1) const override
      {
        bool ret = true;
        if (PROMOTE_TYPE::NO_PROMOTE != promoteType) {
          // only SV_FLOAT type can be promoted
          double valThisPort    = static_cast<const FloatM1D&>(m1dVal)[thisSite   ][thisPinIdx   ];
          double valAnotherPort = static_cast<const FloatM1D&>(m1dVal)[anotherSite][anotherPinIdx];
          switch(promoteType) {
            case PROMOTE_TYPE::FV_RANGE:
              ret = HwFVRangeInfo(valThisPort).getRange() == HwFVRangeInfo(valAnotherPort).getRange();
              break;
            case PROMOTE_TYPE::IRANGE:
              ret = HwIRangeInfo(valThisPort, gangFactor).getGangRange() == HwIRangeInfo(valAnotherPort, gangFactor).getGangRange();
              break;
            case PROMOTE_TYPE::MV_RANGE:
              ret = HwMVRangeInfo(valThisPort).getRange() == HwMVRangeInfo(valAnotherPort).getRange();
              break;
            default: break; // should never reach here
          }
        }
        else {
          switch(getType()) {
            case UTL::SV_INT:
              ret = static_cast<const IntM1D&>(m1dVal)[thisSite][thisPinIdx] == static_cast<const IntM1D&>(m1dVal)[anotherSite][anotherPinIdx];
              break;
            case UTL::SV_UINT :
              ret = static_cast<const UnsignedM1D&>(m1dVal)[thisSite][thisPinIdx] == static_cast<const UnsignedM1D&>(m1dVal)[anotherSite][anotherPinIdx];
              break;
            case UTL::SV_FLOAT:
              ret = static_cast<const FloatM1D&>(m1dVal)[thisSite][thisPinIdx] == static_cast<const FloatM1D&>(m1dVal)[anotherSite][anotherPinIdx];
              break;
            case UTL::SV_BOOL :
              ret = static_cast<const BoolM1D&>(m1dVal)[thisSite][thisPinIdx] == static_cast<const BoolM1D&>(m1dVal)[anotherSite][anotherPinIdx];
              break;
            case UTL::SV_ENUM :
              ret = static_cast<const EnumM1D<ENUM_TYPE>&>(m1dVal)[thisSite][thisPinIdx] == static_cast<const EnumM1D<ENUM_TYPE>&>(m1dVal)[anotherSite][anotherPinIdx];
            default: break; // should never reach here
          }
        }
        return ret;
      }

      //TODO: optimize this getValue function
      BasicVar getValue(SITE site, int pinIdx) const override
      {
        switch(getType()) {
          case UTL::SV_INT:   return IntS     (static_cast<const IntM1D&>     (m1dVal)[site][pinIdx]); break;
          case UTL::SV_UINT:  return UnsignedS(static_cast<const UnsignedM1D&>(m1dVal)[site][pinIdx]); break;
          case UTL::SV_FLOAT: return FloatS   (static_cast<const FloatM1D&>   (m1dVal)[site][pinIdx]); break;
          case UTL::SV_BOOL:  return BoolS    (static_cast<const BoolM1D&>    (m1dVal)[site][pinIdx]); break;
          case UTL::SV_ENUM:  return EnumS<ENUM_TYPE>(static_cast<const EnumM1D<ENUM_TYPE>&>(m1dVal)[site][pinIdx]); break;
          default: return FloatS(0); // should never reach here
        }
      }

      void reportError(const utl_PinSRec* pinItr, const StringS anotherPinName, const SITE thisSite, const int thisPinIdx, SITE anotherSite, const int anotherPinIdx) const override
      {
        std::ostringstream stm;
        stm << "Pin(" << pinItr->GetPinName() << ") and "
            << "Pin(" << anotherPinName << ") belong to the same channel, "
            << "they should use the same "
            << dataStr;
        switch(getType()) {
          case UTL::SV_INT:
            UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_CONTEXT),
                            stm.str().c_str(),
                            *pinItr,
                            "This port value"   , getValue(thisSite   , thisPinIdx   ).GetIntS(),
                            "Another port value", getValue(anotherSite, anotherPinIdx).GetIntS(),
                            __FILE__, __LINE__);
            break;
          case UTL::SV_UINT:
            UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_CONTEXT),
                            stm.str().c_str(),
                            *pinItr,
                            "This port value"   , getValue(thisSite   , thisPinIdx   ).GetUnsignedS(),
                            "Another port value", getValue(anotherSite, anotherPinIdx).GetUnsignedS(),
                            __FILE__, __LINE__);
            break;
          case UTL::SV_FLOAT:
            UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_CONTEXT),
                            stm.str().c_str(),
                            *pinItr,
                            "This port value"   , getValue(thisSite   , thisPinIdx   ).GetFloatS(),
                            "Another port value", getValue(anotherSite, anotherPinIdx).GetFloatS(),
                            __FILE__, __LINE__);
            break;
          case UTL::SV_BOOL:
            UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_CONTEXT),
                            stm.str().c_str(),
                            *pinItr,
                            "This port value"   , getValue(thisSite   , thisPinIdx   ).GetBoolS(),
                            "Another port value", getValue(anotherSite, anotherPinIdx).GetBoolS(),
                            __FILE__, __LINE__);
            break;
          case UTL::SV_ENUM:
            UTL_ReportError(changeErrorCodeForDiags(UTL_ERR_INVALID_CONTEXT),
                            stm.str().c_str(),
                            *pinItr,
                            "This port value"   , EnumS<ENUM_TYPE>(getValue(thisSite   , thisPinIdx   ).GetEnumS()),
                            "Another port value", EnumS<ENUM_TYPE>(getValue(anotherSite, anotherPinIdx).GetEnumS()),
                            __FILE__, __LINE__);
            break;
          default: break; // should never reach here
        }
      }

      void reportWarning(const utl_PinSRec* pinItr, const StringS anotherPinName, const SITE thisSite, const int thisPinIdx, SITE anotherSite, const int anotherPinIdx) const override
      {
        std::ostringstream stm;
        stm << "Pin(" << pinItr->GetPinName() << ") and "
            << "Pin(" << anotherPinName << ") belong to the same channel, "
            << "they should use the same "
            << dataStr << "\n";
        switch(getType()) {
          case UTL::SV_INT:
            stm << "This port value: "    << getValue(thisSite   , thisPinIdx   ).GetIntS() << "\n"
                << "Another port value: " << getValue(anotherSite, anotherPinIdx).GetIntS();
            break;
          case UTL::SV_UINT:
            stm << "This port value: "    << getValue(thisSite   , thisPinIdx   ).GetUnsignedS() << "\n"
                << "Another port value: " << getValue(anotherSite, anotherPinIdx).GetUnsignedS();
            break;
          case UTL::SV_FLOAT:
            stm << "This port value: "    << getValue(thisSite   , thisPinIdx   ).GetFloatS() << "\n"
                << "Another port value: " << getValue(anotherSite, anotherPinIdx).GetFloatS();
            break;
          case UTL::SV_BOOL:
            stm << "This port value: "    << getValue(thisSite   , thisPinIdx   ).GetBoolS() << "\n"
                << "Another port value: " << getValue(anotherSite, anotherPinIdx).GetBoolS();
            break;
          case UTL::SV_ENUM:
            stm << "This port value: "    << EnumS<ENUM_TYPE>(getValue(thisSite   , thisPinIdx   ).GetEnumS()) << "\n"
                << "Another port value: " << EnumS<ENUM_TYPE>(getValue(anotherSite, anotherPinIdx).GetEnumS());
            break;
          default: break; // should never reach here

          UTL_ReportWarning(stm.str().c_str());
        }
      }
    };

    struct UsedChannelRecord {
    public:
      UsedChannelRecord() = default;
      bool insert(const int instance) {
        const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_HCVI);
        if (usedChannels[channelIndex])
          return false;
        usedChannels += channelIndex;
        return true;
      }
      bool insert(const Core::ResourceItem& rsrcItem) {
        return insert(rsrcItem2Instance[rsrcItem]);
      }

      bool operator [] (int instance) const {
        const int channelIndex(instance / NUM_RESOURCES_PER_CHANNEL_HCVI);
        return usedChannels[channelIndex];
      }

      bool operator [] (const Core::ResourceItem& rsrcItem) const {
        return (*this)[rsrcItem2Instance[rsrcItem]];
      }
    private:
      Cosmos::BitMask usedChannels;
    };
  } // end of namespace PHX_HCVI
} // end of namespace LTXC
