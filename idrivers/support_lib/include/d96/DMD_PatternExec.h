#ifndef DMD_PATTERN_EXEC_H
#define DMD_PATTERN_EXEC_H

// ***************************************************************************** 
// DMD_PatternExec.h
// ***************************************************************************** 

#include "dev/UTLPatternSupport.h"
#include "include/dev/UTL_BaseWrapper.h"
#include "dev/UTLPatSetupSupport.h"
#include "dev/UTLBurstSupport.h"
#include "include/user/UnisonObjects.h"
#include "include/user/UnisonVars.h"
#include "include/dev/PinSupport.h"
#include <DMD_PatternLV.h>
#include "system/include/common/CSCBasicTypes.h"
#include "system/include/common/XMLSerializer.h"
#include "include/dev/UnisonDriver.h"
#include "include/user/UnisonInclude.h"
#include "system/include/CException.h"
#include "include/dev/UTLCommonDigitalSupport.h"
#include "include/user/UnisonVars.h"
#include "include/dev/UTL_BaseWrapper.h"
#include "system/include/common/CSCInstrumentTypes.h"
#include "include/dev/PinSupport.h"
#include "CSCDPIN96VMCOpCode.h"
#include "CSCBasicTypes.h"
#include "CscDmdApi.h"
#include "CSCRM_ScanChainMapImpl.h"
#include <vector>
#include "CSCInstrumentTypes.h"
#include "CException.h"   
#include <map>

#if !defined(DMD_WFCOMPILER_H)
#include "DMD_WFCompiler.h"
#endif

#define OmniInstrSize 14
#define NUM_JMP_SLOTS 4
#define FIRST_JMP_SLOT 4
#define MaxDPIN96RestrictedFailCaptures  768  // 16 per channels * 48 chans per vmc

template <typename T> class PtrVector: public std::vector<T>
{
public:
    ~PtrVector();
};

class DMD_PatternChanges {
    public:
        // set the opcode/operand at a VMC address
        static bool modifyPatternInstruction(csc::VecMemAddr addr, CSC::DMD::DPIN96VMCOpCode opcode, unsigned int operand, int patternId, int burstId, int execIdx);

        // remove all modified VMC opcode/operand pairs for a given patternId and burstId
        static void removeConflictingPatternInstructions(int patternId, int burstId, int execIdx);


    template <typename T> class PtrVector: public std::vector<T>
    {
    public:
    	~PtrVector();
    };

    private:
        DMD_PatternChanges() :
            _burstId(-1)
        {
        }
        ~DMD_PatternChanges()
        {
        }

        // set the opcode/operand at a VMC address
        bool modifyPatternInstruction(csc::VecMemAddr addr, CSC::DMD::DPIN96VMCOpCode opcode, unsigned int operand);

        // remove all modified VMC opcode/operand pairs
        void removeModifiedPatternInstructions();

        typedef std::pair<CSC::DMD::DPIN96VMCOpCode, unsigned int> OpcodeOperand;
        typedef std::map<csc::VecMemAddr, OpcodeOperand> ModifiedPatternInstructionMap; // addr, opcode, operand

        int				_burstId;
        int _execIdx;

	ModifiedPatternInstructionMap	_modifiedPatternInstructionMap;

	static PtrVector<DMD_PatternChanges *>	_patternChanges;
};

class DMD_PatternExec {
    public:

        typedef std::pair<csc::VecMemAddr, csc::VecMemAddr> MaskRegion; // first addr, last addr
        typedef std::vector<MaskRegion> IgnoreFailRegions;

        typedef std::pair<CSC::DMD::DPIN96VMCOpCode, unsigned int> OpcodeOperand;
        typedef std::map<csc::VecMemAddr, OpcodeOperand> ModifiedVMCInstructionMap; // addr, opcode, operand

        DMD_PatternExec(unsigned int burstId);
        ~DMD_PatternExec();

        // PatternExec standard operations
        bool Evaluate();
        bool EvaluateBurst();
        bool ExecPrep();
        bool Execute();
        bool isSharedVmcSlotSite() { return _sharedVmcSlotSite; }
        bool needCheckOverflow()   { return _checkOverflow; }
        int  getCollectedDatalogSize() { return _collectedDatalogSize; }
        void DebugDump(FILE* file, int indent);

