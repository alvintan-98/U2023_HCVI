#pragma once
/****************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
// This file defines the dataManager for the helios instrument driver.
//
//  This maintains SW knowledge of the Sequence/Waveform/Datasets definitions 
//   the user has created / defined for the Helios instrument(s).
//
//    MainObjects:
//      DataImage<Ptr> a managed object. The SW image of per-HwResource Data-image
//          This will be built when needed to be loaded to HW.  
//          Once built it stays in existence until the user deletesWaveform/SequenceMemory
//
//      UserData a base-class representing UserWaveform and UserSequence.
//          Contains the user Pins the object was define with.
//          References the HwStorage space when the object is loaded in HW memory.
//        UserWaveForm::UserData represents the UTL::Serdes Waveform for the Helios instrument.
//          Includes a copy of the user UnsignedM2D data.
//          Contains a SW DataImage of the UserWaveform data to be loaded to HW for execution.
//        UserSequence::UserData represents the UTL::Serdes Sequence for the Helios instrument.
//          Provides allocation to HW storage for execution.
//
//      DataManager, owns and manages the UserWaveform and UserSequence objects.
//
//  Hw management is provide my the runtimeHw manager, which has access to the
//   userDataElements managed here.  The runtimeHw manager maintains the HW info.

#include "helperMethods.h"

namespace LTXC {
    namespace Helios {

        //-----------------------------------------------------------------------------
        // Helios bitImage is stored in byte order, MSB  first shift order.
        //  Two styles of images are utilize.
        //  1. UserWaveform - sized to user given data, typically not byte / word aligned.
        //  2. StoredImage  - image expanded (by repeating data) to match HW load/execution requirments.
        class BitImage { 
			friend std::ostream &operator<<(std::ostream&, const BitImage&);
            class ByteArray { // Base data management element. Never changes once created.
                // Only deleted once all references are deleted.
                Cosmos::AtomicCounter _refCount;
                Cosmos::ConstArrayOfOctet _array;
                unsigned int _uid;
                unsigned int _validBits; // Number of bits that are valid.
                ~ByteArray(); // Only deletable by destroy method.
            public:
                void incRefCount() { _refCount.inc(); }
                void destroy()     { if (_refCount.dec()) delete this; }
                unsigned int getRefCount() const { return _refCount.get(); }

                ByteArray(Cosmos::ArrayOfOctet&, unsigned int validBits); 

                const Cosmos::ConstArrayOfOctet &data() const { return _array; }
                unsigned int                validBits() const { return _validBits; }
                unsigned int                   getUid() const { return _uid; }
                bool compare(const Cosmos::ConstArrayOfOctet&, unsigned int validBits) const; 

            private: // Disallow copies of any kind.
                ByteArray(const ByteArray&);
                ByteArray &operator=(const ByteArray&);
            };
            mutable Cosmos::ManagedObjectPointer<ByteArray> _arrPtr; // mutable for mergeIfSame.
        public:
            BitImage();
            ~BitImage();
            BitImage(const BitImage&);            // Share ownership of interal IntArray
            BitImage &operator=(const BitImage&); // Share ownership of interal IntArray
            BitImage(Cosmos::ArrayOfOctet&, unsigned int);    // Takes ownership of data if possible.
            void assign(Cosmos::ArrayOfOctet&, unsigned int); // Takes ownership of data if possible.

            static const BitImage &nullImage();

            bool operator!=(const BitImage &rhs) const { return !(*this == rhs); }
            bool operator==(const BitImage&) const; 
            bool operator<(const BitImage&) const;  // Allows usage in sets.
            bool compare(const Cosmos::ConstArrayOfOctet&, unsigned int validBits) const; 
            bool compareAndMergeIfSame(const BitImage&, bool doMerge) const;
            const Cosmos::ConstArrayOfOctet &get() const; // Empty if validBits == 0;
            unsigned int validBits() const;
            unsigned int getUid() const;
        };
        typedef Core::SitelessResourceMemory<BitImage> ImageLaneMem;

        //--------------------------------------------------------------------------
        class HwStorage { // Abstract reference for a Helios Hw loaded DataItem:  Prbs, BuiltIn, Pattern, Sequence
            Cosmos::AtomicCounter _refCount;
            Cosmos::PooledString _parName; // Who we belong to, for error/debug messages: Eg. "Seq:Xxx, DSet:Xxx"
            UIntLaneMem   _hwLaneIdMap;  // Value writen to pattern source register (per lane, Rx/Tx)
            unsigned int  _loadedRepeats;
            unsigned int  _lastHwUpdateCount;
        protected:
            virtual ~HwStorage(); // Only deletable by dispose method.
        public:
            HwStorage(unsigned int ldRpts, const Cosmos::PooledString&);

            void incRefCount() { _refCount.inc(); }
            void destroy()     { if (_refCount.dec()) delete this; }
            unsigned int getRefCount() const { return _refCount.get(); }

            virtual void initForStart(Core::HWContext&, bool tx) const;
            virtual bool  needsInvert(const Core::Resource&) const { return false; }
            virtual bool usesPrbsBuiltin(const Core::Resource&) const { return false; }
            virtual bool isBuiltin() const { return false; }

            const UIntLaneMem &getHwLaneIdMap() const { return _hwLaneIdMap; }
            const Cosmos::PooledString &getName() const { return _parName; }
            unsigned int    getLoadedRepeats() const { return _loadedRepeats; }
            virtual UIntLaneMem *accessHwLaneIdMap();

            // fast check for hwStorage update operations.
            unsigned int getLastHwUpdateCount() const { return _lastHwUpdateCount; }
            virtual void setLastHwUpdateCount(unsigned int val) { _lastHwUpdateCount = val; }

        private: // Disallow copies.
            HwStorage(const HwStorage&);
            HwStorage &operator=(const HwStorage&);
        };
        typedef Cosmos::ManagedObjectPointer<HwStorage> HwStoragePtr;

        class UserData;
        class DataImage;
        typedef Cosmos::ManagedObjectPointer<DataImage> DataImagePtr;
        typedef Cosmos::ManagedObjectVector<DataImage> ImageTable;

        class DataImage {
            Cosmos::AtomicCounter _refCount;
            unsigned int _symbolSize; // Symbol size.
            uint64_t     _numSymbols; // Num symbols in bitImage.
            unsigned int _refUid;   // Reference UniqueId of object this supports.
            unsigned int _refUpCnt; // Reference updateCount of object this supports.
            HwStoragePtr _hwStorage; // Reference to hwStorage for execution id's
            bool         _dirty;

        protected:
            void setImageReference(const UserData&, unsigned int symSize, unsigned int numSyms);
            void setHwStorage(HwStorage *h) { _hwStorage = h; }
            virtual ~DataImage(); // Only deletable by destroy method.

        public:
            DataImage();

            void incRefCount() { _refCount.inc(); }
            void destroy()     { if (_refCount.dec()) delete this; }
            unsigned int getRefCount() const { return _refCount.get(); }

            unsigned int getSymbolSize() const { return _symbolSize; }  // SymbolSize is same for all resources.
            uint64_t     getNumSymbols() const { return _numSymbols; }  // NumSymbols is same for all resources.
            bool         isDirty() const { return _dirty; }
            void         clearDirtyFlag() { _dirty = false; }
            virtual bool              isContinuous() const { return false; } // Continuos is same for all resources.
            virtual unsigned int getRequestRepeats() const { return 1; } // Request Repeats is same for all resources.
            virtual const ImageLaneMem &getImageLaneMap() const =0;
            virtual const ImageTable  &nestedImages() const;

            virtual bool validateImage(const UserData&) =0;
            virtual bool loadImage(Core::HWContext&, bool digitalData) =0;
            virtual bool isLoaded(Core::HWContext&) const =0;
            HwStorage *getHwStorage() const { return _hwStorage.get(); }

            virtual void printInfo(std::ostream&) =0;

            virtual void getSlotUsage(std::map<int, std::vector<int>>& patSlots) {}
            virtual void getPatternSlotsUsed(UTL::StringS patternName, const Core::Resource &lanes, const std::map<int, int>& rscToPgid, int largestPgid, std::map<int, std::vector<int>>& patSlots) {}

        private: // Disallow copies of any kind.
            DataImage(const DataImage&);
            DataImage &operator=(const DataImage&);
        };

        //---------------------------------------------------------------------
        //---------------------------------------------------------------------
        class UserData { // Abstract user Data item.
        protected:
            const unsigned int _uid;
            const std::string  _name;
            const utl_IPinML   _pins;
            unsigned int  _updateCnt;
            DataImagePtr _image; 
            bool _digitalData;
        public:
            UserData(const std::string&, const utl_IPinML&, bool digitalData);
            ~UserData();

            unsigned int        getUid() const { return _uid; }
            const std::string &getName() const { return _name; }
            const utl_IPinML  &getPins() const { return _pins; }
            unsigned int  getUpdateCnt() const { return _updateCnt; }
            DataImage    *getDataImage() const { return _image.get(); }
            bool         isDigitalData() const { return _digitalData; }

        private: // Disallow copies of any kind.
            UserData(const UserData&);
            UserData &operator=(const UserData&);
        };

        class UserWaveform : public UserData {
            bool _isDataset;
            UTL_SERDES_DATATYPE_ENUM _dataType;

        public:
            UserWaveform(const std::string&, const utl_IPinML&, bool ds, UTL_SERDES_DATATYPE_ENUM dataType, bool digital=false);
            virtual ~UserWaveform();

            UTL::UTL_SERDES_DATASET   *getDataset(bool reportErr = true) const;
            UTL::UTL_WAVEFORM *utlWaveform(bool reportErr = true) const;

            bool                      isDataset() const { return _isDataset; }
            UTL_SERDES_DATATYPE_ENUM getDataType() const { return _dataType; }
            void buildImage(unsigned int symSize, const UTL::SerdesWaveletControlSettingsStruct&);

        private: // Disallow copies of any kind.
            UserWaveform(const UserWaveform&);
            UserWaveform &operator=(const UserWaveform&);
        };
 
        class UserWaveformS1D : public UserWaveform {
            const UTL::UnsignedS1D _userData;
        public:
            UserWaveformS1D(const std::string&, const utl_IPinML&, bool ds, const UTL::UnsignedS1D&, bool digital = false);
            virtual ~UserWaveformS1D();

            const UTL::UnsignedS1D &getUserData() const { return _userData; }

        private: // Disallow copies of any kind.
            UserWaveformS1D(const UserWaveformS1D&);
            UserWaveformS1D &operator=(const UserWaveformS1D&);
        };

        class UserWaveformM1D : public UserWaveform {
            const UTL::UnsignedM1D _userData;
        public:
            UserWaveformM1D(const std::string&, const utl_IPinML&, bool ds, const UTL::UnsignedM1D&, bool digital = false);
            virtual ~UserWaveformM1D();

            const UTL::UnsignedM1D &getUserData() const { return _userData; }

        private: // Disallow copies of any kind.
            UserWaveformM1D(const UserWaveformM1D&);
            UserWaveformM1D &operator=(const UserWaveformM1D&);
        };

        class UserWaveformS2D : public UserWaveform {
            const UTL::UnsignedS2D _userData;
        public:
            UserWaveformS2D(const std::string&, const utl_IPinML&, bool ds, const UTL::UnsignedS2D&, bool digital = false);
            virtual ~UserWaveformS2D();

            const UTL::UnsignedS2D &getUserData() const { return _userData; }

        private: // Disallow copies of any kind.
            UserWaveformS2D(const UserWaveformS2D&);
            UserWaveformS2D &operator=(const UserWaveformS2D&);
        };


        class UserWaveformM2D : public UserWaveform {
            const UTL::UnsignedM2D _userData;
        public:
            UserWaveformM2D(const std::string&, const utl_IPinML&, bool ds, const UTL::UnsignedM2D&, bool digital = false);
            virtual ~UserWaveformM2D();

            const UTL::UnsignedM2D &getUserData() const { return _userData; }

        private: // Disallow copies of any kind.
            UserWaveformM2D(const UserWaveformM2D&);
            UserWaveformM2D &operator=(const UserWaveformM2D&);
        };


        typedef std::map<std::string, UserWaveform*> WaveformMap;

        typedef std::vector<UserWaveform*> WaveTable;
        class UserSequence : public UserData {
            WaveTable  _waveTable; // WaveTable of userdefined waveforms.
            bool _isBuilding;
        public:
            UserSequence(const std::string&, const utl_IPinML&, bool digital = false);
            ~UserSequence();

            bool                 isComplete() const { return !_isBuilding; }
            const WaveTable   &getWaveTable() const { return _waveTable; }

            UTL::UTL_SERDES_SEQUENCE *getSequence(bool reportErr = true) const;

            unsigned int getSymbolSize() const;
            unsigned int    getBitSize() const;
            unsigned int calcSyncDuration() const;

            // special interface used to add digital pattern data directly into a sequence
            void addPatternData(const StringS& patName, 
                                const utl_IPinML& pins,
                                const UTL::UnsignedM2D& digPinData, 
                                unsigned int loopCount,
                                int subPatIndex, 
                                bool firstInSeq,
                                bool lastEntry,
                                bool kapPat);
            

            void endDefinition();
            bool isLoaded(Core::HWContext&) const;
            HwStorage *getHwStorage() const;
            const std::map<int, int>& getRscNumToPgid() const { return _rescToPgid; }
            const std::map<int, Core::SitelessHwResource>& getPgidToResc() const { return _pgidToRsc; }
            int getLargestPgid() { return _largestPgid; }

        private: 
            int                _largestPgid;
            std::map<int, int> _rescToPgid;  // map from rescNum to pgid
            std::map<int, Core::SitelessHwResource> _pgidToRsc;

            // Disallow copies of any kind.
            UserSequence(const UserSequence&);
            UserSequence &operator=(const UserSequence&);
        };
        typedef std::map<std::string, UserSequence*> SequenceMap;

        //------------------------------
        // Helios singleton dataManager.
        class DataManager {
            mutable Cosmos::Mutex _mutex;
            WaveformMap   _userWaveforms;
            SequenceMap   _userSequences;
            bool          _containsDigital;

            DataManager(); // Singleton existence.
            ~DataManager();
        public:
            static DataManager &Reference(); // Get Singleton reference.
            Cosmos::Mutex &getMutex() const { return _mutex; } // Mutex shared with RuntimeManager.

            typedef enum { SRam, DRam, BuiltIn } HeliosMemType;
            UserWaveform *findWaveform(const UTL::StringS&) const;
            bool addWaveform(const UTL::StringS&, bool dset, HeliosMemType, const utl_IPinML&, const UTL::UnsignedS1D&, bool digital = false);
            bool addWaveform(const UTL::StringS&, bool dset, HeliosMemType, const utl_IPinML&, const UTL::UnsignedM1D&, bool digital = false);
            bool addWaveform(const UTL::StringS&, bool dset, HeliosMemType, const utl_IPinML&, const UTL::UnsignedS2D&, bool digital = false);
            bool addWaveform(const UTL::StringS&, bool dset, HeliosMemType, const utl_IPinML&, const UTL::UnsignedM2D&, bool digital = false);
            bool deleteWaveform(const UTL::StringS&, bool digitalWav = false);
            bool deleteAllWaveforms();

            UserSequence *findSequence (const UTL::StringS&) const;
            bool addSequence(const UTL::StringS&, const utl_IPinML&, bool digital = false);
            bool deleteSequence(const UTL::StringS&);
            bool deleteAllSequences();
            bool containsDigital()  { return _containsDigital; }

        private: // Disallow copies.
            DataManager(const DataManager&);
            DataManager &operator=(const DataManager&);
        };
        //--------------------------------------

        //---------------------------------------------------------------------
        // Specialized items:
        class WaveImage : public DataImage { // User data bit-stream image of a waveform
            const UserWaveform &_parent;
            ImageLaneMem _imageLaneMap; // Pattern image for HW load.
            unsigned int _numRepeats; // Num repeats from Instruction,
            ~WaveImage(); // Only deletable by baseclass destroy method.
        public:
            WaveImage(const UserWaveform&, unsigned int symSize, const UTL::SerdesWaveletControlSettingsStruct&);
            bool               isContinuous() const { return _numRepeats == 0; }
            unsigned int  getRequestRepeats() const { return isContinuous() ? 1 : _numRepeats; }
            const ImageLaneMem &getImageLaneMap() const { return _imageLaneMap; }
            const UserWaveform &getUserData() const { return _parent; }
            bool validateImage(const UserData &parSeq);
            bool loadImage(Core::HWContext&, bool) {return true; } // Loading handled by patternAllocator.
            bool isLoaded(Core::HWContext&) const;
            void printInfo(std::ostream&);

            void getSlotUsage(std::map<int, std::vector<int>>& patSlots);
            void getPatternSlotsUsed(UTL::StringS patternName, const Core::Resource &lanes, const std::map<int, int>& rscToPgid, int largestPgid, std::map<int, std::vector<int>>& patSlots);

        private: // Disallow copies of any kind.
            WaveImage(const WaveImage&);
            WaveImage &operator=(const WaveImage&);

            bool getBitImageSizeData(bool isDataset, unsigned int symSize, unsigned int& numSym, unsigned int& patSize, const UTL::SerdesWaveletControlSettingsStruct &cset);
            void copyDataToLaneRsrc(const Core::SitelessHwResource& pinRsc, const unsigned int *udat, unsigned imageBytes, unsigned int symSize, unsigned int numSym, unsigned int patSize);
            void printBuildBitImageTimes(const Cosmos::CpuTickTime& stim,  double extractTime, unsigned int numCounts, unsigned int symSize, unsigned int numSym);

            void buildBitImageS1D(const UserWaveformS1D &p, unsigned int symSize, const UTL::SerdesWaveletControlSettingsStruct &cset);
            void buildBitImageM1D(const UserWaveformM1D &p, unsigned int symSize, const UTL::SerdesWaveletControlSettingsStruct &cset);
            void buildBitImageS2D(const UserWaveformS2D &p, unsigned int symSize, const UTL::SerdesWaveletControlSettingsStruct &cset);
            void buildBitImageM2D(const UserWaveformM2D &p, unsigned int symSize, const UTL::SerdesWaveletControlSettingsStruct &cset);

        };

        class MergeImage : public DataImage { // Merge collection of user bit-streams. Never repeats, repeatCount =1.
            const UserSequence &_parent;
            ImageTable   _mergeTbl; // Individual images merged into 1.
            ImageLaneMem _imageLaneMap; // Expanded Pattern image for HW load.
            int _id; // Id 0 == last Image in sequence with neccesary padding.
            ~MergeImage(); // Only deletable by baseclass destroy method.
            void buildRsrcImage(const Core::SitelessHwResource&,Cosmos::ArrayOfOctet&,int,int);
        public:
            MergeImage(const UserSequence&, const ImageTable&, uint64_t numBits, int id);
            const int getId() const { return _id; }
            const ImageLaneMem  &getImageLaneMap() const { return _imageLaneMap; }
            bool isContinuous() const;
            bool validateImage(const UserData &parSeq);
            bool loadImage(Core::HWContext&, bool) {return true;} // Loading handled by patternAllocator.
            bool isLoaded(Core::HWContext&) const;
            void printInfo(std::ostream&);

            void getSlotUsage(std::map<int, std::vector<int>>& patSlots) {}
            void getPatternSlotsUsed(UTL::StringS patternName, const Core::Resource &lanes, const std::map<int, int>& rscToPgid, int largestPgid, std::map<int, std::vector<int>>& patSlots) {}

        private: // Disallow copies of any kind.
            MergeImage(const MergeImage&);
            MergeImage &operator=(const MergeImage&);
        };

        class SeqImage : public DataImage { 
            const UserSequence &_parent; // Parent with loadTable of patterns.
            ImageTable    _patTable;     // List patterns to execute in sequence.
            ImageLaneMem  _imageLaneMap; // Sequence table for hw.
            ~SeqImage(); // Only deletable by baseclass destroy method.
            void buildSeqImage(const Core::Resource&);
        public:
            SeqImage(const UserSequence&, const ImageTable&, uint64_t numBits);
            const ImageLaneMem &getImageLaneMap() const { return _imageLaneMap; }
            const ImageTable  &nestedImages() const { return _patTable; }
            const UserSequence &getUserData() const { return _parent; }
            bool validateImage(const UserData &parSeq);
            bool loadImage(Core::HWContext&, bool digitalData);
            bool isLoaded(Core::HWContext&) const;
            void printInfo(std::ostream&);
            void getSlotUsage(std::map<int, std::vector<int>>& patSlots) {}
            void getPatternSlotsUsed(UTL::StringS patternName, const Core::Resource &lanes, const std::map<int, int>& rscToPgid, int largestPgid, std::map<int, std::vector<int>>& patSlots);

        private: // Disallow copies of any kind.
            SeqImage(const SeqImage&);
            SeqImage &operator=(const SeqImage&);
        };
        //---------------------------------------------------------------------
    }
}
