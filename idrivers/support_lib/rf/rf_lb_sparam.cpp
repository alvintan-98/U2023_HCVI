//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf_sparam.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2018-04-12 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "rf_lb_sparam.h" // First include to assure can compile standalone.
#include <iostream>
#include <algorithm>

using RFS::SPValue;
using RFS::SPFrequency;
using RFS::SPFrequencies;
using RFS::SPPorts;
using RFS::SPData;
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace {
    class SelfIniter {
        CComplex      _emptyCplx;
        SPFrequencies _emptyList;
        SelfIniter(): _emptyCplx(0,0) {}
        ~SelfIniter() {}
    public:
        static SelfIniter &get() {
            static SelfIniter *self(new SelfIniter); // Compiler assures threadsafe one-time instantiation.
            return *self;
        }
        const SPFrequencies &emptyList() { return _emptyList; }
        const CComplex      &emptyCplx() { return _emptyCplx; }
    };
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SPValue
void SPValue::Set(int i, const CComplex& x)
{
    iterator p = find(i);
    if (p == end())
        p = insert(p, value_type(i, x));
    else
        p->second = x;
    if (p == end())
        std::cout << "RF Calibration Fixture: ERROR: Failed set value for index " << i << "." << std::endl;
}

const CComplex& SPValue::Get(int i) const
{
    const_iterator p = find(i);
    if (p != end()) 
        return p->second;

    std::cout << "RF Calibration Fixture: ERROR: Element not found for index " << i << "." << std::endl;
    return SelfIniter::get().emptyCplx();
}

SPValue SPValue::InterpolateCartesian(const SPValue& a, const SPValue& b, double coef)
{
    SPValue c;
    if (a.size() == b.size())
        for(auto itr(a.begin()), etr(a.end()); itr != etr; ++itr)
            c.Set(itr->first, CComplex::InterpolateCartesian(itr->second, b.find(itr->first)->second, coef));
    else
        std::cout << "RF Calibration Fixture: ERROR: Different sizes of S-parameter matrices." << std::endl;
    return c;
}

SPValue SPValue::InterpolatePolar(const SPValue& a, const SPValue& b, double f1, double f2, double freq)
{
    SPValue c;
    if (a.size() == b.size())
        for(auto itr(a.begin()), etr(a.end()); itr != etr; ++itr)
            c.Set(itr->first, CComplex::InterpolatePolar(itr->second, b.find(itr->first)->second, f1, f2, freq));
    else
        std::cout << "RF Calibration Fixture: ERROR: Different sizes of S-parameter matrices." << std::endl;
    return c;
}

SPValue& SPValue::ReversePorts()
{
    if (size() == 4) {
        iterator s11 = find(11), s12 = find(12), s21 = find(21), s22 = find(22);
        CComplex swap(s11->second);
        s11->second = s22->second;
        s22->second = swap;
        swap = s12->second;
        s12->second = s21->second;
        s21->second = swap;
    }
    else
        std::cout << "RF Calibration Fixture: ERROR: Cannot reverse nonreciprocal network." << std::endl;
    return *this;
}

SPValue& SPValue::operator = (const SPValue& rhs) 
{
    std::map<int, CComplex>::operator = (rhs);
    return *this; 
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SPFrequency class
SPFrequency&  SPFrequency::operator = (const SPFrequency& rhs)
{
    SPValue::operator = (rhs);
    _frequency = rhs._frequency;
    return *this;
}

namespace RFS {
    bool operator<(double freq, const SPFrequency& rhs) {
        return freq < rhs._frequency; 
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SPFrequencies class
namespace {
    // Copied from Legacy TestScape environment to remove dependency.
    template<class Tarr> inline
    void find_span_by_freq( const Tarr& arr, double freq, unsigned int &a, unsigned int &b ) {
        a = 0;	b = 0;
        if ( arr.size() < 1 ) return;

        b = arr.size() - 1;
        unsigned int c;

        if      ( arr[a].GetFreq() >= freq ) b = a;
        else if ( arr[b].GetFreq() <= freq ) a = b;
        else {
            while ( b - a > 1 ) {
                c = (a+b)/2;
                if      ( arr[c].GetFreq() > freq ) b = c;
                else if ( arr[c].GetFreq() < freq ) a = c;
                else {
                    a = b = c;
                    return;
                }
            }
        }
    }
}

const SPFrequencies &SPFrequencies::nullList()
{
    return SelfIniter::get().emptyList();
}

SPValue SPFrequencies::Get(double freq) const
{
    unsigned int a, b;
    find_span_by_freq(*this, freq, a, b);
    const SPFrequency& x1 = (*this)[a];
    const SPFrequency& x2 = (*this)[b];
    if (x1.GetFreq() == x2.GetFreq())
        return x1;
    else
        return SPValue::InterpolatePolar(x1, x2, x1.GetFreq(), x2.GetFreq(), freq);
}

void SPFrequencies::GetRange(double freq1, double freq2,
                             vector<SPFrequency>::const_iterator& spfit1,
                             vector<SPFrequency>::const_iterator& spfit2) const
{
    if (freq1 <= -1.0) { // Negative freq, grab full table.
        spfit1 = this->cbegin();
        spfit2 = this->cend();
        return;
    }
    spfit1   = std::lower_bound(this->cbegin(), this->cend(), freq1);
    auto uuu = std::upper_bound(spfit1,         this->cend(), freq2);
    // Expect uuu to be one *beyond* the last point (like end() is one beyond)
    spfit2 = uuu;  // Correct if freq2 is a cal point
    if (spfit1 != this->cend() && spfit1->GetFreq() > freq1 && spfit1 != this->cbegin())
        --spfit1;
    if (uuu != this->cend() && uuu != this->cbegin()) {
        --uuu;
        if (uuu->GetFreq() < freq2)
            ++spfit2;
    }
}

// Need to know how many frequencies there are to compute size of return value for generic driver.
int SPFrequencies::GetRangeNumPoints(double freq1, double freq2) const
{
    if (freq1 <= -1.0) // Negative freq, grab full table.
        return this->size();

    auto lll = std::lower_bound(this->cbegin(), this->cend(), freq1);
    auto uuu = std::upper_bound(lll,            this->cend(), freq2);
    int n = std::distance(lll, uuu);
    // If end points are not cal points then not getting what we need
    if (lll != this->cend() && lll->GetFreq() > freq1 && lll != this->cbegin())
        ++n;
    if (uuu != this->cend() && uuu != this->cbegin()) {
        --uuu;
        if (uuu->GetFreq() < freq2)
            ++n;
    }
    return n;
}

namespace RFS {
    std::ostream &operator<<(std::ostream &ost, const SPFrequencies& rhs) {
        if (rhs.empty()) ost<<"SPFreq[Empty]"<<std::endl;
        else {
            double minFreq(rhs[0].GetFreq());
            double maxFreq(minFreq);
            int tCode(rhs[0].size());
            for(int i(1); i < rhs.size(); ++i) {
                double freq(rhs[i].GetFreq());
                if (freq < minFreq) minFreq = freq;
                if (freq > maxFreq) maxFreq = freq;
                if (tCode != rhs[i].size()) tCode = -1;
            }
            ost<<"SPFreq["<<rhs.size()<<"]"<<minFreq<<":"<<maxFreq<<":"<<tCode<<" == ";
            if (tCode > 0) {
                auto itr(rhs[0].begin());
                ost<<itr->first<<":"<<itr->second.Re()<<"i"<<itr->second.Im();
            }
            else ost<<"Invalid";
            ost<<std::endl;
        }
        return ost;
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SPPorts class
SPPorts::SPPorts(const std::vector<int>& ports)
{
    insert(end(),ports.begin(),ports.end());
}

bool SPPorts::Find(int port1, int port2) const
{
    return (port2 != -1 ? Find(port1) && Find(port2) : std::find(cbegin(), cend(), port1) != cend());
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SPData class
void SPData::Add(const SPPorts& ports, const SPFrequencies& frequencies)
{
    iterator p = find(ports);
    if (p == end())
        p = insert(p, value_type(ports, frequencies));
    if (p == end())
        std::cout << "RF Calibration Fixture: ERROR: Failed to insert S parameter." << std::endl;
}

SPFrequencies SPData::Get(int port1, int port2, double f1, double f2) const
{
    SPFrequencies s2pfs;
    const_iterator i_ports;
    for (i_ports = begin() ; i_ports != end() && !i_ports->first.Find(port1,port2) ; ++i_ports);
    if (i_ports != end()) {
        const SPFrequencies& sparam = i_ports->second;
        if ((f1 == f2) && (f1 > 0)) // Interpolate (Polar) to produce one point
            s2pfs.push_back(SPFrequency(f1, sparam.Get(f1)));
        else {
            vector<SPFrequency>::const_iterator spfit1;
            vector<SPFrequency>::const_iterator spfit2;
            sparam.GetRange(f1, f2, spfit1, spfit2);
            for (; spfit1 != spfit2; ++spfit1)
                s2pfs.push_back(*spfit1);
        }

        if ((i_ports->first.size() > 1) && (port1 != i_ports->first[0]))
            for(auto itr(s2pfs.begin()), etr(s2pfs.end()); itr != etr; ++itr)
                itr->ReversePorts();
    }
    /*
      TPE: Disabled these error messages because the DragonRF port module checker uses 
      invalid pairs (26/28 and 30/32). The checker checks that there are no S parameters
      returned and uses 1 for the gains. There are no valid pairs for ports 26 and 30
      in the odd brick and using mixed brick pairs broke a few other things so 
      I'm resorting to disabling this error message as in the original version of
      the RF autocal infrastructure.
      else if (port2 == -1)
      std::cout << "RF Calibration Fixture: ERROR: Element not found for port " << port1 << "." << std::endl;
      else
      std::cout << "RF Calibration Fixture: ERROR: Element not found for ports " << port1 << "/" << port2 << "." << std::endl;
    */  
    return s2pfs;
}

int SPData::GetNumPoints(int port1, int port2, double f1, double f2) const
{
    if ((f1 == f2) && (f1 > 0)) 
        return 1; // Interpolate to single point

    const_iterator i_ports;
    for (i_ports = begin() ; i_ports != end() && !i_ports->first.Find(port1,port2); ++i_ports);
    if (i_ports != end()) {
        const SPFrequencies& sparam = i_ports->second;
        return sparam.GetRangeNumPoints(f1, f2);
    }
    // Not found.  If set size to 0 then probably will get errors -
    // Need at least 1 point to hold # freqs = 0.
    return 1;
}