        // remove all VMC modifications.
        void removeAllVMCModifications();

        // set the VMC sequencer start address
        //   Note: this is static to allow the CaptureTool to minimally change a burst setup at a low level
        //   and re-run the burst without all the overhead of performing an ExecutePattern() call.
        static void setStartAddress(csc::VecMemAddr startAddr, csc::VecMemAddr captStartAddr);
        // move to public and static, so others can use this function too.
        static DMD_PatternLV *GetPatternLV(const UTLDigitalSlice& digSlice, UTLPatternSupport &patSupport);

        // TODO: Will not be needed in UDIG ... will need to be removed
        static void usePatternSetupIgnoreCount(bool value) { pe_cache()->_usePatternSetupIgnoreCount = value; }
        static int getLastBurstStartAddr() { return pe_cache()->_lastBurstStartAddr; }
        static int getLastBurstStopAddr()  { return pe_cache()->_lastBurstStopAddr; }

        void ProcessSetCapture();

        // Simplified version of LoadBurstSetup for use by slot-to-slot cal (DCV)
        bool LoadSlotCalBurstSetup();

        unsigned int GetJumpTableSizeForSlice(const UTLDigitalSlice& slice);

        class SliceSetup {
            public:

            SliceSetup() : _startAddr(-1), _stopAddr(-1), _scanStartAddr(0xffffffff),
                _scanOffset(0), _jumpTableSlot(0), _jumpTableFromAddr(0), _jumpTableToAddr(0),
                _numSeqInstr(0), _omniSeqImage(NULL), _stopOnCount(-1), _digSlice(0,1) {}

            // copy constructor to handle vector resize() of which these are a part
            SliceSetup(const SliceSetup &Other);

            ~SliceSetup() {
                delete[] _omniSeqImage;
            }

            int                             _fromPatLVId;
            int                             _toPatLVId;

            int                             _startAddr;
            int                             _stopAddr;
            int                             _stopTiPatId;
                std::vector<csc::VecMemAddr>    _maskedMatchVectors;
                csc::VecMemAddr                 _scanStartAddr;
                unsigned int                    _scanOffset;
                std::vector<csc::UINT32>      _jumpTableSlot;
                std::vector<csc::VecMemAddr>    _jumpTableFromAddr;
                std::vector<csc::VecMemAddr>    _jumpTableToAddr;
            unsigned int                    _numSeqInstr;
            unsigned int*                  _omniSeqImage;
            int                             _stopOnCount;
            UTLDigitalSlice                 _digSlice;

        };

        static bool                     _debugPrint;
        static bool                     _captPrint;               
        typedef std::map<int, DMD_PatternExec::SliceSetup*> DigSliceSetupMap;

    private:

        typedef enum {
            OmniFirstIncrement,
            OmniAfterMatchIncrement,
            OmniMatchRepeat,
            OmniUnConditionalIncStop,
            OmniConditionalIncStop
        } OmniInstrType;

        class OmniSeqInstr {
            public:
                OmniSeqInstr(OmniInstrType instrType, int stopOnCount = -1, int matchRepeatCount = -1);

                unsigned int    _omniInstruction[OmniInstrSize];
        };


        class BurstSetup {
            public:

            BurstSetup() {}
            ~BurstSetup() {
                DigSliceSetupMap::iterator sliceItr (digSliceSetup.begin());
                for (; sliceItr != digSliceSetup.end(); ++sliceItr) {
                    delete sliceItr->second;
                }
                digSliceSetup.clear();
            }

            // copy constructor to handle vector resize() of which these are a part
            BurstSetup(const BurstSetup &Other);

            DigSliceSetupMap  digSliceSetup;

            int            _patRow;
        };

        std::vector<BurstSetup>         _burstSetups;

        // disallow default constructor and copy constructor
        DMD_PatternExec();
        DMD_PatternExec(const DMD_PatternExec &);

        // retreive pattern load variation pointer
        DMD_PatternLV *GetPatLV(const UTLDigitalSlice& digSlice, UTLPatternSupport &patSupport);

        // Load burst setup to hardware
        bool LoadBurstSetup();

        // validates and extracts setup data for an entire burst execution into _burstSetups[0]
        bool createSetupForEntireBurst();

