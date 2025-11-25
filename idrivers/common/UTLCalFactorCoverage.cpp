/*************************************************************************\
* (c) Copyright 2023 Cohu Inc.                                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "dev/UTLCalFactorCoverage.h"

namespace UTL {
namespace CFCoverage {


unsigned FreqMask::countFactors(void) const
{
    return _mask.numBits();
}


std::ostream &operator<<(std::ostream &stm, const FreqMask& self)
{
    stm << std::fixed << std::setw(5) << std::setprecision(0) << self._freq*1e-6 << ' ' << self._mask;
    return stm;
}


std::vector<FreqMask>::iterator KeyFreqs::find(double freq)
{
    return std::lower_bound(_freqMask.begin(), _freqMask.end(), freq);
}


std::vector<FreqMask>::iterator KeyFreqs::insert(double freq, const LTXC::Cosmos::BitMask& mask)
{
    std::vector<FreqMask>::iterator iii(find(freq));
    // Comparing double precision (freq) with another double precision (freq) - could there be lsb errors?
    // No - the calfile frequencies are all multiples of 1MHz.
    if (iii == _freqMask.end() || iii->freq() != freq)
        iii = _freqMask.emplace(iii, freq, mask);
    else
        // The calfile should only have one entry per key/frequency pair --> this probably indicates a bug
        std::cout << __FILE__ " " STRINGIFY(__LINE__) ": Double insert of key 0x" << std::hex << _key << std::dec << " " << std::fixed << std::setprecision(6) << freq*1e-6 << "MHz\n";
    return iii;
}


void KeyFreqs::mark(double freq, LTXC::Cosmos::BitMask mask)
{
    std::vector<FreqMask>::iterator iii(find(freq));
    if (iii != _freqMask.end() && iii->freq() == freq)
        // Normal case: Verify freqs same as cal freqs
        iii->mark(mask);
    else {
        // Assume driver interpolated or extrapolated
        if (_freqMask.size() < 2)
            std::cout << __FILE__ " " STRINGIFY(__LINE__) ": Trying to mark key 0x" << std::hex << _key << std::dec << " " << std::fixed << std::setprecision(6) << freq*1e-6 << "MHz but corresponding cal points are missing (size " << _freqMask.size() << ")\n";
        else {
            if (iii == _freqMask.end())
                --iii;
            else if (iii == _freqMask.begin())
                ++iii;
            std::vector<FreqMask>::iterator jjj(iii);
            --jjj;
            // The scale factor for interpolation could be very heavily biased toward one end
            // --> don't just mark both as covered.
            double scaleFactor = (freq - jjj->freq()) / (iii->freq() - jjj->freq());
            if (scaleFactor >= 0.4)
                iii->mark(mask);
            if (scaleFactor <= 0.6)
                jjj->mark(mask);
        }
    }
}


unsigned KeyFreqs::countFactors(void) const
{
    unsigned count(0);
    for (const FreqMask& fm : _freqMask)
        count += fm.countFactors();
    return count;
}


void CalFactKeys::resize(size_t newSize, unsigned long long key)
{
    _keyFreqs.resize(newSize, key);
}


std::vector<KeyFreqs>::iterator CalFactKeys::find(unsigned long long key)
{
    return std::lower_bound(_keyFreqs.begin(), _keyFreqs.end(), key);
}


std::vector<FreqMask>::iterator CalFactKeys::insert(unsigned long long key, double freq, const LTXC::Cosmos::BitMask& mask)
{
    std::vector<KeyFreqs>::iterator iii(find(key));
    if (iii == _keyFreqs.end() || iii->key() != key)
        iii = _keyFreqs.emplace(iii, key);
    return iii->insert(freq, mask);
}


void CalFactKeys::mark(unsigned long long key, double freq, LTXC::Cosmos::BitMask mask)
{
    std::vector<KeyFreqs>::iterator iii(find(key));
    if (iii != _keyFreqs.end() && iii->key() == key)
        iii->mark(freq, mask);
}


void CalFactKeys::dumpStates(int chan, const char* header, std::ostream &stm)
{
    for (KeyFreqs &kf : _keyFreqs) {
        // Channel number is always in key1
        int ccc = kf.key() >> (64-8);
        if (ccc == chan) {
            unsigned count(kf.countFactors());
            unsigned starting(kf.startingNumFactors());
            double coverage((starting - count)*100.0/starting);
            stm << header << "  Coverage " << std::fixed << std::setprecision(0)
                << coverage << "%\n"
                << kf;
        }
    }
    _selected = true;
}


unsigned CalFactKeys::countFactors(void)
{
    unsigned count(0);
    for (const KeyFreqs& kf : _keyFreqs)
        count += kf.countFactors();
    return count;
}

unsigned CalFactKeys::countStartingFactors(void)
{
    unsigned count(0);
    for (KeyFreqs& kf : _keyFreqs)
        count += kf.countStartingFactors();
    _startingNumFactors = count;
    return count;
}


CoverageTables::CoverageTables(int numFactors) :
    _table(numFactors)
{
}


std::ostream &operator<<(std::ostream &stm, const KeyFreqs& self)
{
    stm << "    ";
    for (short i = 0; i < 8; i++)
        stm << (self._key >> (56-i*8) & 0xFFLL) << ":";
    stm << "\n";
    for (const FreqMask& fm : self._freqMask)
        stm << "        " << fm << "\n";
    return stm;
}


// factorType can be RFFactorTypeS
std::vector<FreqMask>::iterator CoverageTables::insert(int factorType, unsigned long long key, double freq, const LTXC::Cosmos::BitMask& mask)
{
    return _table[factorType].insert(key, freq, mask);
}


void CoverageTables::mark(int factorType, unsigned long long key, double freq, const LTXC::Cosmos::BitMask& mask)
{
    _table[factorType].mark(key, freq, mask);
}


// Caller (instrument specific) knows names of cal factors which are printed as "header"
void CoverageTables::dumpStates(int factorType, const char* header, int chan, std::ostream &stm)
{
    _table[factorType].dumpStates(chan, header, stm);
}


void CoverageTables::clearOverallCoverage(void)
{
    for (CalFactKeys& cfk : _table)
        cfk.selected() = false;
}


void CoverageTables::dumpOverallCoverage(std::ostream& stm)
{
    unsigned totalStarting = 0;
    unsigned totalLast = 0;
    for (CalFactKeys& cfk : _table)
        if (cfk.selected()) {
            totalStarting += cfk.startingNumFactors();
            totalLast     += cfk.countFactors();
        }
    double pctComplete = (totalStarting - totalLast) * 100.0 / totalStarting;
    stm << "Overall Coverage " << std::fixed << std::setprecision(0) << pctComplete << "%\n";
}


void CoverageTables::countStartingFactors(void)
{
    for (CalFactKeys& cfk : _table)
        cfk.countStartingFactors();
}


}; // namespace CFCoverage
}; // namespace UTL
