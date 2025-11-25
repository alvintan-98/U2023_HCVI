//------------------------------------------------------------------------------------
// rf_sparam.h
// 2018-04-12 jfulco
//------------------------------------------------------------------------------------
#pragma once

//------------------------------------------------------------------------------------
#include <map>
#include <ostream>
#include "CComplex.h"
namespace RFS {
    //--------------------------------------------------------------------------------
    // SParameter CLASSES.  *** Should be converted to standard library at some point. ***
    //--------------------------------------------------------------------------------
    // SPValue class
    //--------------------------------------------------------------------------------
    // N-port network S-parameters.
    // Map key is s-parameter index, e.g. 1 for 1-port network; 11, 12, 21, 22 for 2-port, etc.
    class SPValue : public std::map<int, CComplex> {
    public:
        SPValue() {}
        SPValue(const SPValue& x) : std::map<int, CComplex>(x) {}
        void Set(int i, const CComplex& x);
        const CComplex& Get(int i) const;
        SPValue& ReversePorts();
        static SPValue InterpolateCartesian(const SPValue& a, const SPValue& b, double coef);
        static SPValue InterpolatePolar(const SPValue& a, const SPValue& b, double f1, double f2, double freq);
        SPValue& operator = (const SPValue& x); 
    };

    //--------------------------------------------------------------------------------
    class SPFrequency : public SPValue {
        friend bool operator<(double freq, const SPFrequency& spf);
    public:
        SPFrequency() : _frequency(0) {}
        SPFrequency(double frequency, const SPValue& x) : SPValue(x), _frequency(frequency) {}
        SPFrequency(const SPFrequency& x) : SPValue(x), _frequency(x._frequency) {}
        double GetFreq() const { return _frequency; }
        SPFrequency& operator = (const SPFrequency&);
        bool operator<(double freq) const { return _frequency < freq; }
        bool operator<(const SPFrequency& rhs) const { return _frequency < rhs._frequency; }
    private:
        double _frequency;
    };

    //--------------------------------------------------------------------------------
    class SPFrequencies : public std::vector<SPFrequency> {
        friend std::ostream &operator<<(std::ostream&, const SPFrequencies&);
    public:
        static const SPFrequencies &nullList();
        SPFrequencies() {}
        SPFrequencies(const SPFrequencies& x) : std::vector<SPFrequency>(x) {}
        SPValue Get(double freq) const;
        void GetRange(double freq1, double freq2, vector<SPFrequency>::const_iterator& spf1, vector<SPFrequency>::const_iterator& spf2) const;
        int GetRangeNumPoints(double freq1, double freq2) const;
    };

    //--------------------------------------------------------------------------------
    class SPPorts : public std::vector<int> {
    public:
        SPPorts(const std::vector<int>& ports);
        bool Find(int port1, int port2 = -1) const;
    };

    //--------------------------------------------------------------------------------
    class SPData : public std::map<SPPorts, SPFrequencies> {
    public:
        SPData() {}
        SPData(const SPData& data) : std::map<SPPorts, SPFrequencies>(data) {}
        void Add(const SPPorts& ports, const SPFrequencies& frequencies);
        SPFrequencies Get(int port1, int port2/*=-1*/, double f1, double f2/*=f1*/) const;
        SPFrequencies Get(int port1, double f1)      const { return Get(port1, -1, f1, f1); }
        SPFrequencies Get(int port1, int port2 = -1) const { return Get(port1, -1, -1, -1); }
        int  GetNumPoints(int port1, int port2, double f1, double f2) const;
    };
}