        // validates and extracts setup data for a range of pattern rows into a supplied burstSetup
        bool createBurstSetupForPatternRange(BurstSetup& burstSetup, const UTLDigitalSlice& digSlice, unsigned int fromPatRow, unsigned int toPatRow);
        // Simplified version of createBurstSetupForPatternRange for use by slot-to-slot (DCV)
        bool createBurstSetupForSlotCal(BurstSetup& burstSetup, const UTLDigitalSlice& digSlice);

        // Verify Jump Slots are valid
        bool VerifyJumpSlots(SliceSetup *sliceSetup, const UTLDigitalSlice& digSlice, unsigned int fromPatRow, unsigned int toPatRow);

        // dump slice info to dataview
        void BurstSetupDebugPrint(BurstSetup& burstSetup, FILE* file, int indent);

        // validate DSP controlrefs for the entire burst, extract DSP send setup date into the supplied burstSetup
        bool updateBurstSetupWithDspControlInfo(SliceSetup *digSliceSetup);

        // load burst setup to hardware; perform minimal setup if burstChanged is false
        bool loadSetupToHardware(const BurstSetup & burstSetup, bool burstChanged, int burstId, int execIdx, bool isSlotCal);


        // set the opcode/operand at a VMC address
        bool modifyVMCInstruction(csc::VecMemAddr addr, CSC::DMD::DPIN96VMCOpCode opcode, unsigned int operand);

        // remove all modified VMC opcode/operand pairs
        void removeModifiedVMCInstructions();

	// remove VMC changes that conflict with the current burst setup / thread
	void removeBurstPatternChanges(int burstId, int execIdx);


        // remove inserted VMC capture start/stop enables
        void removeCaptureRegions();

        // Setup Datalogging
        void SetupDatalogging( const int collectSize, DIGITAL_COLLECT_MODE& collectMode );

        SliceSetup *GetBurstSliceSetup( DigSliceSetupMap& digSliceSetup, int patLVId);

        UTLPatternSupport GetPatternFromBurstLoader(int patRow);

        bool HasDspControlRefs(UTL_ReferenceType type);

        bool CheckForAnyDPin96ToProcess(int transCount);

        unsigned int                    _burstId;

        // setup values common to all burst executions
        int     _scanConfigId;
        bool    _hasDspSendRefs;
        bool    _hasDspCaptureRefs;
        bool    _scanPgidToPinTypeDirty;
        bool    _needEvaluateOnExecute;
        bool    _needExecPrepOnExecute;
        bool    _needInitSetStopOnFailEnable;
        bool    _needInitSetIgnoreFailCountEnable;
        bool    _needFilterForD96Pins;
        bool    _haveDpin96ToProcess;
        int     _numRowsInBurst;
        int     _patRow;
        int     _stopOnCount;
        bool    _sharedVmcSlotSite;
        bool    _checkOverflow;
        int     _collectedDatalogSize;
                
        UTL_PB_RTVFlags _rtvFlags;

        void CapturePreSetup( int CaptureMode );

	std::map<int, DMD_WFCellType> _scanPgidToPinType;
 
	// support objects
	UTLBurstExecSupport    _burstExecSupport;
	UTLBurstLoaderSupport  _burstLoader;
	
	// this is the run time check against ExecPrep() transaction count. If the
	//  transaction count has changed,  ExecPrep() need be called at run time.
	int    _transactionCount; 
        // this is the run time check against EvaluateBurst() transaction count.
	// If the transaction coun has changed, EvaluateBurst() need be called at run time.
	int    _evaluateTransactionCount;
        // this is the run time check against ExecPrep() transaction count.
	// If the transaction coun has changed, ExecPrep() need be called at run time.
	int    _execPrepTransactionCount;

	// Saved capture related registers
	CSC::DMD::CSCCaptureMode _savedCaptureMode;
	CSC::DMD::CSCMatchCaptureMode _savedMatchCaptureMode;
	CSC::DMD::CSCDCMAttr _savedCaptureAttribute;
	CSC::DMD::CSCDCMArm _savedArmControl;
	CSC::DMD::CSCDCMTrig _savedTrigControl;
	unsigned int _savedTrigCycle;
	unsigned int _savedStopCounter;
	CSC::DMD::CSCEnableStatus _savedStopEnable;

