#pragma once
/*************************************************************************\
* (c) Copyright 2023 Cohu Inc.                                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// Supports coverage testing of cal factors to ensure verifies are thorough.

// Overview:
//
// In the code which you want to verify coverage, instantiate a
// CalFactorCoverage object.
// Since it is templatized, you may want a typedef like:
// typedef CFCoverage::CalFactorCoverage<FOO::FOO_CAL_OBJECT> FOOCoverage;
// 
// Creating the object walks through the calfile and builds a tree
// of cal factor bit vectors which are marked as 1 (not covered.)
// 
// As the code which is verifying the cal factors are correct executes,
// call markCurrentState(), which clears bits in the coverage tree.
//
// At the end of the Verify code, call dumpStates() to write the
// coverage bit vector data to a file.  The fewer set bits the better.
// (A line with a frequency with nothing after it has complete coverage;
//  a number like 0 is the index into the cal data array for the cal
//  factor which was not covered.)
//
// Implementation:
// 
// The CalFactorCoverage class is passed a pointer to the driver
// cal object at construction.  The driver cal object knows what the
// different cal data types are and can, in theory, figure out which
// cal factors were used to generate the current state.  The
// driver also knows how to format the cal data types for the
// dump function.
//
// To avoid unresolved symbol errors related to the templatized
// CalFactorCoverage class, #include "dev/UTLCalFactorCoverageInstantiate.h"
// into the instrument cal object cpp file and #define the macro
// specified in that file to the driver cal object class.
//
// In order for the CalFactorCoverage class to talk to the driver
// cal object, the driver object inherits from the CalFactorCoverable
// class and implements its pure virtual methods.
//
// The CoverageTables class implements the tree of bit vectors which
// mirrors the calfile.  The UTLRFUserCal object does not expose
// enough information for the higher level classes to do this
// themselves so a method buildCoverage() has been added to it.
// buildCoverage() builds the entire tree of cal factors even though
// the constructor for CalFactorCoverage has pin and instrument
// information.  That info could be used to prune the tree if it turns
// out this code is used heavily enough to warrant the optimization.
// For now, pruning is done with dumpStates() to keep output files
// relevant and relatively manageable in size.


#include "PinVars.h"                    // PinML
#include "UnisonRFCommon.h"             // RFSetupModeS1D
#include "dev/UTLRFCalObject.h"         // RFFactorTypeS
#include "cosmlib/bitmask/BitMask.h"    // BitMask
#include <iomanip>                      // std::setprecision()

#ifndef STRINGIFY
// STRINGIFY() wraps the value of its argument (a macro) in "".  e.g. STRINGIFY(__LINE__) --> "19"
#define STRINGIFY(sss) STRINGIFY1(sss)
#define STRINGIFY1(sss) #sss
#endif

namespace UTL {
class UTL_CAL_OBJECT;

namespace CFCoverage {
template <class TTT> class CalFactorCoverage;

// driver cal object inherits this, implements functions with knowledge of cal data formats and relationship to current HW state
template <class TTT>
class CalFactorCoverable {
  public:
    // Call startCacheingCoverageState() once to tell cal object to record the calfactor keys it retrieves.
    virtual void startCacheingCoverageState(void) = 0;
    virtual void stopCacheingCoverageState(void) = 0;
    // Call CalFactorCoverage::markCurrentState() once for each cal factor covered by current HW state
    virtual void markCurrentState(UTL::PinML pins, UTL::RFSetupModeS1D instr, CalFactorCoverage<TTT>* coverage) = 0;
    // Call CalFactorCoverage::dumpStates() at the end of the test
    virtual void dumpStates(UTL::PinML pins, UTL::RFSetupModeS1D instr, const char* fileNamePrefix, CalFactorCoverage<TTT>* coverage) = 0;
};

// Build a tree with its root at CoverageTables and its leaves at FreqMask

struct FreqMask {
    FreqMask(double freq, const LTXC::Cosmos::BitMask& mask) : _freq(freq), _mask(mask) {}
    bool operator<(const FreqMask &b) const { return this->_freq < b._freq; }
    bool operator<(double freq) const { return this->_freq < freq; }
    void mark(LTXC::Cosmos::BitMask mask) { _mask -= mask; }
    double freq() const { return _freq; }
    unsigned countFactors(void) const;
    friend std::ostream &operator<<(std::ostream &stm, const FreqMask& self);
  private:
    double                _freq;
    LTXC::Cosmos::BitMask _mask;
};


struct KeyFreqs {
    KeyFreqs(unsigned long long key) : _key(key) {}
    bool operator<(const KeyFreqs&b) const { return this->_key < b._key; }
    bool operator<(unsigned long long key) const { return this->_key < key; }
    std::vector<FreqMask>::iterator find(double freq);
    std::vector<FreqMask>::iterator insert(double freq, const LTXC::Cosmos::BitMask& mask);
    void mark(double freq, LTXC::Cosmos::BitMask mask);
    unsigned long long key() const { return _key; };
    unsigned countFactors(void) const;
    unsigned countStartingFactors(void) { return _startingNumFactors = countFactors(); }
    unsigned& startingNumFactors(void) { return _startingNumFactors; }

    friend std::ostream &operator<<(std::ostream &stm, const KeyFreqs& self);
  private:
    unsigned long long _key;
    unsigned           _startingNumFactors = ~0;
    std::vector<FreqMask> _freqMask; // index for Frequency
};


struct CalFactKeys {
    // Default ctor --> empty vector
    void resize(size_t newSize, unsigned long long key);
    std::vector<KeyFreqs>::iterator find(unsigned long long key);
    std::vector<FreqMask>::iterator insert(unsigned long long key, double freq, const LTXC::Cosmos::BitMask& mask);
    void mark(unsigned long long key, double freq, LTXC::Cosmos::BitMask mask);
    void dumpStates(int chan, const char* header, std::ostream &stm);
    bool& selected(void) { return _selected; }
    unsigned countFactors(void);
    unsigned countStartingFactors(void);
    unsigned& startingNumFactors(void) { return _startingNumFactors; }

  private:
//    RFMUX_CAL_FACTOR     _factorType;
    unsigned    _startingNumFactors = ~0;
    bool        _selected = false;
    std::vector<KeyFreqs> _keyFreqs; // index for Key
};


struct CoverageTables {
    CoverageTables(int numFactors);

    // factorType can be RFFactorTypeS
    std::vector<FreqMask>::iterator insert(int factorType, unsigned long long key, double freq, const LTXC::Cosmos::BitMask& mask);
    void mark(int factorType, unsigned long long key, double freq, const LTXC::Cosmos::BitMask& mask);
    // Caller (instrument specific) knows names of cal factors which are printed as "header"
    void dumpStates(int factorType, const char* header, int chan, std::ostream &stm);
    // Compute overall coverage
    void clearOverallCoverage(void);
    void dumpOverallCoverage(std::ostream& stm);
    void countStartingFactors(void);

  private:
    std::vector<CalFactKeys> _table; // index by RFMUX_CAL_FACTOR
};


// Instantiate this in Verify to ensure the Verify is covering all of the cal factors.
// Creating this object is expensive because it goes through all the keys in the calfile.
// It is assumed that there is only one of these objects at a time.  (Otherwise
// the first one to be destroyed will shut off cacheing in the driver.)
template <class TTT>
class CalFactorCoverage {
  public:
    // Constructor: Builds table of cal factors for coverage analysis.
    CalFactorCoverage(TTT* calObject) : _calObject(calObject), _tables(nullptr) {
        UTL::UTL_CAL_OBJECT *utlCalObj = (UTL::UTL_CAL_OBJECT*)calObject;
        utlCalObj->buildCoverage(_tables);
        _tables->countStartingFactors();
        calObject->startCacheingCoverageState();
    }
    ~CalFactorCoverage() {
        _calObject->stopCacheingCoverageState();
        UTL::UTL_CAL_OBJECT *utlCalObj = (UTL::UTL_CAL_OBJECT*)_calObject;
        utlCalObj->deleteCoverage(_tables);
    }
    // Call this after starting a capture which results in an instrument being tested
    // (tested means datalogged against meaningful pass/fail limits)
    void markCurrentState(UTL::PinML pins, UTL::RFSetupModeS1D instr)
    { ((CalFactorCoverable<TTT>*)_calObject)->markCurrentState(pins, instr, this); }
    // Call this at the end of the Verify to see results
    void dumpStates(UTL::PinML pins, UTL::RFSetupModeS1D instr, const char* fileNamePrefix)
    { ((CalFactorCoverable<TTT>*)_calObject)->dumpStates(pins, instr, fileNamePrefix, this); }

    // Called from Instrument Cal Object CalFactorCoverable dumpStates()
    void dumpStates(int factorType, const char* header, int chan, std::ostream &stm)
    { _tables->dumpStates(factorType, header, chan, stm); }
    // Callback from instrument driver which works in terms of familiar parameters
    void markState(const UTL::RFFactorTypeS FactorType,
                   const int Key1, const int Key2, const int Key3, const int Key4,
                   const int Key5, const int Key6, const int Key7, const int Key8,
                   const double Frequency, const LTXC::Cosmos::BitMask& mask) {
        CAL_KEY key(FactorType, Key1, Key2, Key3, Key4, Key5, Key6, Key7, Key8, Frequency);
        markState(key, mask);
    }
    void markState(const UTL::CAL_KEY& key, const LTXC::Cosmos::BitMask& mask)
    { _tables->mark(key.Factor(), key.Key(), key.Frequency(), mask); }
    // Callback from instrument driver to report overall cal factor coverage
    void clearOverallCoverage(void) { _tables->clearOverallCoverage(); }
    void dumpOverallCoverage(std::ostream& stm) { _tables->dumpOverallCoverage(stm); }

  private:
    TTT*                _calObject;
    CoverageTables*     _tables;
};


}; // namespace CFCoverage
}; // namespace UTL
