#pragma once
/****************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
// This file provides the RuntimeManager for the Helios instrument HW.
//
// It maintains per-instrument knowledge of what is loaded and executing on the HW.

#include <UnisonDriver.h>
#include "manageUserData.h"
#include "cosmlib/thread_support/AtomicCounter.h"
#include "primitives.h"
#include "cosmlib/array/ArrayDefinitions.h"
#include "testerbus/resource/ResourceManager.h"
#include "include/user/UnisonDriversCommon.h"
#include "VMemString.hxx"
#include "testerbus/hwaccess/HWContext.h"
#include "include/dev/UTLWaveformManager.h"
#include "EV_String.hxx"
#include "cosmlib/managed_object/ManagedObjectContainers.h"
#include "cosmlib/thread_support/Mutex.h"
#include "dev/PinSupport.h"
#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/resource/Resource.h"
#include "testerbus/resource/ResourceMemory.h"
#include "UTLProperty.h"
#include "helios.h"
#include "config/phx_hsi1x/HeliosGlobals.h"

namespace LTXC {
    namespace Helios {
        enum { // Max size constants describing the HW.
            Num_SequenceLocations  = 16,    
            Num_PatternLocations   = 128,
            Num_PatternLocations1024  = 1024,
            MinPatternSize         = 64,     // Min pattern size is 64Byte: 512bits
            PatternChunkSize       =  4,     // Pattern allocate/execute in chunks of 512bits (16x32bit)
            HwAlloc_PatternSize    = 32786,  // Patterns over 32kBytes must perform FPGA HW allocation
            RxPatternMemorySize    = 131768, // Rx Pattern memory size: 1Mbits = 128KBytes*8bits
            TxPatternMemorySize    = 1073741824, // Tx Pattern memory size: 8Gbits = 1GBytes*8bits
            LastDataMngr_Enum 
        };

        typedef enum {X1Mode, X2Mode, X4Mode, X8Mode} FanOutMode;
        const std::string FanOutModeString[] {"1:1", "1:2", "1:4", "1:8"};

        const Cosmos::ulong64 FanOutSpeed [] {16000000000, 32000000000, 64000000000, 128000000000}; // Max speed for modes X1Mode, X2Mode, X4Mode, X8Mode; stored in the increments of 0.1 Hz
        const unsigned int FanOutStreams[] {32, 16, 8, 4}; // Max number of streams for modes X1Mode, X2Mode, X4Mode, X8Mode

        typedef enum {HwSpeedGrade_4G, HwSpeedGrade_8G, HwSpeedGrade_12p8G} HwSpeedGrade; 
        const Cosmos::ulong64 HwSpeedGradeValue [] {40000000000, 80000000000, 128000000000}; // stored in the increments of 0.1 Hz
        const std::string HwSpeedGradeString[] {"4 Gbps", "8 Gbps", "12.8 Gbps"};
        const int HwSpeedGradeCheckRev(16);  // starting from SV3d Rev A16, HwSpeedGrade will be checked against Xcerra Part Number Variation
        const int Hw32BitParallelLoadRev(20);  // starting from SV3d Rev A20, 32 bit parallel load interface is available
        const int Hw1024PatSlotRev(22);  // start from SV3d rev A022, there are 1024 pattern slots.

        typedef enum {SwSpeedGrade_2G, SwSpeedGrade_4G, SwSpeedGrade_8G, SwSpeedGrade_12p8G} SwSpeedGrade;
        const Cosmos::ulong64 SwSpeedGradeValue [] {20000000000, 40000000000, 80000000000, 128000000000}; // stored in the increments of 0.1 Hz

        typedef enum {FineDelay, CoarseDelay} CalControl;

        typedef enum {
                InitialType,
                TX32RX24Type,
                TX32Type,
                TX16Type
            } SV3DType;

        typedef enum {SerdesUsage, PatternUsage, UndefinedUsage} UsageModel; 
        //------------------------------
        // Helios singleton runtimeManager.
        class RuntimeManager {


        public:
            class PerInstrumentInfo;

            typedef enum {Seq, Rx, Tx} PatType;
            typedef std::vector<UserSequence*> SequenceList;


            // Any call to PatternStore (that read/write to Hw) should be preceeded by Helios::RuntimeManager::Reference().waitForCommitDataRate();               
            // This call makes sure that SV3D module completes Data Rate commit (if any in-progress) before making any changes
            class PatternStore { // RuntimeManager::PatternStore
            public: 
                enum { 
                       NumSeqPats    = Num_SequenceLocations, // Usable for TX only
                       BltInZeroIdx  = 0, // AllZero pat location (=1 Page, 512 bits)
                       BltInOneIdx   = 1, // AllZero pat location (=1 Page, 512 bits)
                       BltInToggIdx  = 2, // Toogle pat location  (=1 Page, 512 bits)
                       BltInK28p5Idx = 3, // K28p5 pat location   (=5 Pages, 2560 bits)
                       FirstUserPat  = 4,
                       MinPatBitSize = 512, // one page.
                       BuiltinPages  = 8,   // 8 pages used by system
                       MaxFpgaMemPages  = (1024 * (1024 / MinPatBitSize)), // 1MBit in pages
                       MaxDeepMemPages  = (1024 * 1024 * (1024 * 8 / MinPatBitSize)), // 1GByte in pages
                       NumFpgaMemPages = MaxFpgaMemPages - BuiltinPages,
                       NumDeepMemPages = MaxDeepMemPages - BuiltinPages,
                       PrbsPType   = 0x10000,
                       SeqPType    = 0x30000, // Matches Seq  PatId in SV3D pattern source.
                       UserPType   = 0x40000, // Matches User PatId in SV3D pattern source.
                       PatTypeMask = 0xf0000,
                       SV3dIdMask  = 0x003ff,
                       SV3dSeqMask = 0x0000f,
                       NullRamType = 0,
                       AllChanMask = 0xffff,
                       LastEnum
                };


                //-----------------------------------------------------------
                // Temporary object used during load process.
                class LoadableImage { // RuntimeManager::PatternStore::LoadableImage
                    const Cosmos::PooledString _name;
                    const BitImage &_parImage;
                    const unsigned int _expandRpts;
                    mutable Cosmos::ArrayOfInt _expndImage; // These do not change identity of loadable image.
                    mutable Cosmos::ConstArrayOfInt _constImage;
                    bool _wasMerged;
                public: 
                    // Takes reference of image, may change internal bitImage reference 
                    //   so all identical images remain pointing to the same array.
                    LoadableImage(const Cosmos::PooledString&, const BitImage&, int rpts=1);
                    LoadableImage(const LoadableImage&);
                    ~LoadableImage();
                    const Cosmos::PooledString &getName() const { return _name; }
                    const BitImage     &getImage() const { return _parImage; }
                    unsigned int getExpandedRpts() const { return _expandRpts; }
                    unsigned int getLoadableBits() const { return _parImage.validBits() * getExpandedRpts(); }
                    const Cosmos::ConstArrayOfInt &getLoadableImage() const;
                    bool compareAndMergeIfSame(const BitImage&, unsigned int eRpts);
                    bool operator<(const LoadableImage&) const; // Allow to be used in std::set.

                private: // Disallow assignments of any kind.
                    LoadableImage &operator=(const LoadableImage&);
                }; // RuntimeManager::PatternStore::LoadableImage


                //-----------------------------------------------------------
                class StoredImage { // RuntimeManager::PatternStore::StoredImage
                    Cosmos::PooledString _name; // Image name (for debug / dump purposes)
                    BitImage     _bitImage;
                    unsigned int _expandedRpts;
                    unsigned int _lastPrepId;
                public: 
                    StoredImage();
                    ~StoredImage();
                    const BitImage   &getImage() const { return _bitImage; }
                    const Cosmos::PooledString &getName() const { return _name; }
                    Cosmos::ulong64  getLoadedBits() const { return _bitImage.validBits() * _expandedRpts; }
                    unsigned int getLastPrepId() const { return _lastPrepId; }
                    void clearImage();
                    bool compareMerge(LoadableImage&);
                    void updateImage(LoadableImage&);
                    void setLastPrepId(unsigned int);
                private: // Disallow copies of any kind.
                    StoredImage(const StoredImage&);
                    StoredImage &operator=(const StoredImage&);
                }; // RuntimeManager::PatternStore::StoredImage

                PatternStore(const PerInstrumentInfo* parent, Core::RegisterBus&, int numEntries, int numPages);
                virtual ~PatternStore();

                SV3DType getSV3DType() const { return _perInstrParent->getSV3dType(); }
                bool isABus() const { return ((((PerInstrumentInfo*)_perInstrParent)->patStoreA().getBus().getUid()) == this->getBus().getUid()); }

                Core::RegisterBus &getBus() const { return _myBus; }
                const BitImage &getImage(int id) const;

                bool checkAndMarkLoaded(int id, const BitImage&); // Returns true if loaded at Id. also update lastUsed
                void releaseImage(Core::HWContext&, int id, const BitImage&);
                virtual PatternStore  *getTxStorage() { return 0; }
                virtual PatternStore  *getRxStorage() { return 0; }
                virtual PatternStore *getSeqStorage() { return 0; }

                virtual void stopForInitialization(Core::HWContext&) {}
                virtual void initializeStorage(Core::HWContext&);
                virtual void clearPatSlot(int patSlot, Core::HWContext&, bool overwrite);

                int loadImage(Core::HWContext&, LoadableImage&, PatType, bool digitalData);
                virtual void loadId(Core::HWContext&, bool userTxPatMem, int id, const Cosmos::ConstArrayOfInt&) =0; 
                long long getUsedSize();
                std::map<int, long long> getPatSlotSizes();

                int getPatSlotsUsed();
                unsigned int getTxDriveMask() { return _txDriveMask; }
                void enableTxDriveMask(unsigned int);
                void disableTxDriveMask(unsigned int);
                bool doParallelLoad() const { return _doParallelLoad; }
                void enableParallelLoad () { _doParallelLoad = true; }
                int getMaxPatSlots() const { return _numItems; }
                bool pinModesModified() const { return _pinModesDirty; }
                void setPinModesDirty(bool flag) { _pinModesDirty = flag; }
                    

            protected:
                virtual int getIdType() const =0;
                virtual void releaseId(Core::HWContext&, int id) =0;
                virtual void loadBuiltins(Core::HWContext&);
                void imageLoad(Core::Register&, const Cosmos::ConstArrayOfInt&, int id, int preg, int areg, bool allocOnly);
                void releaseId(Core::Register&, int id, int preg);

            private:
                const PerInstrumentInfo* _perInstrParent;
                Core::RegisterBus &_myBus; 
                const int    _numItems;
                const unsigned int    _numPages;
                StoredImage *_memTbl;
                unsigned int _oldestPrepCount; // Pattern usage counts for LRU allocation
                unsigned int _txDriveMask;
                bool         _doParallelLoad;
                Cosmos::ulong64 _maxBitsPerSlot;  // maximum size pattern for a single pattern slot
                bool         _pinModesDirty;

                // Disallow copies of any kind.
                PatternStore(const PatternStore&);
                PatternStore &operator=(const PatternStore&);
            }; // RuntimeManager::PatternStore
            // Any call to PatternStore (that read/write to Hw) should be preceeded by Helios::RuntimeManager::Reference().waitForCommitDataRate();               
            // This call makes sure that SV3D module completes DataRate commit before making any changes


            //--------------------------------------
            // Internal Hw structure per instrument.
            class PerInstrumentInfo { // RuntimeManager::PerInstrumentInfo


                friend RuntimeManager::PatternStore;

                const Core::InstrumentInfo &_iInfo;

                PatternStore *_sectionA;
                PatternStore *_sectionB;

                Cosmos::ulong64 _activeDataRate;  // Binary data rate value of the current setup
                Cosmos::ulong64 _stagedDataRate;  // Binary data rate value of the next setup
                HeliosDriverType _heliosDriverType;

                unsigned int _txDataRatio;
                unsigned int _rxDataRatio;
                bool _isClockLocked; 
                FanOutMode _fanOutMode;
                HwSpeedGrade _speedGrade;
                int _rev;
                UsageModel _usageModel;
                SV3DType _type;
                Core::Resource _TXBbusRsrcs;

            public:
                PerInstrumentInfo(const Core::InstrumentInfo &iInfo);
                ~PerInstrumentInfo();

                const Core::InstrumentInfo &getInstrInfo() const { return _iInfo; }
                Core::RegisterBus &getBusA() const { return _sectionA->getBus(); }
                Core::RegisterBus &getBusB() const { return _sectionB->getBus(); }
                PatternStore &patStoreA() { return *_sectionA; }
                PatternStore &patStoreB() { return *_sectionB; }
                int getSV3dRev() { return _rev; }
                SV3DType getSV3dType() const { return _type; }

                void setSV3dType(SV3DType type) { _type = type; }
                void setDataRate (Cosmos::ulong64);
                void setTxBbusRsrcs(const Core::Resource& txbbusRsrcs) { _TXBbusRsrcs = txbbusRsrcs; }
                const Core::Resource getTxBbusRsrcs() { return _TXBbusRsrcs; }
                Cosmos::ulong64 getDataRate () const;        // returns _stagedDataRate
                Cosmos::ulong64 getActiveDataRate () const;  // returns _activeDataRate
                void clearStagedDataRate();
                Cosmos::ulong64 activateDataRate();
                bool needToActivateDataRate() const;
                bool isClockLocked() const { return _isClockLocked; }
                void setClockLockStatus (bool status);
                FanOutMode getFanOutMode() const { return _fanOutMode; }
                void setFanOutMode (FanOutMode fanOutMode);
                HwSpeedGrade getSpeedGrade() const { return _speedGrade; }
                void setSpeedGrade (HwSpeedGrade grade) { _speedGrade = grade; }
                void setTxDataRatio (unsigned int);
                unsigned int getTxDataRatio() const { return _txDataRatio; }
                void setRxDataRatio (unsigned int);
                unsigned int getRxDataRatio() const { return _rxDataRatio; }
                double getDecimationLsb() const;
                void setHeliosDriverType(HeliosDriverType type) { _heliosDriverType = type; }
                HeliosDriverType getHeliosDriverType() const { return _heliosDriverType; }
                void setUsageModel(UsageModel usage) { _usageModel = usage; }
                UsageModel getUsageModel() const { return _usageModel; }

            private: // Disallow copies.
                PerInstrumentInfo(const PerInstrumentInfo&);
                PerInstrumentInfo &operator=(const PerInstrumentInfo&);
            }; // RuntimeManager::PerInstrumentInfo


        private:

            //--------------------------------------
            typedef Core::SitelessResourceMemory<double>       DoubleLaneMem;       
            typedef Core::SitelessResourceMemory<unsigned int> UIntLaneMem;       
            typedef Core::SitelessResourceMemory<int>          IntLaneMem;       
            void switchSV3DType ( Core::Register &reg, PerInstrumentInfo *instInfo, SV3DType targetType, bool& comboFirmware, bool& firmwareSwitched);
            bool completeSwitchSV3DType ( Core::Register &reg, PerInstrumentInfo *instInfo, SV3DType targetType, bool& specialGroupsUpdated);
            // bool containsComboFirmware();
            void createSpecialGroups(const Core::InstrumentInfo & instrInfo, bool withRx, bool withBBus);
            void SV3DSelfReset(PerInstrumentInfo *instInfo, bool tx16Mode);
 
            //--------------------------------------------------------
            // class to perform GoNogo test on the DUT signals.
            // lives in runtimeManager singleton.  DataSpace grows to max size and is re-used.
            //  implementation in runtimeEyeMeas.cpp due to similarity in SV3D scan usage.
            class GoNogoTest { // RuntimeManager::GoNogoTest
                struct MinFailPhase {  // GoNogo needs basic scan to detect pass (min fail) phase position.
                    int stepOffs; // Position of first (-phs to +phs) minFail value in stepSize steps.
                    unsigned int minFail; // Min fail count detected for last test.
                    MinFailPhase();
                };
                // Results are from last test.  Caller is responsible to validate proper usage.
                std::vector<MinFailPhase> _minFailRslt; // Index is calcRxIndex(RsrcItem&)

            public:
                GoNogoTest();
                ~GoNogoTest();

                void performTest(Core::HWContext &hwc, const UserSequence&);
                bool checkForFail(const Core::SitelessHwResource&) const;
                void getFailCount(const utl_IPinML&, UnsignedM1D& failCnt) const;
                void getFailCount(const Core::ResourceItem&, unsigned& failCnt) const;

            private: // Disallow copies.
                GoNogoTest(const GoNogoTest&);
                GoNogoTest &operator=(const GoNogoTest&);
            }; // RuntimeManager::GoNogoTest


            //--------------------------------------------------------
            // class for EyeMaskTest control (setup and results) 
            // lives in runtimeManager singleton.  DataSpace grows to max size and is re-used.
            //  implementation in runtimeEyeMeas.cpp
            class EyeMaskTest { // RuntimeManager::EyeMaskTest
                // Structure grows to max sized used in Testprogram and then is over-written for each test.
                struct EyeTestPoint { // ResourceMem allows merging of common values.
                    DoubleLaneMem timeLaneMem; // Save user UI value. Convert to UI size at runtime.
                    UIntLaneMem   levelLaneMem;
                    std::vector<unsigned int> failResults; // Index is calcRxIndex(RsrcItem&)
                    EyeTestPoint(int numRsrc);
                };
                typedef std::vector<EyeTestPoint> EyeTestTable; 
                EyeTestTable _testPoints;       // The testpoints and results.
                UIntLaneMem  _numTestPointsLaneMem; // The num testPoints the user requested.

            public:
                EyeMaskTest();
                ~EyeMaskTest();

                void clearSetup(const utl_IPinML&);
                void setupMask(const utl_IPinML&, const FloatM1D& timeTestPoint, const FloatM1D& levelTestPoint);         
                void performTest(Core::HWContext &hwc, const UserSequence&);
                void readResults(const utl_IPinML&, TMResultM&, UnsignedM2D& failData) const;
                void getAllInfo(const utl_IPinML&, UTL_SERDES_EYE_MEASURE_RESULT_STRUCT&) const;
                void getMaxFailCount(const utl_IPinML&, UnsignedM1D& failCnt) const;
                void getMaxFailCount(const Core::ResourceItem&, unsigned& failCnt) const;
                Core::SitelessHwResource getActiveResoures(const Core::Resource&) const;
                bool checkForFail(const Core::SitelessHwResource&) const;
                bool hasSetup(const Core::Resource&) const;
                void debugDump(FILE*, int indent) const;

            private: // Disallow copies.
                EyeMaskTest(const EyeMaskTest&);
                EyeMaskTest &operator=(const EyeMaskTest&);
            }; // RuntimeManager::EyeMaskTest


            //--------------------------------------------------------
            // class to perform EyeScan on the DUT signals.
            // lives in runtimeManager singleton.  DataSpace grows to max size and is re-used.
            //  implementation in runtimeEyeMeas.cpp
            class EyeScanTest { // RuntimeManager::EyeScanTest
                DoubleLaneMem _startTimeLaneMem; // Phase delay start, stop, step size.
                DoubleLaneMem _stepTimeLaneMem;
                UIntLaneMem   _startLevelLaneMem; // Vod level start, stop, step size.
                UIntLaneMem   _stepLevelLaneMem;
                int _numTimePoints;  // Num points is same for all pins.
                int _numLevelPoints;
                
                typedef std::map<int, Cosmos::ArrayOfInt> ScanFailCounts; // Index is RsrcId, array is failCount for timePoints
                ScanFailCounts _failCountRslts;

                void _stuffTime(const Core::SitelessHwResource&, const double start, double stop);
                void _stuffLevel(const Core::SitelessHwResource&, const double start, double stop);

            public:
                EyeScanTest();
                ~EyeScanTest();

                void clearSetup(const utl_IPinML&);
                void setupScan(const utl_IPinML&, const UTL_SERDES_EYE_MEASURE_STRUCT&);         
                void performScan(Core::HWContext &hwc, const UserSequence&);
                void readResults(const utl_IPinML&, TMResultM&, UnsignedM2D& failData) const;
                void getAllInfo(const utl_IPinML&, UTL_SERDES_EYE_MEASURE_RESULT_STRUCT&) const;
                void getMaxFailCount(const utl_IPinML&, UnsignedM1D& failCnt) const;
                void getMaxFailCount(const Core::ResourceItem&, unsigned& failCnt) const;
                Core::SitelessHwResource getActiveResoures(const Core::Resource&) const;
                bool checkForFail(const Core::SitelessHwResource&) const;
                bool hasSetup(const Core::Resource&) const;
                void debugDump(FILE*, int indent) const;

            private: // Disallow copies.
                EyeScanTest(const EyeScanTest&);
                EyeScanTest &operator=(const EyeScanTest&);
            }; // RuntimeManager::EyeScanTest

            //--------------------------------------------------------
            // class for BitStreamCapture control (setup and result) 
            // lives in runtimeManager singleton.  DataSpace grows to max size and is re-used.
            // implementation in runtimeEyeMeas.cpp
            class BitStreamCapture { // RuntimeManager::BitStreamCapture
                UIntLaneMem   _numUILaneMem; // setup: user requested number of UIs for capture

                typedef std::map<int, Cosmos::ArrayOfInt> BitStreamCaptureData; // <RsrcNum, capture data>
                BitStreamCaptureData _captureData; // result: data contains signal at capture interval

            public:
                BitStreamCapture();
                ~BitStreamCapture();

                void clearSetup(const utl_IPinML&);
                void setupCapture(const utl_IPinML&, const UnsignedS& numUI);         
                void performCapture(Core::HWContext &hwc, const UserSequence&);
                void readCaptureData(const utl_IPinML&, UnsignedM2D& captureData) const;
                bool hasSetup(const Core::Resource&) const;
                void debugDump(FILE*, int indent) const;

            private: // Disallow copies.
                BitStreamCapture(const BitStreamCapture&);
                BitStreamCapture &operator=(const BitStreamCapture&);
            }; // RuntimeManager::BitStreamCapture

            //--------------------------------------------------------
            // class for AnalogCapture control (setup and result) 
            // lives in runtimeManager singleton.  DataSpace grows to max size and is re-used.
            // implementation in runtimeEyeMeas.cpp
            class AnalogCapture { // RuntimeManager::AnalogCapture
                UIntLaneMem   _numUILaneMem;       // setup: user requested number of UIs for capture
                DoubleLaneMem _minVoltageLaneMem;  // setup: user requested mininum Vod for capture
                DoubleLaneMem _maxVoltageLaneMem;  // setup: user requested maximum Vod for capture
                UIntLaneMem   _uiOffsetLaneMem;    // setup: user requested offset into pattern start for capture

                typedef std::map<int, Cosmos::ArrayOfDouble> AnalogCaptureData; // <RsrcNum, capture data>
                AnalogCaptureData _captureData;       // result: data contains signal voltage(vod) at capture interval
                DoubleLaneMem _captureSampleInterval; // result: sample interval in which signal was captured

            public:
                AnalogCapture();
                ~AnalogCapture();

                void clearSetup(const utl_IPinML&);
                void setupCapture(const utl_IPinML&, const UnsignedS& numUI, const FloatS& minVoltage, const FloatS& maxVoltage, const UnsignedS& uiOffset);         
                void performCapture(Core::HWContext &hwc, const UserSequence&);
                void readCaptureData(const utl_IPinML&, FloatM2D& captureData, FloatM1D& sampleInterval) const;
                bool hasSetup(const Core::Resource&) const;
                void debugDump(FILE*, int indent) const;

            private: // Disallow copies.
                AnalogCapture(const AnalogCapture&);
                AnalogCapture &operator=(const AnalogCapture&);
            }; // RuntimeManager::AnalogCapture

            // class responsible for calculating coarse and fine delay values based
            // on FixtureCalibration trace propegation delays supplied by the 
            // user via the Adapterboard object
            class FixtureCal { // RuntimeManager::FixtureCal
                struct CalValues {
                    unsigned int fixtureCalTxValue;   // holds the average of the user supplied TX-P and TX-N trace properation delays in femto seconds
                    unsigned int coarseSteps;         // holds the number of coarse delay steps needed to compensate for user trace length (coarse delay steps are based on decimation-LSB)
                    unsigned int fineDelay;           // holds the fine delay (+/-) value (in femto seconds) of the TxGroup resources for user trace length
                    bool userDefinedRsrc;             // equals false for resource entries created by the SW driver

                    CalValues(unsigned int fixture) { fixtureCalTxValue = fixture; coarseSteps = fineDelay = 0; userDefinedRsrc = true; }
                    CalValues(unsigned int fixture, unsigned int coarse, unsigned int fine) { fixtureCalTxValue = fixture; coarseSteps = coarse; fineDelay = fine; userDefinedRsrc = false; }
                    CalValues &operator=(const CalValues &ot) { fixtureCalTxValue = ot.fixtureCalTxValue; coarseSteps = ot.coarseSteps; fineDelay = ot.fineDelay; userDefinedRsrc = ot.userDefinedRsrc; ; return *this; }
                };

                // Private Members
                std::map<Core::SitelessHwResource, CalValues> _calValues;  // indexed by lane resource, contains fixture calibration structure
                unsigned int _maxValue;                                    // holds the maximum trace prop. delay value in femto seconds

            public:
                FixtureCal();
                ~FixtureCal();

                //--------------------------------------------------------------------------------
                // The "resolve" method determines the "T0" value of the instrument by resolving
                // the user fixture calibration values based on the active decimation lsb.
                // This method needs to be called when the data-rate of the instrument changes.
                //--------------------------------------------------------------------------------
                void resolve ();

                //--------------------------------------------------------------------------------
                // Submit calibration factors (Adapterboard trace lengths). The argument is a map
                // indexed by SitelessHwResource and contains calibration value in femtoseconds.
                //--------------------------------------------------------------------------------
                void submit (std::map <Core::SitelessHwResource, unsigned int> &values);

                //--------------------------------------------------------------------------------
                // The "apply" method performs two functions, 1) it applies fixture calibration
                // onto the user value, and 2) it converts the user value into the FW register
                // value. There are two overloaded versions, one for a scalar interface; the 
                // other is for per-lane-values
                //--------------------------------------------------------------------------------
                bool apply (CalControl control, const Core::SitelessHwResource &lanes, unsigned int userValue, UIntLaneMem &result) const;
                bool apply (CalControl control, const std::map<Core::SitelessHwResource, unsigned int> &userValues, UIntLaneMem &result) const;

                //--------------------------------------------------------------------------------
                // The "clearSetup" needs to be called after a Adapterboard change. It "clears"
                // the fixture cal structure cache and resolve status
                //--------------------------------------------------------------------------------
                void clearSetup ();

                //--------------------------------------------------------------------------------
                // Prints the contents of this class
                //--------------------------------------------------------------------------------
                void debugDump(FILE *f=NULL, int indent=0) const;

            private: // Disallow copies.
                FixtureCal(const FixtureCal&);
                FixtureCal &operator=(const FixtureCal&);
            }; // RuntimeManager::FixtureCal

            //------------------------------------------------------------
            typedef std::map<int, PerInstrumentInfo*> PerInstrTable; // index is SlotID.
            typedef std::map<int, PatternStore*> PatStoreTable;      // index is Segment BusId
            typedef Cosmos::ManagedObjectMap<int, Core::HwRegisterStatus> BusyFlagTable; // index is RegisterBus.getUid();
            typedef std::vector<Core::SitelessHwResource> TxGroupTbl;
            typedef std::map<int, Core::Resource> StreamMap; // index is StreamID.

            Cosmos::Mutex &_mutex;
            const utl_HWAttr _allHwType;                   // All managed HwType info.
            Core::Resource _connPins;                        // Connected pins (no lane conversion)
            Core::SitelessHwResource _jitterDetLanes;        // Deterministic Jitter programmed lanes.
            Core::SitelessHwResource _jitterRanLanes;        // Random Jitter programmed lanes.
            Core::SitelessHwResource _driveStaticLanes;      // DriveHi/Lo static lanes. (defaults to none, IE PatternMode).
            Core::SitelessHwResource _compareOffLanes;       // Compare OffDriveHi/Lo static lanes. (defaults to none, IE PatternMode).
            Core::SitelessHwResource _driveLoopLanes;        // Drive loopback lanes. (defaults to none, IE PatternMode).
            Core::SitelessHwResource _patternSetupLanes;     // Controlled by PatternSetup event, contains lanes from Instrument Rows of PatternSetup.
            Core::SitelessHwResource _commitDataRateLanes;   // Controlled by commitDataRate() & waitForDataRate(), contains lanes in-progress of committing data rate.
            Core::SitelessHwResource _trigBackplaneLanes;    // Lanes with Trigger setup to Backplane.
            Core::SitelessHwResource _trigDutLanes;          // Lanes with Trigger setup to DUT.
        
            Core::SitelessHwResource _seqStartedTxLanes;     // Sequence started TX lanes.
            Core::SitelessHwResource _seqStartedRxLanes;     // Sequence started RX lanes.
            
            Core::SitelessHwResource _cPhyModeRsrcs;
            

            Core::SitelessHwResource _driveHiLanes;       // DriveHi  lanes. (set by setDriveMode)
            Core::SitelessHwResource _driveLowLanes;      // DriveLo  lanes. (set by setDriveMode)
            Core::SitelessHwResource _drivePatLanes;      // DrivePat lanes. (set by setDriveMode) 


            int            _currentPatSetupId;               // The id of the current/active PatternSetup (-1 for invalid)
            PerInstrTable  _instrTable;

            UIntLaneMem    _hwDCGainLaneCache;                 // Cache used for restoring the DCGain value after a DataRate commit
            UIntLaneMem    _hwEqualizationLaneCache;           // Cache used for restoring the Equalization value after a DataRate commit

            PatStoreTable  _pStoreTable;  // Fast-PerSegment (bus Uid) reference to PerInstr PatStore.
            BusyFlagTable  _busyFlgTable; // Fast-PerSegment (bus Uid) busy flag.

            SequenceList   _selectedSeqs; // List of selected sequences to load. Cleared by prepare.
            SequenceList   _activeSeqs;   // List of sequences that have executed and have not been stopped. Also cleared by prepare.

            unsigned int   _currentPrepCount; // Prepare Id

            int            _maxNumRxRsrcs; // Max num of RX Resources across all HSI instruments.
            GoNogoTest     _goNogoTest;   // Test-time GoNogo test controller
            EyeMaskTest    _eyeMaskTest;  // Test-time EyeMask Test controller: Setup and Results
            EyeScanTest    _eyeScanTest;  // Test-time EyeScan controller
            FixtureCal     _fixtureCal;    // Fixture Calibration support class

            BitStreamCapture    _bitStreamCapture;   // BitStreamCapture controller: Setup and Results
            AnalogCapture       _analogCapture;   // AnalogCapture controller: Setup and Results

            TxGroupTbl  _fanOutMode2Table;
            TxGroupTbl  _fanOutMode4Table;
            TxGroupTbl  _fanOutMode8Table;

            Core::Resource _allHwLanes;
            Core::Resource _allTxRsrcs;
            Core::Resource _allRxRsrcs;
            Core::Resource _allHSI1xRsrcs;

            double _userTimeout;
            unsigned int _bertSyncErrThreshold;

            void forceHomeKeepalive(const Core::SitelessHwResource& txLanes, const Core::SitelessHwResource& rxLanes);
            bool checkMemoryLicense(const Cosmos::BitMask &rxMemRequest, const Cosmos::BitMask &txMemRequest);
            bool checkFanOutMapping(
                FanOutMode fanOutMode,
                StreamMap &streamMap,
                Core::SitelessHwResource &startRsrc,
                Helios::UIntLaneMem &startRsrcMemory);
            void printFanOutMapError(
                HELIOS_DRIVER *heliosDriver,
                const Core::SitelessHwResource slotLanes,
                const std::string &seqName,
                const utl_IPinML &seqPins,
                Cosmos::ulong64 dataRate,
                StreamMap &streamMap,
                FanOutMode fanOutMode,
                std::set<std::string> &setError,
                std::ostream &detail,
                bool firstError);
            void printFanOutStreamError(
                int slot,
                const std::string &seqName,
                Cosmos::ulong64 dataRate,
                int numStreams,
                FanOutMode fanOutMode,
                std::ostream &detail,
                bool firstError);

            //------------------------------------------------------------
            // resolveFixtureCalibration: resolves the adapterboard fixture trace delay values into data structures for fast programming of fine and coarse delay; needs to be called after a data rate change
            void resolveFixtureCalibration ();

            // clearFixtureCalibration: clears the resolved fixture trace delay values; needs to be called after adapterboard change
            void clearFixtureCalibration ();

            // applyFixtureCalibration: apply fixture calibration applies the resolved adapterboard trace length delay values to the user delay
            bool applyFixtureCalibration (CalControl control, const Core::SitelessHwResource &lanes, unsigned int userValue, UIntLaneMem &result) const;
            bool applyFixtureCalibration (CalControl control, const std::map<Core::SitelessHwResource, unsigned int> &userValues, UIntLaneMem &result) const;
            
            //------------------------------------------------------------
            RuntimeManager(); // Singleton existence.
            ~RuntimeManager();
        public:
            static RuntimeManager &Reference(); // Get Singleton reference.

            static Core::HwStatus::TagPtr getSV3BusyTag(Core::Register&, unsigned int usTagDelay);
            void postLoadInitHardware();
            void setConnectState(const Core::Resource& rsrc, int);
            void setTriggerState(const Core::SitelessHwResource& backplaneLanes, const Core::SitelessHwResource& dutLanes, int);
            void setProgramState(const Core::SitelessHwResource& lanes, int);
            void setJitterStartState(const Core::SitelessHwResource& jitterDetOffLanes, const Core::SitelessHwResource& jitterDetOnLanes, const Core::SitelessHwResource& jitterRanOffLanes, const Core::SitelessHwResource& jitterRanOnLanes);
            void setDeterministicJitterStart(const Core::SitelessHwResource &lanes);
            void setRandomJitterStart(const Core::SitelessHwResource &lanes);
            void setDriveMode(const Core::SitelessHwResource& driveLoLanes, const Core::SitelessHwResource& driveHiLanes, const Core::SitelessHwResource& drivePatLanes, const Core::SitelessHwResource& driveLoopLanes);
            void setCompareMode(const Core::SitelessHwResource& compareOffLanes, const Core::SitelessHwResource& comparePatLanes);
            void setInstrumentMode(const Core::SitelessHwResource& diffRsrcs, const Core::SitelessHwResource& cPhyRsrcs);
            void setDCGainCache (const Core::SitelessHwResource &lanes, int hwValue);
            const UIntLaneMem &getDCGainCache () const;
            void setEqualizationCache (const Core::SitelessHwResource &lanes, int hwValue);
            const UIntLaneMem &getEqualizationCache () const;

            void setDataRate(const Core::SitelessHwResource&, Cosmos::ulong64);
            void commitDataRate();
            void waitForCommitDataRate(); // always call this method before read/write of SV3D registers;
            bool checkSpeedLicense();
            void setDriveOffset (const utl_IPinML& pins, const FloatM1D& value);
            void getConnected (Core::Resource&) const;
            const Core::SitelessHwResource& getSeqStartedTxLanes() const;
            const Core::SitelessHwResource& getSeqStartedRxLanes() const;
            const Core::SitelessHwResource& getCompareOffResource() const;
            const Core::SitelessHwResource& getLoopbackLanes() const;
            const Core::SitelessHwResource& getCPhyModeResources() const;
            void getTriggerConnectedLanes (Core::Resource&) const; // returns (_trigBackplaneLanes + _trigDutLanes)  
            const Core::Resource& getPatternSetupLanes() const;
            Cosmos::ulong64 getDataRate(const Core::ResourceItem&) const;
            FanOutMode getFanOutMode(const Core::ResourceItem& laneItm) const;
            Core::SitelessHwResource getFanOutPrimaryRsrc(const Core::ResourceItem& laneItm) const;

            bool isSequenceLoaded(UserSequence*);
            void selectSequence(UserSequence*);
            bool prepareSequence(bool clearSelectedSeqs);
            void getPatternSlotsUsed(UTL::StringS patternName, std::map<int, std::vector<int>>* patSlots, bool lastEntry);
            void startSequence(UserSequence*, bool);
            void stopSequence (UserSequence*);
            void waitForDone(UTL::TMResultM&, UserSequence*, UserWaveform *wfm=0);
            void deleteSequence(UserSequence*);  // Passing null, erases all sequence references.
            void getActiveSequenceName(const utl_IPinML& pins, StringM1D& seqName);
            unsigned int getCurrentPrepCount() const { return _currentPrepCount; }
            void clearPatSlots(const std::map<int, std::vector<int>>* patSlots, bool overwrite);
            bool verifyPatternData(StringS PatternName, const utl_IPinML& pins, const std::map<int, vector<int>>* patSlotUsage, 
                                   const UnsignedM2D& expectData, const std::map<int,int>* pgidLookup, bool kapPat);
            
            int  calcRxIndex(const Core::ResourceItem&) const; // Helios RxLane-index across all HSI instruments.
            int  getMaxRxIndex() const { return _maxNumRxRsrcs; }

            typedef enum { ErrCount, TestCount, FirstFailCount } CounterType;
            void readCounter(const utl_IPinML&, CounterType, UTL::UnsignedM1D&);

            void clearEyeMeasureSetup(const utl_IPinML& pins);
            void setupEyeMeasure(const utl_IPinML& pins, const UTL_SERDES_EYE_MEASURE_STRUCT&);
            void readEyeMeasureResult(const utl_IPinML& pins, TMResultM& result, UnsignedM2D& eyeMeaureFailData=UTL_VOID);
            void getEyeMeasureSetupAndResults(const utl_IPinML& pins, UTL_SERDES_EYE_MEASURE_RESULT_STRUCT& st);
            bool checkIfEyeMeasAndFail(const Core::SitelessHwResource&, bool &hasFail);
            bool checkIfEyeMeasure(const Core::SitelessHwResource&);

            void clearBitStreamCapture(const utl_IPinML& pins);
            void setupBitStreamCapture(const utl_IPinML& pins, const UTL_SERDES_BITSTREAM_CAPTURE_STRUCT&);
            void readBitStreamCapture(const utl_IPinML& pins, UnsignedM2D& captureData=UTL_VOID);
            bool checkIfBitStreamCapture(const Core::SitelessHwResource&);

            void clearAnalogCapture(const utl_IPinML& pins);
            void setupAnalogCapture(const utl_IPinML& pins, const UTL_SERDES_ANALOG_CAPTURE_STRUCT&);
            void readAnalogCapture(const utl_IPinML& pins, FloatM2D& captureData=UTL_VOID, FloatM1D& sampleInterval=UTL_VOID);
            bool checkIfAnalogCapture(const Core::SitelessHwResource&);

            PatternStore *getPatStore(int, PatType) const; // Index is Segment (Bus.getUid());
            long long  getMemoryUsage(int& patSlotsUsed, int& totalPatSlots, int& segId);
            std::map<int, long long> getPatSlotSizes(int segId);
            
            void clearUserStorage(); // Wipes out all pattern memory


            void debugDump(FILE* fp, int indent=0) const;

            void waitForBusy(Core::HWContext&, double timeout, const std::string &name);
            void setBertSyncErrThreshold(unsigned int value);
            unsigned int getBertSyncErrThreshold() const { return _bertSyncErrThreshold; };

            // submitFixtureCalibration: The passed in fixture calibration values are indexed by lane (not resource) and contain 
            // the user trace delay values from their adapterboard. The 'P' and the 'N' values of a TX lane are averaged
            // together. Any RX lane values are ignored.
            void submitFixtureCalibration (std::map <Core::SitelessHwResource, unsigned int> &values);

            // adapterboardChange: notifies the RuntimeManager of an adapterboard change
            void adapterboardChange();


            void setUsageModel(const Core::SitelessHwResource &lanes, UsageModel usage);
            UsageModel getUsageModel(const Core::SitelessHwResource &lanes);
	    bool SerdesUsageModelCheck (const utl_IPinML &pins);

            // force firmware switcb on boards associated with pins 
            bool setSV3dType(const utl_IPinML& pins,SV3DType type); 
            bool containsComboFirmware();
            bool reflashComboSV3d(const utl_IPinML& pins);
            void SV3DSelfReset(const utl_IPinML& pins);
            bool dumpSV3dType(const utl_IPinML& pins);

        private: // Disallow copies.
            RuntimeManager(const RuntimeManager&);
            RuntimeManager &operator=(const RuntimeManager&);
        }; // RuntimeManager

    } // Helios
} // LTXC