	class DMD_PE_ConcurrentCache
	{
	public:
		DMD_PE_ConcurrentCache();
		~DMD_PE_ConcurrentCache();
	        ModifiedVMCInstructionMap    _modifiedVMCInstructionMap;
	        IgnoreFailRegions            _insertedIgnoreFailRegions;

	        std::vector<csc::VecMemAddr>                  _insertedCaptureStarts;
	        std::vector<csc::VecMemAddr>                  _insertedCaptureStops;
	        std::vector<CSC::DMD::CSCCaptureMode>         _insertedCaptureModes;
	        std::vector<CSC::DMD::CSCMatchCaptureMode>    _insertedMatchCaptureModes;

	        int                          _lastTriggerOnCountBoardIdx;
	        int                          _lastTriggerOnCountVmcNum;
	        int                          _lastTriggerOnCountSyncLine;

	        bool                         _usePatternSetupIgnoreCount;     // TODO: to be removed, not needed in UDIG
	        int                          _lastBurstStartAddr;
	        int                          _lastBurstStopAddr;
	        csc::VecMemAddr              _lastBurstScanStartAddr;
	        unsigned int                 _lastBurstScanOffset;
	        std::vector<csc::UINT32>   _lastBurstJumpTableSlot;
	        std::vector<csc::VecMemAddr> _lastBurstJumpTableFromAddr;
	        std::vector<csc::VecMemAddr> _lastBurstJumpTableToAddr;
	};
	static PtrVector<DMD_PE_ConcurrentCache *> _pe_cache;
	static DMD_PE_ConcurrentCache * pe_cache( void );
};

class DMD_PatExecMgr {
    public:
        ~DMD_PatExecMgr();

        // returns singleton instance
        static DMD_PatExecMgr * Instance(); 

        // get PatternExec instance for burstId, or create one if necessary
        DMD_PatternExec * GetPatternExec(unsigned int burstId);

        void setDspCaptureActive(bool active)   { _dspCaptureActive = active; }
        bool isDspCaptureActive() const         { return _dspCaptureActive; }

        void setActiveBurstId(unsigned int burstId)    { __activeBurstId = burstId; }
        unsigned int  getActiveBurstId() const         { return __activeBurstId; }

        void setActiveBurstExecId(int execId)  { _activeBurstExecId = execId; }
        int  getActiveBurstExecId() const { return _activeBurstExecId; }

    private:
        DMD_PatExecMgr() : _dspCaptureActive(false), __activeBurstId(UTLBaseWrapper::InvalidID), _activeBurstExecId(-1) {}

        static DMD_PatExecMgr * _instance;

        typedef std::map<unsigned int, DMD_PatternExec*> DMD_PatExecArrayMap;

        DMD_PatExecArrayMap _patExecArray;

        bool _dspCaptureActive;
        unsigned int  __activeBurstId;
        int  _activeBurstExecId;
};

struct DMD_ChannelData {
    DMD_ChannelData() : channel1(-1), channel2(-1), rsc(-1), slot(-1) {}
    DMD_ChannelData(const DMD_ChannelData& other) : 
	channel1(other.channel1), 
	channel2(other.channel2),
	rsc(other.rsc),
	slot(other.slot)
    {}

    int channel1;
    int channel2;
    csc::ResID  rsc;
    int slot;
};


struct DMD_ScanChainData {
    DMD_ScanChainData() {}
    
    UTL::PinML                     ScanPins;
    std::vector<DMD_ChannelData>   ChannelData;

    int GetNumPins() { return ScanPins.GetNumPins(); }
};

class DMD_VmcSetup {
 public:
    DMD_VmcSetup(): _Rsc(-1) {}
    ~DMD_VmcSetup() {}
    void AddPin(int pgid, DMD_WFCellType pin_type);
    int GetNumInputPins() const { return _InputPins.size(); }
    int GetNumOutputPins() const  { return _OutputPins.size(); }
    csc::ResID  GetResource() { return _Rsc; }
    int GetSlot() { return _Slot; }

    std::vector<int>& GetInputPins()  { return _InputPins; }
    std::vector<int>& GetOutputPins() { return _OutputPins; }
    void SetResource(csc::ResID rsc) { _Rsc = rsc; }
    void SetSlot(int slot) { _Slot = slot; }

