/*************************************************************************\
 * (c) Copyright 2002-2013, LTX-Credence Corporation                       *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
 *   writing by LTX-Credence, you have no license to use or exploit this   *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of LTX-Credence.           *
 *   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

#include "dev/UTLWaveformSupport.h"
#include "dev/UTLPatSetupSupport.h"
#include "UnisonDriver.h"
#include <set>

namespace LTXC {
    namespace HSI {
        class WFCompiler;                       // Forward reference
        class WFCompilerManager;                // Forward reference
        class WFCompilerSlice;                  // Forward reference

        enum HSI_Marker {
            DRV,
            NUM_MARKERS
        };
        // xlation table array
        typedef std::vector< UTL_WaveformLib * > TranslationTableArray;

        class LowSpeedAttr {
        private:
            UTL::PINMODE_DRIVE Drv;
            UTL::PINMODE_COMPARE Cmp;
            LowSpeedAttr (const LowSpeedAttr &); // not allowed
        public:
            // constructor / destructor
            LowSpeedAttr () {
                // defaults
                Drv = UTL::PMDRV_NOT_DEFINED;
                Cmp = UTL::PMCMP_NOT_DEFINED;
            }
            ~LowSpeedAttr () {}
            bool operator ==(const LowSpeedAttr &attr) {
                if (Drv == attr.Drv)
                    return true;
                else
                    return false;
            }

            // setX()
            void SetPinModeDrive(UTL::PINMODE_DRIVE drv) { Drv = drv; }
            void SetPinModeCompare(UTL::PINMODE_COMPARE cmp) { Cmp = cmp; }

            // getX()
            UTL::PINMODE_DRIVE GetPinModeDrive() const { return Drv; }
            UTL::PINMODE_COMPARE GetPinModeCompare() const { return Cmp; }
        };
        // pinmodes indexed by parent's pin index
        typedef std::vector<LowSpeedAttr *> PinModeArray;

        // needs to be unique addresses
        typedef std::set<unsigned int> LTSASet;

        // ---------------------------------------------------------------------------
        // Class : AliasGroup
        // Notes : Support class for the WFCompilerSlice class. Contains HSI specific
        //         data related to the WaveformCells
        // ---------------------------------------------------------------------------
        class AliasGroup { 
        public: 
            AliasGroup(int alias_group_id, int pin, WFCompilerSlice &parent);
            ~AliasGroup();
            
            // Validate and Resolve waveform usage and find choices
            bool Resolve();
            // Validates that the referenced AliasGroup is timing compatible with this AliasGroup
            bool CompatibleTiming (AliasGroup *ref_alias_group);
            // Validates that the other AliasGroup is master pin compatible with this AliasGroup
            bool MasterPinCompatible (AliasGroup *other);
            // Return the Pin this object represents
            int GetPin() const;
            // Return the WFTNameId this object represents
            int GetWFTNameId() const;
            // Return the user expression associated with this AliasGroup / Event
            const UTL::Expression &GetExpression (HSI_Marker marker) const;
            
            // Set the Composite Cells for the group
            void AddCompositeCell(unsigned int id);
            // Get the set of Composite Cells for the group
            const std::set<unsigned int> &GetCompositeCells() const;
            // Get the composite cellid from the resolved ccell list given a type
            int GetResolvedCompositeCellId(HSI_Marker type) const;
            void DebugDump(FILE *file, int indent = 0) const; 

        private:
            // Reference back to parent Slice object 
            WFCompilerSlice &Parent; 
            // Pin index for me
            int Pin;
            // The WFTNameId this class represents; the id can be used to construct a UTLWFTNameSupport
            int WFTNameId;
            // Array of CompositeCells (ID for UTLCCellSupport IDs) this represents
            std::set<unsigned int> CCells;
            // Drive timing expressions for this group
            UTL::Expression EdgeExprs[NUM_MARKERS];
            // The GetID of the UTLCCellSupport objects that drove the Drive timing expressions
            int ResolvedCCells[NUM_MARKERS];
            
            AliasGroup();                              // Disable
            AliasGroup(const AliasGroup &);            // Disable
            AliasGroup &operator=(const AliasGroup &); // Disable
            bool operator==(const AliasGroup &) const; // Disable
            bool operator!=(const AliasGroup &) const; // Disable
        };
        typedef std::vector<AliasGroup *> AliasGroupArray;


        // ---------------------------------------------------------------------------
        // Class : LaneUsage
        // Notes : Support class for the WFCompilerSlice class. Contains the pin and
        //         marker expressions for a given Lane 
        // ---------------------------------------------------------------------------
        struct HSI_UsageInfo {
            int Pin;
            int AliasGroupIndex;
        };

        class LaneUsage { 
        public: 
            LaneUsage(WFCompilerSlice &parent); 
            ~LaneUsage(); 

            // Reset the class to initial state for incremental update 
            void Zap();
            // Return the WFTNameId this object represents
            int GetWFTNameId() const;
            // adds usage to the data array
            bool AddUsage(const AliasGroup *alias_group, HSI_UsageInfo &usage);
            // return the expression id given the expression type
            int GetLocalExprId (bool create = false); 
            // Validates that the other LaneUsage is master pin compatible with this LaneUsage
            bool MasterPinCompatible (LaneUsage *other);
            // marks this lane as a master lane (used by MCL)
            void SetMaster (bool is_master, int master_lane_index);
            // returns true if this lane is used as a master lane (false otherwise)
            bool IsMaster () const;
            // returns index of my master
            int GetMasterLaneIndex() const;
            // DebugDump for this class
            void DebugDump(FILE *file, int indent = 0) const;

            friend class WFCompilerSlice;
        private:
            // Reference back to parent Slice object
            WFCompilerSlice &Parent;
            // The WFTNameId this class represents; the id can be used to construct a UTLWFTNameSupport
            int WFTNameId;
            // The waveform table row id used for resolve
            int WFTableRowId;
            // boolean containing if this is a master lane (used by MCL)
            bool MasterLaneFlag;
            // index to the master 
            int MasterLaneIndex;
            // index is arbitrary, contents are usage info for this lane
            std::vector<HSI_UsageInfo> LaneUsageInfo; 
            // Drive and IO user timing expressions for this lane
            UTL::Expression TimingExprs[NUM_MARKERS];
            // Marker expression Ids for drive and compare timing
            int LocalExprId;

            LaneUsage(const LaneUsage &);   
            LaneUsage();                    
        };
        typedef std::vector<LaneUsage *>LaneUsageArray;

        // ---------------------------------------------------------------------------
        // WFCompiler::WFCGroupData will contain group based information
        // that will be used for quick access to wfcgroup setup and execution
        // ---------------------------------------------------------------------------
        class WFCGroupData {
        public:
            WFCGroupData (WFCompilerSlice &parent, unsigned int group_id);
            ~WFCGroupData ();

            bool ResolvePeriod();

            const UTL::StringS GetGroupName() const;
            const UTL::Expression &GetUserExpression() const;
            int GetLocalExprId() const;
            unsigned int GetWFCGroupId() const;
            void Zap(); 
            void DebugDump (FILE *fout, int indent) const;
        private:
            WFCompilerSlice &Parent;
            unsigned int GroupId;
            // Expression from the user
            UTL::Expression UserPeriod;
            // Input string for Expression so we can see it change
            std::string UserPeriodStr;
            // Expression ID for local expression created
            int LocalExprId;

            WFCGroupData ();
            WFCGroupData (const WFCGroupData&);
            WFCGroupData &operator= (const WFCGroupData&);
        };


        // ---------------------------------------------------------------------------
        //HSI::WFCompilerSlice 
        // ---------------------------------------------------------------------------
        class WFCompilerSlice {
        protected:
            LTXC::HSI::WFCompiler &Parent;
            // same as the WFCompiler Id
            int Id;
            UTLDigitalSlice Slice;
            std::map<unsigned int, WFCGroupData *> WFCGroups;
            // All the pins for the overall Slice. On DualSlice it will be the union of both UTLDigitalSlice pin groups
            PinML SlicePinML;
            // Expression with all the pins in SlicePinML, used for Period MCL
            int SlicePinsExprId;
            std::vector<bool> SlicePins;
            // Master pin lookup   - indexed by pgid, contains master pgid  
            std::vector<int> MasterPins;
            // Master pin groups   - indexed by pgid, contains pingroup expression id  
            std::vector<int> MasterGroups;  
            // Master pin lookup   - indexed by pgid, contains master pgid  
            std::vector<int> MCLMasterPins;
            // Master pin groups   - indexed by pgid, contains pingroup expression id  
            std::vector<int> MCLMasterGroups;  
            // holds pins' alias information
            std::vector<AliasGroupArray> AliasGroups;
            // holds lane usages information 
            LaneUsageArray LaneUsages; 
            // MasterCellList handle for markers
            int MarkerMCLHandle; 
            // Handle for the drive timing expression function
            static int DriveTimingCBHandle;

            // Will allocate and build the expression as needed
            int GetSlicePinExprId();
            // disallow default & copy constructors
            WFCompilerSlice ();
            WFCompilerSlice (const WFCompilerSlice &);
            WFCompilerSlice &operator= (const WFCompilerSlice &);
    
        public:
            WFCompilerSlice (LTXC::HSI::WFCompiler &parent, const UTLDigitalSlice &slice);
            virtual ~WFCompilerSlice ();

            UTLWFCompilerSupport GetGenericWFCompiler() const;
            const int GetDomainID() const;
            const int GetDataRatio() const;
            UTL::StringS GetDomainName() const;
            const UTLDigitalSlice & GetSlice() const;
            const PinML & GetSlicePinML() const;
            bool IsValidPin(const int pin) const;
            int GetNumAliasGroups(int pin) const;
            const AliasGroup * GetAliasGroup(int pin, int index) const;
            int GetNumWFCGroups() const;
            const WFCGroupData * GetWFCGroup(int index) const;
            const LaneUsageArray &GetLaneUsage() const;
            bool ResyncPeriods();
            bool ResolvePeriods();
            bool ResolveHighSpeed();
            bool ResyncAliasGroups();
            bool ResolveAliasGroups();
            bool CalcMasterPins();
            bool CalcMCLMasterPins();
            const UTL::Expression GetMCLMasterPinExpr(int pin) const;
            bool ResolveUsages();
            bool ResolveMarkers();
            bool BuildPeriodMCL();
            bool BuildMarkerMCL();
            int GetMarkerMCLHandle();
            bool ResourceReport(UTLWFCompilerSupport &wfc_support, int pgid);
            bool TimingValidate(UTLWFCompilerSupport &wfc_support);
            bool DebugDump (UTLWFCompilerSupport &wfc_support, FILE *fout, int indent) const;

            void SetupWFCompilerSlice(const UTLWFCompilerSupport &wfc_support);
        };
        // digital slice array
        typedef std::vector<WFCompilerSlice *> WFCompilerSliceArray;

        // ---------------------------------------------------------------------------
        // Class : WFCompiler
        // Notes : WaveformCompiler class for the HSI instrument
        // ---------------------------------------------------------------------------
        class WFCompiler {

        public:
            WFCompiler (int wfc_id);
            ~WFCompiler ();

            // ---------------------------------------------------------------------------
            // WFCompiler::GetWFCId returns the wfcompiler id
            // ---------------------------------------------------------------------------
            int GetWFCId () const;
            // ---------------------------------------------------------------------------
            // WFCompiler::GetGenericWFCompiler returns the generic wfcompiler 
            // ---------------------------------------------------------------------------

            UTLWFCompilerSupport GetGenericWFCompiler() const;

            // ---------------------------------------------------------------------------
            // WFCompiler::GetWFCompilerSlice returns the wfcompiler for the slice
            // ---------------------------------------------------------------------------
            const WFCompilerSlice * GetWFCompilerSlice(const UTLDigitalSlice &slice) const;

            // ---------------------------------------------------------------------------
            // WFCompiler::ProcessEvent passes events from UTL_WFCompiler for various 
            // stages and tasks to the physical driver
            // ---------------------------------------------------------------------------
            bool ProcessEvent (const UTL_WFC_EXEC_EVENTS &event, int data1 = 0, intptr_t data2 = 0);

            const LowSpeedAttr *GetPinLSAttr(int pin) const;

            // internal services
            int GetPeriodMCLHandle();
            // return the period value given a digital slice; used by the debug tools
            double GetPeriodValue(const UTLDigitalSlice &slice) const;
            // return a Resource with all the WFCompiler pins
            const LTXC::Core::Resource &GetWFCRes() const;

            struct DrivePinStruct {
                PinML pins;
                DigitalDrvModeM1D drvModes;
            };

        private:
            WFCompiler (const WFCompiler &); // Copy constructor (not implemented)
            WFCompiler &operator = (const WFCompiler &); // Assignment operator (not implemented)

            // holds the object id
            int WFCId;
            // holds the valid hsi2x pin array
            std::vector<bool> WFCPins;
            // holds pinmode info
            PinModeArray PinModes;
            // holds pinmode 'Drive' pins and drive modes
            DrivePinStruct DrivePins;
            // holds PatternSetup digital slice info
            WFCompilerSliceArray Slices;
            // holds lookup from UTLDigitalSlice to index into Slices array
            std::map<UTLDigitalSlice, int> SliceLU;
            // MasterCellList handle for period
            int PeriodMCLHandle;
            // Resource repesenting WFCompiler pins
            LTXC::Core::Resource WFCRes;

            // ---------------------------------------------------------------------------
            // WFCompiler::SetupWFCompiler will obtain the PatternSetup digital slices 
            // and initialize internal compiler data structures. The method will return
            // true if no errors were detected; false otherwise
            // ---------------------------------------------------------------------------
            bool SetupWFCompiler ();

            // ---------------------------------------------------------------------------
            // WFCompiler::ValidateLowSpeed will obtain the PatternSetup pin model 
            // settings and validate them. The method will return true if no errors were 
            // detected; false otherwise
            // ---------------------------------------------------------------------------
            bool ValidateLowSpeed ();

            // ---------------------------------------------------------------------------
            // WFCompiler::ResolveLowSpeed will obtain the PatternSetup pin model 
            // settings and resolve them. The method will return true if no errors were 
            // detected; false otherwise
            // ---------------------------------------------------------------------------
            bool ResolveLowSpeed ();

            // ---------------------------------------------------------------------------
            // WFCompiler::ResolveHighSpeed will obtain and resolve information from
            // UTLWFCompilerSupport class for period & pin timing information, resolve
            // them and prepare for MCL generation
            // ---------------------------------------------------------------------------
            bool ResolveHighSpeed ();

            // ---------------------------------------------------------------------------
            // WFCompiler::LoadLowSpeed will obtain the PatternSetup pin mode
            // settings and load them to hardware. The method will return true if 
            // no errors were detected; false otherwise
            // ---------------------------------------------------------------------------
            bool LoadLowSpeed ();

            // ---------------------------------------------------------------------------
            // WFCompiler::ExecPrep notifies Resource Allocator to prepare for executions
            // The first PatternSetup will kick off the process for the Pattern Namespace
            // and ResourceAllocator::ExecPrep() will not react on subsequent calls.
            // ---------------------------------------------------------------------------
            bool ExecPrep ();

            // ---------------------------------------------------------------------------
            // WFCompiler::BuildPeriodMCL walk the slices and have them generate their
            // Period MasterCellList content. 
            // ---------------------------------------------------------------------------
            bool BuildPeriodMCL ();

            // ---------------------------------------------------------------------------
            // WFCompiler::BuildMarkerMCL walk the slices and have them generate their
            // Marker MasterCellList content.
            // ---------------------------------------------------------------------------
            bool BuildMarkerMCL ();

            // ---------------------------------------------------------------------------
            // WFCompiler::Execute will obtain the PatternSetup pins' resolved 
            // timesets/formats and load them to hardware. The method will return true if 
            // no errors were detected; false otherwise
            // ---------------------------------------------------------------------------
            bool Execute ();

            // ---------------------------------------------------------------------------
            // WFCompiler::Execute will obtain the PatternSetup pins' resolved 
            // timesets/formats and print them to DataViewer. The method will return true 
            // if no errors were detected; false otherwise
            // ---------------------------------------------------------------------------
            bool ResourceReport (int pgid);

            // ---------------------------------------------------------------------------
            // WFCompiler::Execute will obtain the PatternSetup pins' resolved 
            // timesets/formats and validate them agains timing volations.  The method 
            // will return true if no errors were detected; false otherwise
            // ---------------------------------------------------------------------------
            bool TimingValidate ();

            // ---------------------------------------------------------------------------
            // WFCompiler::DebugDump will obtain the PatternSetup pins' resolved 
            // information and prints out to DataViewer
            // ---------------------------------------------------------------------------
            bool DebugDump (FILE *fout, int indent) const;

            // private routines
            bool IsValidPin(const int pin) const; // returns true for valid mp wfc pins - false otherwise
            void ClearPinModeInfo(); // clears all resolved pinmode information
        };

        // wfcompiler array
        typedef std::vector< WFCompiler *> WFCompilerArray;

        // ---------------------------------------------------------------------------
        // Class : WFCompilerManager
        // Notes : This class provides the lookup to WFCompiler class given the 
        //         PatternSetup object id
        // ---------------------------------------------------------------------------
        class WFCompilerManager {

        public:

            WFCompilerManager ();
            ~WFCompilerManager ();

            // ---------------------------------------------------------------------------
            // Returns pointer to the static WFCompilerManager
            // ---------------------------------------------------------------------------
            static WFCompilerManager* Instance();

            // ---------------------------------------------------------------------------
            // WFCompilerManager::Config setup the assigned HwTypeId in the compiler
            // manager.  This would also generate the translation tables for HSI instrument
            // ---------------------------------------------------------------------------
            void Config (unsigned int hwType);

            // ---------------------------------------------------------------------------
            // WFCompilerManager::GetActiveWFCompiler returns pointer to current
            // WFCompiler object in context
            // ---------------------------------------------------------------------------
            WFCompiler* GetActiveWFCompiler ();

            // ---------------------------------------------------------------------------
            // WFCompilerManager::GetWFCompiler returns pointer to WFCompiler object
            // given a UTL WFCompiler Id
            // ---------------------------------------------------------------------------
            WFCompiler* GetWFCompiler (unsigned int wfc_id, bool create = true);

            // ---------------------------------------------------------------------------
            // WFCompilerManager::RemoveWFCompiler remove the given WFCompiler
            // ---------------------------------------------------------------------------
            void RemoveWFCompiler (unsigned int wfc_id);

            // ---------------------------------------------------------------------------
            // WFCompilerManager::ProcessEvent passes events from UTL_WFCompiler for
            // various stages and task to the physical driver
            // ---------------------------------------------------------------------------
            void ProcessEvent (unsigned int trId, const UTL_WFC_EXEC_EVENTS &event, int data1 = 0, intptr_t data2 = 0);

            // ---------------------------------------------------------------------------
            // WFCompilerManager::GenTranslationTables generates the translation tables
            // containing all possible event combinations that the HSI instrument supports.
            // ---------------------------------------------------------------------------
            void GenTranslationTables ();

            // ---------------------------------------------------------------------------
            // WFCompilerManager::GetTranslationTable returns a Translation Table
            // ---------------------------------------------------------------------------
            const UTL_WaveformLib* GetTranslationTable (UTL_TableWFType type) const;

            // ---------------------------------------------------------------------------
            // WFCompilerManager::GetHWType returns a hardware type for HSI
            // ---------------------------------------------------------------------------
            int GetHWType () const;

            // ---------------------------------------------------------------------------
            // WFCompilerManager::DumpTranslationTable() outputs the contents of the 
            // translation tables (used for debug purposes).
            // ---------------------------------------------------------------------------
            void DumpTranslationTable(bool is_compare, FILE *fp, int indent);

            // ---------------------------------------------------------------------------
            // Reports any Instrument modes to the system software.  
            // ---------------------------------------------------------------------------
            static void ReportInstrumentModes(const std::vector<int> &hwtypes);

            // ---------------------------------------------------------------------------
            // Execution callback for executing timing on HSI
            // ---------------------------------------------------------------------------
            static void ExecHSITiming(int param, const PinML &pins, const UTL::FloatM &value);

            // ---------------------------------------------------------------------------
            // Stored State event handler
            // ---------------------------------------------------------------------------
            static bool ProcessSSEvent(int task, unsigned int ssid);

            // ---------------------------------------------------------------------------
            // Marker timing handler
            // ---------------------------------------------------------------------------
            static void ExecMarkerTiming  (const PinML &pins, const UTL::FloatM &value);

            // ---------------------------------------------------------------------------
            // Period handler
            // ---------------------------------------------------------------------------
            static void ExecPeriodTiming (const PinML &pins, const UTL::FloatM &value);

            // ---------------------------------------------------------------------------
            // Set Digital use model
            // ---------------------------------------------------------------------------
            static void SetDigitalUseModel  (const PinML &pins);


            // ---------------------------------------------------------------------------
            // Offset handler
            // ---------------------------------------------------------------------------
            static void ExecLatencyOffset(const PinML &pins,  const std::vector<unsigned int> &ivalues);
            static void ExecLatencyOffset(const PinML &pins,  const unsigned int &ivalue);
            static void ExecLatencyOffset(const PinML &pins,  const UTL::UnsignedM &value);

            // ---------------------------------------------------------------------------
            // Get Marker timing handler
            // ---------------------------------------------------------------------------
            static FloatM1D GetMarkerTiming  (const PinML &pins);

            // ---------------------------------------------------------------------------
            // external services
            // ---------------------------------------------------------------------------
            void UpdatePgidToSignalId();
            const std::vector<int> &GetPgidToSignalIdVector() const;
            static  UTL_PROPERTY_MANAGER *  GetSerdesPropertyManager();

       private:
            WFCompilerManager (const WFCompilerManager &); // Copy constructor (not implemented)
            WFCompilerManager &operator = (const WFCompilerManager &); // Assignment operator (not implemented)

            int                      HWType;
            LTXC::Core::Resource     EnableMask;// To track enabled resources
            Cosmos::BitMask          SyncedSites;// To track sites by SyncToActiveSite
            WFCompiler               * ActiveWFCompiler;
            WFCompilerArray          WFCompilers;
            TranslationTableArray    TranslationTables;
            // Stored state contents struct
            struct SSContents {
                int Param;
                PinML Pins;
                UTL::FloatM Value;
                SSContents(int param, const PinML &pins, const UTL::FloatM &value);
            };
            // Stored State containers
            static int CurrentSSId;// if >= 0 then we are currently recording StoredStates
            static std::vector<int> SSId2Index;// indexed by StoredState ID, contains local index
            static std::vector<int> SSIdStack;// Available localids that were deleted
            static std::vector<std::vector<SSContents> > SSContent;// Content for StoredStates
            // wfc pins
            std::vector <int> PgidToSignalIdVector;
            int SignalCount;
            std::vector <int> RemovedIds;
        };

    } // HSI namespace
} // LTXC namespace
