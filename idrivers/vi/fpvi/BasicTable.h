#pragma once
/*************************************************************************\
* (c) Copyright 2022-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <vector>
#include "testerbus/resource/ResourceItem.h"
#include "testerbus/resource/Resource.h"
#include "config/phx_fpvi/FPVI_MatrixDefines.h"
#include "config/phx_fpvi/FPVIGlobals.h"

class FPVI_DRIVER;
class utl_PinSRec;

namespace LTXC {
  namespace FPVI_LIB {
    //BasicTableInfo is a singleton and have a few fundamental tables. They are promised to
    //  be read and written in O(1). The underlying is array warapped by constrainted std::vector which
    //  only publish std::vector::operator[] and std::vector::size while other members are not accessiable.
    //
    //The indics used to access the fundamental tables are "RsrcNum", "UniqNdx"(transparant),
    //  "Instance", and "AbsChnId". Most of the tables are compact except table R2N (RsrcNum2UniqNdx)
    //  and table C2N (AbsChnId2UniqNdx), both of which have holes. 
    //
    //With the mapping relations of the fundamental tables, we can create other applicaiton tables featured 
    //  O(1) time-complexity as the fundamental ones by using or deriving RsrcNumTable<T>, InstanceTable<T>, 
    //  or AbsChIdTable<T>.
    //    
    //  Example:
    //    //using default initializtion function. The value is T()
    //    RsrcNumTable<Core::Resource> rsrcItem2RsrcTable;
    //    InstanceTable<const Core::ResourceItem *> instance2RsrcTable;
    //
    //    //proivde customized initialization function.
    //    class RsrcItemToInstance: public RsrcNumTable<int> {
    //        void InitElem(const Core::ResourceItem& rsrcItem) override {
    //            operator[](rsrcItem) = BasicTableInfo::GetInstance().fRI(rsrcItem.getRsrcNum()); 
    //        }
    //    } rsrcItem2Instance;
    //
    //CHALLENGE:
    //  All the relavent tables should be resized (and initialized optionally) at a proper time which is only known
    //    by the outside (FPVI_DRIVER). The constructors of the application tables will register itself (this pointer) at 
    //    BasicTableInfo members so that all the tables can have the same timing to be resized properly. 
    //

    //singleton
    class BasicTableInfo {
    public:
      //allow the external tables to be resized and be initialized at the same time as BasicTableInfo.
      class InstanceInitHelperBase {
      protected:
        friend BasicTableInfo;
        InstanceInitHelperBase() { GetInstanceNC().instanceInitHelpers.push_back(this); }
        virtual void Resize(int sz) = 0;
        virtual void InitElem(const utl_PinSRec& pinSRec) = 0;
      };
      class RsrcNumInitHelperBase {
      protected:
        friend BasicTableInfo;
        RsrcNumInitHelperBase() { GetInstanceNC().rsrcNumInitHelpers.push_back(this); }
        virtual void Resize(int sz) = 0;
        virtual void InitElem(const Core::ResourceItem& rsrcItem) = 0;
      };
      class AbsChIdInitHelperBase {
      protected:
        friend BasicTableInfo;
        AbsChIdInitHelperBase() { GetInstanceNC().absChIdInitHelpers.push_back(this); }
        virtual void Resize(int sz) = 0;
        virtual void InitElem(const Core::ResourceItem& rsrcItem) = 0;
      };

      friend FPVI_DRIVER; //only the driver can correctly determine the time of initialization.

    private:
      static BasicTableInfo& _GetInstance() {
          static BasicTableInfo instance;
          return instance;
      }

    public:
      static BasicTableInfo& GetInstanceNC() {
          return _GetInstance();
      }
      static const BasicTableInfo& GetInstance() {
          return _GetInstance();
      }

      bool IsInitialized() const { return m_bInit; }

      //R: "R"srcNum   
      //N: Uniq"N"dx.   0, 1, 2, ....., n
      //I: "I"nstance  
      //C: Abs"C"hnId.  slotId * 32 + relChnId(0-based)

      //fundemental mapping
      //mapping: R->N  bijection
      //mapping: N->I  bijection
      //mapping: N->C  surjection. portA and portB of a channel are related to the same absolute channel id.
      //mapping: C->N  injection.  The image is the subset of N for all portA resources.
      int fRN(int in) const { return R2N[in]; }
      int fNR(int in) const { return N2R[in]; }
      int fNI(int in) const { return N2I[in]; }
      int fIN(int in) const { return I2N[in]; }
      int fCN(int in) const { return C2N[in]; }
      int fNC(int in) const { return N2C[in]; }
      //composite mapping
      int fRI(int in) const { return fNI(fRN(in)); }
      int fIR(int in) const { return fNR(fIN(in)); }
      int fRC(int in) const { return fNC(fRN(in)); }
      int fCR(int in) const { return fNR(fCN(in)); }
      int fIC(int in) const { return fNC(fIN(in)); }
      int fCI(int in) const { return fNI(fCN(in)); }
      //utility
      //1-based
      int AbsChn2RelChn(int absChn) const {
        return (absChn % LTXC::PHX_FPVI::NUM_CHANNELS_PER_BOARD_FPVI) + 1;
      }

      int GetMaxInstance() const {return maxInstance;}
      int GetMaxRsrcNum () const {return maxRsrcNum ;}
      int GetMaxUniqNdx () const {return maxUniqNdx ;}
      int GetMaxSlotNum () const {return maxSlotNum ;}

      const std::vector<int>& GetAllSlotId() const { return allSlotId; }

      //application mapping
      const Core::ResourceItem* fNRsrcItemPtr(int uniqNdx) const { return N2RsrcItemPtr[uniqNdx]; }

    private:
      //used to initialize the private members and external tables.
      //only FPVI_DRIVER has the permission to do it.
      void Initialize(const Core::Resource& allFpviRsrcs);
      bool m_bInit = false;
      int maxInstance = 0;
      int maxRsrcNum  = 0;
      int maxUniqNdx  = 0;
      int maxSlotNum  = 0;
      std::vector<int> slotId2Ndx; 
      std::vector<int> allSlotId; // value is the FPVI slot id.
      //fundemental table
      //R: "R"srcNum
      //N: Uniq"N"dx
      //I: "I"nstance
      //C: Abs"C"hnId
      std::vector<int> R2N, N2R, N2I, I2N, C2N, N2C;
      //application table
      std::vector<const Core::ResourceItem*> N2RsrcItemPtr;
      //reference to external tables for initialization
      std::vector<InstanceInitHelperBase *> instanceInitHelpers;
      std::vector<RsrcNumInitHelperBase *> rsrcNumInitHelpers;
      std::vector<AbsChIdInitHelperBase *> absChIdInitHelpers;

    private:
      ~BasicTableInfo() = default;
      BasicTableInfo() = default;
      BasicTableInfo(const BasicTableInfo&) = delete;
      BasicTableInfo& operator = (const BasicTableInfo&) = delete;
    };

    //WARNING: all objects of the classes drived from those in N_BasicTable namespace are REQUIRED to
    //  be instantiated before UTL_DRIVER_EVENT_PROGRAM_PINMAP event handled in the driver (FPVI_DRIVER::ProcessEvent).
    namespace N_BasicTable {
      //class interfaces for applications
      template <typename T>
      class RsrcNumTable : protected BasicTableInfo::RsrcNumInitHelperBase {
      public:
        RsrcNumTable(const RsrcNumTable&) = delete;
        RsrcNumTable& operator = (const RsrcNumTable&) = delete;

        RsrcNumTable(const T& initVal = T()) : initVal(initVal)
          {}

        unsigned size() const { return arr.size(); }

        typename std::vector<T>::reference operator[](typename std::vector<T>::size_type rsrcNum)  {
          return arr[(BasicTableInfo::GetInstance().fRN(rsrcNum))];
        };

        typename std::vector<T>::const_reference operator[](typename std::vector<T>::size_type rsrcNum) const {
          return arr[(BasicTableInfo::GetInstance().fRN(rsrcNum))];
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
        void InitElem(const Core::ResourceItem& rsrcItem) override {}

      private:
        //called by BasicTableInfo::Initialize()
        void Resize(int sz) final { arr = (std::vector<T>(sz, initVal)); }
        std::vector<T> arr;
      };

      template <typename T>
      class InstanceTable : protected BasicTableInfo::InstanceInitHelperBase {
      public:
        InstanceTable(const InstanceTable&) = delete;
        InstanceTable& operator = (const InstanceTable&) = delete;

        InstanceTable(const T& initVal = T()) : initVal(initVal)
          {}

        unsigned size() const { return arr.size(); }

        void reset() { Resize(arr.size()); }

        typename std::vector<T>::reference operator[](int instance)  {
          return arr[instance];
        };

        typename std::vector<T>::const_reference operator[](int instance) const {
          return arr[instance];
        };

        const T initVal;

      protected:
        //called by BasicTableInfo::Initialize()
        void InitElem(const utl_PinSRec& pinSRec) override { }
      private:
        //called by BasicTableInfo::Initialize()
        void Resize(int sz) override final { arr = (std::vector<T>(sz, initVal)); }
        std::vector<T> arr;
      };

      template <typename T>
      class AbsChIdTable : protected BasicTableInfo::AbsChIdInitHelperBase {
      public:
        AbsChIdTable(const AbsChIdTable&) = delete;
        AbsChIdTable& operator = (const AbsChIdTable&) = delete;

        AbsChIdTable(const T& initVal = T()) : initVal(initVal) 
          {}

        unsigned size() const { return arr.size(); }

        void reset() { Resize(arr.size()); }

        typename std::vector<T>::reference operator[](const Core::ResourceItem& rsrcItem)  {
            auto& t = BasicTableInfo::GetInstance();
            return arr[t.fCN(t.fRC(rsrcItem.getRsrcNum()))/LTXC::PHX_FPVI::NUM_RESOURCES_PER_CHANNEL_FPVI];
        };

        typename std::vector<T>::const_reference operator[](const Core::ResourceItem& rsrcItem) const {
            auto& t = BasicTableInfo::GetInstance();
            return arr[t.fCN(t.fRC(rsrcItem.getRsrcNum()))/LTXC::PHX_FPVI::NUM_RESOURCES_PER_CHANNEL_FPVI];
        };

        const T initVal;

      protected:
        //called by BasicTableInfo::Initialize()
        void InitElem(const Core::ResourceItem&) override { }
      private:
        //called by BasicTableInfo::Initialize()
        void Resize(int sz) override final { arr = (std::vector<T>(sz, initVal)); }
        std::vector<T> arr;
      };
    } // N_BasicTable
  } // FPVI_LIB
} // LTXC