 private:
    std::vector<int> _InputPins;
    std::vector<int> _OutputPins;
    csc::ResID _Rsc;				
    int _Slot;
};

// Used only to assign channels to scan buses and scan buses to scan chains when using all three ScanBus bits
// for DSP Send.  There will be one instance per VMC contained in the user's pinlist.
class DMD_VmcDspScanBusAllocator {
  public:
    DMD_VmcDspScanBusAllocator(): _scanBus(-1), _scanBit(3), _scanChain(-1) {}
    ~DMD_VmcDspScanBusAllocator() {}

    // Allocates a tester channel to the next available ScanBus bit, advancing to the next ScanBus when needed
    // Returns the scanChain and scanBit allocated.
    void addChannel(int boardChannel, int& scanChainUsed, int& scanBitUsed);

    // forces the next call to addChannel() to allocate the first bit of the next available ScanBus
    void forceNextScanBus();

    static int getNumScanChains() 		 		{ return _maxScanChain + 1; }
    static int getMaxScanBusesUsed()				{ return _maxScanBus + 1; }
    static void initAllocator();
    int getNumScanBuses() const					{ return _scanBus + 1; }

  private:
    static int _maxScanChain;
    static int _maxScanBus;
    int _scanBus;
    int _scanBit;
    int _scanChain;
};


struct DMD_ScanConfigMapData {
 public:
    DMD_ScanConfigMapData(csc::ResID res, 
			  csc::Channel channel,
			  bool inputPin,
			  csc::UINT32 uiSignal,
			  csc::UINT32 uiScanBusUsed): 
	m_oneChannel(true), m_inputPin(inputPin), m_res(res), m_channel(channel), m_uiSignal(uiSignal), m_uiScanBusUsed(uiScanBusUsed) {}

    DMD_ScanConfigMapData(csc::ResID res, 
			  csc::Channel channel,
			  csc::UINT32  uiSignal,
			  csc::Channel other_channel,
			  csc::UINT32  other_uiSignal,
			  csc::UINT32 uiScanBusUsed): 
	m_oneChannel(false), m_inputPin(false), m_res(res), m_channel(channel), m_uiSignal(uiSignal), m_other_channel(other_channel),
	m_other_uiSignal(other_uiSignal), m_uiScanBusUsed(uiScanBusUsed) {}
	
    bool         m_oneChannel;
    bool         m_inputPin;
    csc::ResID   m_res;
    csc::Channel m_channel;
    csc::UINT32  m_uiSignal;
    csc::Channel m_other_channel;
    csc::UINT32  m_other_uiSignal;
    csc::UINT32  m_uiScanBusUsed;
};



class DMD_ScanSetup {
    public:
    DMD_ScanSetup(int id);
    DMD_ScanSetup(int id, const UTL::ArrayOfPinML &pinMLArray, int hw_type, bool perSite, StringS name, const std::map<int, DMD_WFCellType>& pinDirectionMap);
    ~DMD_ScanSetup();

    const UTL::ArrayOfPinML&   GetScanPins() const;
    int                 GetScanMode();
    std::map<int, int>& GetScanChainMap();
    bool                Valid() const;
    bool IsDirty() const { return _IsDirty; }
    bool                IsPerSite() const; //true, is  the data can be unique for each site  
    bool                Resolve();         // resolve the chain IDs, etc.
    bool                Execute();         // load setups to hardware
    void                Clear();           // cleares the current config map. It clears the SW cache.
    void 		UnloadScanConfigMap(); // it's the opposite of load scan config map. It clears the scan set up in HW.
    int                 GetChannelScanBus(int resID, int channel);
    const std::map<int, DMD_WFCellType>& GetPinDirectionMap() { return _PinDirectionMap; }
    static DMD_ScanSetup *GetScanSetup(int id);
    static int SubmitScanSetup(const UTL::ArrayOfPinML &arrayPinML, 
			       int ldrid,  
			       bool perSite = false, 
                               StringS name = "");
    static void clearScanSetups();


    //
    // Methods to support the DSP 3-bit ScanBus packing technique
    //

    // Return number of scan chains used during allocation
    int getNumScanChains() const	{ return _NumScanChainsUsed; }

