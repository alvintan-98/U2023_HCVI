#pragma once
/*************************************************************************\
* (c) Copyright 2022-, Cohu Inc.                                          *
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
#include "testerbus/hwaccess/RegisterBus.h"
#include "config/phx_vi100/VI100Globals.h"

class VI100_DRIVER;
class utl_PinSRec;

namespace LTXC {

    namespace VI100_SUP_LIB {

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
        //  or AbsChnIdTable<T>.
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
        //    by the outside (VI100_DRIVER). The constructors of the application tables will register itself (this pointer) at 
        //    BasicTableInfo members so that all the tables can have the same timing to be resized properly. 
        //
        
        //singleton
        class BasicTableInfo {
        public:

            //allow the external tables to be resized and be initialized at the same time as BasicTableInfo.
            class ExtInitHelper_Instance {
            protected:
                friend BasicTableInfo;
                ExtInitHelper_Instance() { GetInstanceNC().externalInstanceTables.push_back(this); }
                virtual void Resize(int sz) = 0;
                virtual void InitElem(const utl_PinSRec& pinSRec) = 0;
            };
            class ExtInitHelper_RsrcNum {
            protected:
                friend BasicTableInfo;
                ExtInitHelper_RsrcNum() { GetInstanceNC().externalRsrcNumTables.push_back(this); }
                virtual void Resize(int sz) = 0;
                virtual void InitElem(const Core::ResourceItem& rsrcItem) = 0;
            };
            class ExtInitHelper_AbsChnId {
            protected:
                friend BasicTableInfo;
                ExtInitHelper_AbsChnId() { GetInstanceNC().externalAbsChnIdTables.push_back(this); }
                virtual void Resize(int sz) = 0;
                virtual void InitElem(const Core::ResourceItem& rsrcItem) = 0;
            };
            class ExtInitHelper_AbsBankId {
            protected:
                friend BasicTableInfo;
                ExtInitHelper_AbsBankId() { GetInstanceNC().externalAbsBankIdTables.push_back(this); }
                virtual void Resize(int sz) = 0;
                virtual void InitElem(const Core::ResourceItem& rsrcItem) = 0;
            };
            class ExtInitHelper_SegUid {
            protected:
                friend BasicTableInfo;
                ExtInitHelper_SegUid() { GetInstanceNC().externalSegUidTables.push_back(this); }
                virtual void Resize(int sz) = 0;
                //no InitElem()
            };

        public:
            friend VI100_DRIVER; //only the driver can correctly determine the time of initialization.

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
            //B: Abs"B"ankId. AbsChnId / 4
            //S: Abs"S"egId   AbsChnId / 16  .NOTICE: it's NOT SegUid.

            //fundemental mapping
            //mapping: R->N  bijection
            //mapping: N->I  bijection
            //mapping: N->C  surjection. portA and portB of a channel are related to the same absolute channel id.
            //mapping: C->N  injection.  The image is the subset of N for all portA resources.
            //mapping: C->B  surjection. 
            //mapping: B->C  injection.  The image is the subset of C, the first channels of all the banks.
            //mapping: C->S  surjection.
            //mapping: S->C  injection.  The image is the subset of C, the first channels of all the segments.
            int fRN(int in) const { return R2N[in]; }
            int fNR(int in) const { return N2R[in]; }
            int fNI(int in) const { return N2I[in]; }
            int fIN(int in) const { return I2N[in]; }
            int fCN(int in) const { return C2N[in]; }
            int fNC(int in) const { return N2C[in]; }
            int fCB(int in) const { return in / PHX_VI100::NUM_CHANNEL_PER_BANK; }
            int fBC(int in) const { return in * PHX_VI100::NUM_CHANNEL_PER_BANK; }
            int fCS(int in) const { return in / PHX_VI100::MAX_CHANNELS_PER_SEGMENT; }
            int fSC(int in) const { return in * PHX_VI100::MAX_CHANNELS_PER_SEGMENT; }
            //composite mapping
            int fRI(int in) const { return fNI(fRN(in)); }
            int fIR(int in) const { return fNR(fIN(in)); }
            int fRC(int in) const { return fNC(fRN(in)); }
            int fCR(int in) const { return fNR(fCN(in)); }
            int fIC(int in) const { return fNC(fIN(in)); }
            int fCI(int in) const { return fNI(fCN(in)); }
            //utility
            //1-based
            int AbsChn2RelChn(int absChn) const { return absChn % LTXC::PHX_VI100::MAX_CHANNELS_PER_BOARD_32 + 1; }

            int GetMaxInstance() const {return maxInstance;}
            int GetMaxRsrcNum () const {return maxRsrcNum ;}
            int GetMaxUniqNdx () const {return maxUniqNdx ;}
            int GetMaxSlotNum () const {return maxSlotNum ;}
            int GetMaxSegUid  () const {return maxSegUid  ;}
            int GetMaxAbsChannelId() const { return maxAbsChannelId ; }
            int GetMaxAbsBankId   () const { return maxAbsBankId    ; }
            int GetMaxAbsSegId    () const { return maxAbsSegId     ; }

            const std::vector<int>& GetAllSegUid() const { return allSegUid; }
            const std::vector<int>& GetAllSlotId() const { return allSlotId; }

            //get the index for accessing segUidTable from SegUid
            int SegUid2Ndx(int segUid) const { return segUid2Ndx[segUid]; }
            
            //application mapping
            const Core::ResourceItem* fNRsrcItemPtr(int uniqNdx) const { return N2RsrcItemPtr[uniqNdx]; }
            

        private:
            //used to initialize the private members and external tables.
            //only VI100_DRIVER has the permission to do it.
            void Initialize(const Core::Resource& allVi100Rsrcs);
            bool m_bInit = false;
            int maxInstance = 0;
            int maxRsrcNum  = 0;
            int maxUniqNdx  = 0;
            int maxSlotNum  = 0;
            int maxSegUid   = 0;
            int maxAbsChannelId = 0;
            int maxAbsBankId    = 0;
            int maxAbsSegId     = 0;
            std::vector<int> segUid2Ndx; //value is the index for accessing segUidTable
            std::vector<int> slotId2Ndx; 
            std::vector<int> allSegUid; // value is the vi100 segment uid.
            std::vector<int> allSlotId; // value is the vi100 slot id.
            //fundemental table
            //R: "R"srcNum
            //N: Uniq"N"dx
            //I: "I"nstance
            //C: Abs"C"hnId
            std::vector<int> R2N, N2R, N2I, I2N, C2N, N2C;
            //application table
            std::vector<const Core::ResourceItem*> N2RsrcItemPtr;
            //reference to external tables for initialization
            std::vector<ExtInitHelper_Instance *> externalInstanceTables ;
            std::vector<ExtInitHelper_RsrcNum  *> externalRsrcNumTables  ;
            std::vector<ExtInitHelper_AbsChnId *> externalAbsChnIdTables ;
            std::vector<ExtInitHelper_AbsBankId*> externalAbsBankIdTables;
            std::vector<ExtInitHelper_SegUid   *> externalSegUidTables   ;

        private:
            ~BasicTableInfo() = default;
            BasicTableInfo() = default;
            BasicTableInfo(const BasicTableInfo&) = delete;
            BasicTableInfo& operator = (const BasicTableInfo&) = delete;
        };


        //WARNING: all objects of the classes drived from those in N_BasicTableDerivative namespace are REQUIRED to
        //  be instantiated before UTL_DRIVER_EVENT_PROGRAM_PINMAP event handled in the driver (VI100_DRIVER::ProcessEvent).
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
                void InitElem(const Core::ResourceItem& rsrcItem) override { }
            private:
                //called by BasicTableInfo::Initialize()
                void Resize(int sz) final { arr = (std::vector<T>(sz, initVal)); }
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
            class AbsChnIdTable: protected BasicTableInfo::ExtInitHelper_AbsChnId {
            public:
            AbsChnIdTable(const AbsChnIdTable&) = delete;
            AbsChnIdTable& operator = (const AbsChnIdTable&) = delete;

            AbsChnIdTable(const T& initVal = T())
                : initVal(initVal)
                {   }

                unsigned size() const { return arr.size(); }

                void reset() { Resize(arr.size()); }

                /* typename std::vector<T>::reference operator[](int absChnId)  { */
                /*     return arr[absChnId]; */
                /* }; */

                /* typename std::vector<T>::const_reference operator[](int absChnId)  const { */
                /*     return arr[absChnId]; */
                /* }; */

                typename std::vector<T>::reference operator[](const Core::ResourceItem& rsrcItem)  {
                    auto& t = BasicTableInfo::GetInstance();
                    return arr[t.fCN(t.fRC(rsrcItem.getRsrcNum()))/2];
                };

                typename std::vector<T>::const_reference operator[](const Core::ResourceItem& rsrcItem) const {
                    auto& t = BasicTableInfo::GetInstance();
                    return arr[t.fCN(t.fRC(rsrcItem.getRsrcNum()))/2];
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

            template <typename T>
            class AbsBankIdTable: protected BasicTableInfo::ExtInitHelper_AbsBankId {
            public:
            AbsBankIdTable(const AbsBankIdTable&) = delete;
            AbsBankIdTable& operator = (const AbsBankIdTable&) = delete;

            AbsBankIdTable(const T& initVal = T())
                : initVal(initVal)
                {   }

                unsigned size() const { return arr.size(); }

                void reset() { Resize(arr.size()); }

                typename std::vector<T>::reference operator[](const Core::ResourceItem& rsrcItem)  {
                    auto& t = BasicTableInfo::GetInstance();
                    return arr[t.fCB(t.fRC(rsrcItem.getRsrcNum()))];
                };

                typename std::vector<T>::const_reference operator[](const Core::ResourceItem& rsrcItem) const {
                    auto& t = BasicTableInfo::GetInstance();
                    return arr[t.fCB(t.fRC(rsrcItem.getRsrcNum()))];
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

            template <typename T>
            class SegUidTable: private std::vector<T>, protected BasicTableInfo::ExtInitHelper_SegUid {
            public:
            SegUidTable(const T& initVal = T())
                : initVal(initVal)
                {   }

                SegUidTable(const SegUidTable&) = delete;
                SegUidTable& operator = (const SegUidTable&) = delete;

                unsigned size() const { return arr.size(); }

                void reset() { Resize(arr.size()); }

                typename std::vector<T>::reference operator[](int segUid)  {
                    auto& t = BasicTableInfo::GetInstance();
                    return arr[t.SegUid2Ndx(segUid)];
                };

                typename std::vector<T>::const_reference operator[](int segUid)  const {
                    auto& t = BasicTableInfo::GetInstance();
                    return arr[t.SegUid2Ndx(segUid)];
                };

                typename std::vector<T>::reference operator[](const Core::ResourceItem& rsrcItem) {
                    auto& t = BasicTableInfo::GetInstance();
                    return arr[t.SegUid2Ndx(rsrcItem.getRegisterBus().getUid())];
                };

                typename std::vector<T>::const_reference operator[](const Core::ResourceItem& rsrcItem)  const {
                    auto& t = BasicTableInfo::GetInstance();
                    return arr[t.SegUid2Ndx(rsrcItem.getRegisterBus().getUid())];
                };

                const T initVal;
            
            private:
                //called by BasicTableInfo::Initialize()
                void Resize(int sz) override final { arr = (std::vector<T>(sz, initVal)); }
                std::vector<T> arr;
            };
        }// end of N_BasicTableDerivative

    } //end of  namespace VI100_SUP_LIB 
} //end of namespace LTXC 

