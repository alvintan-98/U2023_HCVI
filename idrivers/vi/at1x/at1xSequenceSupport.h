#pragma once
/****************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/

#include <string>
#include <map>
#include "at1xHelper.h"
                           
namespace LTXC {

//
// This class implements a manager for SLMS_SEQUENCE's.
//

// Single Sequence Command struct definition.  Containing class can access member data directly.
struct SingleSequenceCommand {
    // Default constructor (for use by vector)
    SingleSequenceCommand();
    // Constructor with all member initialization
    SingleSequenceCommand(unsigned int fv, unsigned int sint,unsigned int ssize, unsigned int hoff, unsigned int ilimit, bool oien, bool pden, bool dpol);

    // Method to dump the object
    void debugDump(FILE *fp, int indent) const;

    // Struct members
    unsigned int    _fv;         // force voltage value: already convert from double to int using corrected LSB
    unsigned int    _sint;       // sample interval: already convert from double to int using corrected LSB
    unsigned int    _ssize;      // sample size
    unsigned int    _hoff;       // hold off period: already convert from double to int using corrected LSB
    unsigned int    _iLimit;     // absolute current limit: already convert from double to int using corrected LSB
    bool            _oi_en;      // over current enable
    bool            _pd_en;      // peak current detect
    bool            _dpol;       // DAC power rail polarity
};

class AT1xSLMSSequence {
public:
    AT1xSLMSSequence(const StringS &sequenceName);
    ~AT1xSLMSSequence(); 

    void initialize(int numWavelets);
    void addCommand(int index, unsigned int fv, unsigned int sint, unsigned int ssize,
                    unsigned int hoff, unsigned int ilimit, bool oien, bool pden, bool dpol);

    // load table into pattern DRAM memory (build memory image and load)
    bool loadCommandsToHardware(const  utl_IPinML& pins);  // BD_CMD_MEM, BD_CMD_MEM_P

    // dump member data
    void debugDump(FILE *fp, int indent) const;
    void setMeasureSamplesCount(unsigned int numSamples);
    void setLastForceV(double value);
    void setFirstWaveletRail(const VI_RAILS_MODE rail);
    void setValidateRailCheck(bool needRailValidate);
    
    const char *getSequenceName() const;
    unsigned int getMeasureSamplesCount() const;    
    int getNumberOfCommands() const;
    unsigned int getStartAddr() const;
    unsigned int getStopAddr() const;
    double getLastForceV() const;
    VI_RAILS_MODE getFirstWaveletRail() const;
    bool getValidateRailCheck() const;
    const LTXC::Cosmos::BitMask& getSequenceLoadedSites() const;

private:
    // no copies or assignments
    AT1xSLMSSequence(const AT1xSLMSSequence&);                  // copy constructor
    AT1xSLMSSequence& operator=(const AT1xSLMSSequence&);       // assignment operator
    std::vector <SingleSequenceCommand>      _sequenceCommands;

    const std::string                        _sequenceName;
    unsigned int                             _measureSamplesCount;
    VI_RAILS_MODE                            _firstWaveletRail;
    bool                                     _needValidateRail;
    int                                      _sequenceCommandMemId;          // assigned by AT1xAllocator
    unsigned int                             _sequenceCommandStartLoadAddr;  // load address in AT1x command sequence memory
    unsigned int                             _sequenceCommandStopLoadAddr;
    double                                   _lastForceV;                    // last wavelet forceV of sequence
    LTXC::Cosmos::BitMask                    _sequenceCommandloadedSites;    // loaded sites of command sequence memory by loadCommandsToHardware() and validated as part of VI.StartSequence()
};

class AT1xSLMSSequenceMgr {
public:
    ~AT1xSLMSSequenceMgr ();

    // returns singleton instance
    static AT1xSLMSSequenceMgr *getInstance ();

    // start the sequence with this name 
    bool startSequence (const UTL_VI_SLMS_SEQUENCE *slmsSeq, const utl_IPinML& iPins);

    // stop the sequence(s) with this set of pins.
    void stopSequence (const utl_IPinML& iPins);

    // remove the sequence with this name.
    void deleteSequence(const StringS &sequenceName);

    // end the Sequence definition. Do the validation of various wavelets added to it and prepare for hardware load / execution.
    bool endSequence (const UTL_VI_SLMS_SEQUENCE *slmsSeq, const utl_IPinML& iPins);

    // find the SLMS_SEQUENCE with this name, if any
    AT1xSLMSSequence *findSequence (const StringS &sequenceName) const;

    // returns flag indicating whether to load sequence commands single-thread or multi-thread
    static bool getSingleThreadSequenceCmdLoad();
    static void setSingleThreadSequenceCmdLoad(bool singleThread);

    // dump member data
    void debugDump(FILE *fp, int indent) const;
private:
    // singleton
    AT1xSLMSSequenceMgr ();

    // no copies allowed
    AT1xSLMSSequenceMgr (const AT1xSLMSSequenceMgr &other);
    AT1xSLMSSequenceMgr &operator= (const AT1xSLMSSequenceMgr &other);

    typedef std::map<std::string, AT1xSLMSSequence*> AT1xSLMSSequenceMap;
    AT1xSLMSSequenceMap _sequences;
    static AT1xSLMSSequenceMgr *_instance;
    static bool _singleThreadSequenceCmdLoad;
};

} // namespace


