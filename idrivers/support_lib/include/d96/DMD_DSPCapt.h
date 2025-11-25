#ifndef DMD_DSP_CAPTURE_H
#define DMD_DSP_CAPTURE_H

// ***************************************************************************** 
// DMD_DSPCapt.h
// ***************************************************************************** 

#include <vector>
#include <map>
#include "PinSupport.h"
#include <CSCSV_DigiCaptureManager.h>
#include <string>


namespace NS_DMD_DSPCAPT
{

typedef std::map<int, LTXC::Cosmos::BitMask> VmcChMap; // Key = VMC#, contains channels/resources used
typedef std::map<int, VmcChMap> SiteVmcChMap;          // Key = site, contains VmcChMap for the site

class DMD_DSPCapt { 
 public:
    DMD_DSPCapt() {};    
    DMD_DSPCapt(const UTL::StringS &name, UTL::DigitalCaptureTypeS type, const UTL::PinML &pins, const UTL::StringS &captureRef, const UTL::UnsignedS &maxWords, const UTL::UnsignedS &wordSize, const UTL::WordOrientationS &orient);
    ~DMD_DSPCapt() {};    

    bool debugDump(FILE* fp, int indent) const;

    // get functions for private member variables
    SiteVmcChMap& getSiteVmcChMap() { return _siteVmcChMap; }
    bool isThereResourceConflict() { return _hasResourceConflict; }

 private:
    UTL::StringS _name;
    UTL::DigitalCaptureTypeS _type; // DIGITAL_CAPTURE_PARALLEL, DIGITAL_CAPTURE_SERIAL
    UTL::PinML _pins;
    UTL::StringS _captureRef;
    unsigned int _maxWordCount;
    unsigned int _wordSize;
    UTL::WordOrientationS _orientation; // WORD_MSB_FIRST, WORD_LSB_FIRST    
    bool _hasResourceConflict;
    SiteVmcChMap _siteVmcChMap;    // created for LoadedSites (for DIGITAL_CAPTURE_SERIAL only)    
};

typedef std::map<UTL::StringS, DMD_DSPCapt> DMD_DSPCaptMap; // Key = CaptureName contains DMD_DSPCapt objects
typedef std::map<csc::ResID , unsigned int*> DMD_DeserialMap; // Key = ResID(instrument in service layer) contains ptr to 8 channels that use 8 deserializers (unused deserializers will be populated by invlaid channel number 100)

class DMD_DSPCaptMgr {
 public:
    DMD_DSPCaptMgr() {};
    DMD_DSPCaptMgr(int namespaceID);
    ~DMD_DSPCaptMgr();

    static DMD_DSPCaptMgr * getInstance(int namespaceID); 

    // get NamespaceID
    unsigned int getNamespaceID() const { return _namespaceID; }

    // create a deserializer map. The map will be used for set up. Old one is cleared before new one is created
    bool createMapDESNumber(int domainId);

    // return deserializer map
    DMD_DeserialMap getDESMapSignal() const { return _mapDESSignal; }

    // get the resID, channel number, and number of deserializer if use, for this site, this single capture pin
    unsigned int getDESNumber(const UTL::PinML& pin, const unsigned long siteNum, int hwType, csc::ResID& resID, csc::Channel& signalChannel, csc::UINT32& desNumInUse);

    // clear deserializer map
    void  clearDESMapSignal();

    bool debugDump(FILE* fp, int indent) const;

    // For all DspCaptureRef pins in all patterns in the burst, register those pins with the InstrumentManager
    // so they can be excluded when determining the burst pass/fail status
    void registerDspCapturePins();

    // delete capture
    void  clearDSPCapture(const UTL::StringS& name);

    // delete All captures
    void  clearAllDSPCaptures();

    // find capture
    DMD_DSPCapt * findDSPCapture(const UTL::StringS & name);

    DMD_DSPCapt * addDSPCapture(const UTL::StringS& name, UTL::DigitalCaptureTypeS type, const UTL::PinML &pins, const UTL::StringS &captureRef, const UTL::UnsignedS &maxWords, const UTL::UnsignedS &wordSize, const UTL::WordOrientationS &orient);

    static unsigned int INVALID_CHANNEL_NUM;

 private:
    // used by for serial capture for deserializer allocation
    DMD_DeserialMap _mapDESSignal;

    DMD_DSPCaptMap _dspCapts;

    int _namespaceID;
};
} // namespace
#endif // DMD_DSP_CAPTURE_H