    // Get allocated scanChain and scanBit for a tester channel
    bool getDspScanChainData(csc::ResID resource, int boardChannel, int& scanChain, int& scanBit) const;
    
    private:
    int          _ConfigID;           // index into the ScanConfigs array
    UTL::ArrayOfPinML _PinMLArray;
    int          _ScanMode;
    int          _HwType;
    bool         _IsDirty;
    bool         _PerSite;   //if the data is shared  across the sites. Requires different scan Maps     
    UTL::StringS _name;
    int          _MaxScanBusCount;
    int          _MaxScanChainCount;
    int          _NumScanChainsUsed;
    std::map<int, int> _MapScanChains; //maps pgid to scan chain id
    std::map<csc::ResID,CSCRM_ScanChainMapImpl*> _ScanMapPerRes; //in case of  per site  loading,  keep the data here instead of SCSRM_ResMap class
    static PtrVector<DMD_ScanSetup *> ScanSetups;
    std::map<unsigned int, UTL::PinML*> _PinPairsMap;
    std::vector<DMD_ScanConfigMapData> scanConfigData;
    std::map<int, DMD_WFCellType> _PinDirectionMap;


    void GetScanChainData (std::vector<DMD_ScanChainData> & scan_chain_data);
    void GetChainChannelData (DMD_ScanChainData& ChainData, const UTL::PinML& pinml, const UTL::SITE* Sites, int nsites, 
			      std::map<int, DMD_WFCellType>* pgidToPinType);

    //
    // Methods to support the DSP 3-bit ScanBus packing technique
    //

    typedef std::map<int, DMD_VmcDspScanBusAllocator*> VmcToDspScanBusAllocatorMap;
    VmcToDspScanBusAllocatorMap _vmcToDspScanBusAllocatorMap;

    typedef std::pair<csc::ResID /*resource*/, int /*boardChannel*/> ResChannelPair;
    typedef std::pair<int /*scanChain*/, int /*scanBit*/> ChainBitPair;
    typedef std::map<ResChannelPair, ChainBitPair> ResChanToChainBitMap;

    ResChanToChainBitMap _resChanToChainBitMap;

    // assign DSP channels to ScanBuses for a 3-bit DSP Send or Send Group
    bool Resolve3bitDspSend();

    // assign DSP channels to ScanBuses for these pins
    bool Resolve3bitDspSendForPins(const PinML &pins);

    // allocates a DSP ScanBus bit for the VMC associated with a tester channel
    bool addDspScanChannel(const utl_PinSRec& pinRec);

    // forces the next call to addDspScanChannel() to allocate the first bit of the next available ScanBus
    void forceNextScanBus();

    void dumpDspSendAllocation() const;
};

// Used to store slot/vmc info to determine Packing algorithm for DSP Send.  
// There will be one instance per VMC contained in the user's pinlist.
class DMD_VmcDspInfo {
  public:
    DMD_VmcDspInfo(int vmc, int slot, int rngStart, int rngEnd): _vmc(vmc), _slot(slot), _rngStart(rngStart), _rngEnd(rngEnd), _numCh(0), 
                                                                 _pinId_to_numSites(), _site_to_numPins() {}

    ~DMD_VmcDspInfo();

    // gets associated slot number
    int getSlot() { return _slot; }

    // keeps track of vmc utilization
    void addChannel(int pinId, int site, PinM pin);

    // gets number of channels being used in this vmc
    int getNumChannelUsed() { return _numCh; }

    // calculates number of Scan buses needed to pack by given algorithm
    int getNumScanBus(bool packByPins); 

    // determine packing algorithm based on vmc utilization false:PackBySite true:PackByPins 
    bool getPackAlgorithm();

    // checks if vmc config will resolve for a given algorithm & maxScanBusCount
    bool resolveVmc(bool packByPins, int maxScanBuscount);

    // print config info (pass selected alogrithm & maxScanBusCount to call resolveVMC() internally)
    void printConfig(bool packByPins, int maxScanBusCount);

  private: 
    int _vmc;
    int _slot;
    int _rngStart;
    int _rngEnd;
    int _numCh;
    std::map <int, int> _pinId_to_numSites;
    std::map <int, int> _site_to_numPins;
};

#endif // DMD_PATTERN_EXEC_H
