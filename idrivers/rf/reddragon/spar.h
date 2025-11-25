// Beginnings of a possibly short lived s-parameter library
// This is explicitly intended to support calibration.

#include <assert.h>
#include <complex>
#include <vector>
#include <string.h>     // memset, memcmp, memcpy
#include <iostream>     // cout
#include <iomanip>      // std::setw

#ifndef NO_STRUCTURED_VARS
#include "FloatVars.h"  // FloatM1D /vobs/vars/include/user
#endif

// Deliberately keeping this code generic:
// * No instrument or driver specific headers
// * No instrument or driver specific constants
// * Independent namespace

namespace Spar
{
    typedef std::complex<double> Cplx;
    typedef std::vector<double> FreqVect;
    class EA3sUniform;

    extern int DbgLvl;

    // Frequencies within 1 Hz are considered equal. (Working in MHz or GHz)
    static constexpr double FreqEpsilon = 1;
    // S-parameter real/imaginary parts within 1ppm (-120dB) considered equal
    static constexpr double SparEpsilon = 1e-6;

    static constexpr int doublesPerEA3  = 6;
    static constexpr int doublesPerCplx = 2;

    // This class is an interface: all pure virtual
    class iFrequencies
    {
      public:
        virtual int    GetSize() const = 0;
        // Returns const *vector with the same lifetime as this object
        virtual const std::vector<double>& GetFreqVector() = 0;
        // Copies frequencies into vector; will resize if needed
        virtual void   GetFreqVector(std::vector<double>& freqs) const = 0;
        virtual double operator[](int idx) const = 0;
        virtual bool   IsUniform() const = 0;
#ifndef NO_STRUCTURED_VARS
        virtual void   GetFloatM1D(UTL::FloatM1D& freqs) const = 0;
#endif
    };
    std::ostream& operator<<(std::ostream& os, const iFrequencies& freqs);
    bool operator==(const iFrequencies& a, const iFrequencies& b);
    // Cannot define operator!=() in this header because:
    // In function `std::tuple<> std::forward_as_tuple<>()':
    // multiple definition of `Spar::operator!=(Spar::iFrequencies const&,...)'
    // `__gnu_cxx::new_allocator<REDDRAGON::SweptSBand_t const*>::new_allocator()':
    // Since the mentioned symbols are in separate namespaces I call this a bug.
    bool operator!=(const iFrequencies& a, const iFrequencies& b);

    class FrequenciesArbitrary : public iFrequencies
    {
      public:
        FrequenciesArbitrary(void) { }  // default ctor used by FrequenciesUniform
        FrequenciesArbitrary(const FreqVect& fff) : m_array(fff) { }
        FrequenciesArbitrary(const double* fff, int numFreqs);

        bool   IsUniform() const override { return false; }  // TODO Look at data
        int    GetSize()   const override { return m_array.size(); }
        // Returns const *vector with the same lifetime as this object
        // Not const: FrequenciesUniform fills in m_array before returning
        const FreqVect& GetFreqVector() override { return m_array; }
        // Copies frequencies into vector; will resize if needed
        void   GetFreqVector(FreqVect& freqs) const override { freqs = m_array; }
        double operator[](int idx) const override { return m_array[idx]; }
        // No assumption of sorting or uniqueness --> no GetIndexForFreq()
        bool operator!=(const FrequenciesArbitrary& b) const;
        bool operator==(const FrequenciesArbitrary& b) const;
#ifndef NO_STRUCTURED_VARS
        void   GetFloatM1D(UTL::FloatM1D& freqs) const { assert(0/*not impl*/); }
#endif
      private:
        friend class FrequenciesUniform;
        // Note m_array is not initialized from FrequenciesUniform - only
        // populated if requested explicitly
        FreqVect m_array;
    };

    // This classs for uniform frequency support exists because of Swetpt-S,
    // which always works with uniform frequency grids.
    // Uses m_array from FrequenciesArbitrary for GetFreqVector(), which makes
    // lifetime of that array same as lifetime of this.
    class FrequenciesUniform : public FrequenciesArbitrary
    {
      public:
        // Default and copy ctors - need for default ctor on EA3sUniform
        FrequenciesUniform() : m_start(0), m_stop(0), m_step(0), m_num(0) {}
        FrequenciesUniform(const FrequenciesUniform& f) : m_start(f.m_start),
            m_stop(f.m_stop), m_step(f.m_step), m_num(f.m_num)
        {
            assert(m_num > 0);
            assert(m_stop >= m_start);
            assert(m_step <= m_stop-m_start);
            assert(m_step >= 0);
            assert(fabs(m_start+(m_num-1)*m_step-m_stop) < FreqEpsilon);
        }

        FrequenciesUniform(double start, double stop, double step) :
            m_start(start), m_stop(stop), m_step(step),
            m_num(step ? ceil((stop-start)/step+1): 1)
        {
            // Step size 0 --> divide by 0 --> m_num becomes max negative int
            // --> memory gets hosed
            assert(m_num > 0);
            assert(m_stop >= m_start);
            assert(m_step <= m_stop-m_start);
            assert(m_step >= 0);
            assert(fabs(m_start+(m_num-1)*m_step-m_stop) < FreqEpsilon);
        }
        // Override methods in iFrequencies
        // (Stroustrup says to use "override" rather than re-declare as virtual.)
        bool   IsUniform()         const override { return true; }
        int    GetSize()           const override { return m_num; }
        double operator[](int idx) const override { return m_start + idx*m_step; }
        const FreqVect& GetFreqVector() override;
        void            GetFreqVector(FreqVect& freqs) const override;

        // New methods
        bool   operator==(const iFrequencies& b) const;
        bool   operator!=(const iFrequencies& b) const;
        bool   operator==(const FrequenciesUniform& b) const;
        bool   operator!=(const FrequenciesUniform& b) const;
        double GetStart()   const { return m_start; }
        double GetStop()    const { return m_stop; }
        double GetCenter()  const { return (m_start+m_stop)/2; }
        double GetSpan()    const { return m_stop-m_start; }
        double GetStep()    const { return m_step; }
        int    GetIndexForFreq(double freq) const {
            return freq <= m_start ? 0 :
                   freq >= m_stop  ? m_num-1 :
                std::round((freq-m_start)/m_step); }

#ifndef NO_STRUCTURED_VARS
        // Override FrequenciesArbitrary
        void   GetFloatM1D(UTL::FloatM1D& freqs) const override { assert(0/*not impl*/); }
#endif
      private:
        // Don't want the ability to change freq parameters independent of data
        // which is why there are no "SetStart" and related functions, but
        // EA3sUniform assignment needs that functionality --> friend.
        // friend EA3sUniform::operator=() created circular dependency
        friend EA3sUniform;
        double      m_start;
        double      m_stop;
        double      m_step;
        // m_num exists because for uniform frequencies we
        // won't generate an actual array unless it's requested.
        unsigned    m_num;      // was int, but error: comparison signed unsigned
    };
    std::ostream& operator<<(std::ostream& os, const FrequenciesUniform& freqs);
    bool operator==(const iFrequencies& a, const FrequenciesUniform& b);
    bool operator!=(const iFrequencies& a, const FrequenciesUniform& b);
    bool operator==(const FrequenciesArbitrary& a, const FrequenciesUniform& b);
    bool operator!=(const FrequenciesArbitrary& a, const FrequenciesUniform& b);
    bool operator==(const FrequenciesUniform& a, const FrequenciesArbitrary& b);
    bool operator!=(const FrequenciesUniform& a, const FrequenciesArbitrary& b);

    // 3-term error adapter from OSL cal
    // This class must match the order of the data in the calfile and as
    // returned to the user.
    // This class is used as an overlay on other data (e.g. arrays of double)
    // --> must not contain a vtable or any other fields.
    // This class must not require a ctor/dtor.
    //
    // Originally written in terms of e00, e11, e10e01 but:
    // * Columns didn't line up nicely with different length names
    //   - Code, output to screen, edit with emacs "rectangle mode"
    // * 2-port terms makes it worse with "r" suffixes
    // * We will be working with multiple ports where the numeric subscripting
    //   can be misleading.
    class EA3
    {
      public:
        Cplx ed;    // e00    s11    Effective Directivity
        Cplx es;    // e11    s22    Effective Source Match
        Cplx er;    // e10e01 s21s12 Effective Reflection Tracking
    };
    std::ostream& operator<<(std::ostream& os, const EA3& ea3);
    bool operator==(const EA3& a, const EA3& b);
    bool operator!=(const EA3& a, const EA3& b);

    class EA3sInternal
    {
      public:
        EA3sInternal(const iFrequencies& freqs) :
            m_freqs(freqs), m_releaseSpars(true),
            m_spars(freqs.GetSize() ? new EA3[freqs.GetSize()]: nullptr)
        {
            assert (freqs.GetSize() == m_freqs.GetSize());
            if (DbgLvl > 1)
            {
                char old = std::cout.fill('0');
                std::cout << "EA3sInternal("
                          << freqs << "): "
                          << (freqs.GetSize() ? "new " : "")
                          << std::setw(8) << std::hex << m_spars
                          << std::dec << std::endl;
                std::cout.fill(old);
            }
        }
        // lifetime of memory for spars must be longer than life of this.
        // No check on dimensions of spars
        EA3sInternal(const iFrequencies& freqs, void* spars) :
            m_freqs(freqs), m_spars((EA3*)spars), m_releaseSpars(false)
        {
            if (DbgLvl > 1)
            {
                std::cout << "EA3sInternal(" << m_freqs << ", ";
                char old = std::cout.fill('0');
                std::cout << std::setw(8) << std::hex << spars
                          << "): old " << std::setw(8) << std::hex << m_spars
                          << std::dec << std::endl;
                std::cout.fill(old);
            }
        }
        virtual ~EA3sInternal()
        {
            if (DbgLvl > 1)
            {
                char old = std::cout.fill('0');
                std::cout << "~EA3sInternal("
                          << std::setw(8) << std::hex << m_spars
                          << (m_releaseSpars ? ") DELETING" : ") no delete")
                          << std::dec << std::endl;
                std::cout.fill(old);
            }
            if (m_releaseSpars)
                delete[] m_spars;
        }
        const EA3          *GetSpars() const { return m_spars; }
        EA3                *GetSpars()       { return m_spars; }
        const iFrequencies& GetFreqs() const { return m_freqs; }
        // Does NOT check frequencies - just EAs
        bool operator==(const EA3sInternal& b) const;
        bool operator!=(const EA3sInternal& b) const { return !(*this == b); }

      protected:
        EA3 *               m_spars;
      private:
        // Do NOT create a default ctor or copy ctor for this class.
        // (declaring them *private* to prevent accidental definition)
        // It must refer to its parent object's Frequencies to know
        // what size m_spars points to.
        EA3sInternal();
        EA3sInternal(const EA3sInternal&);

        // EA3sUniform assignment needs to update m_releaseSpars.  Don't want
        // to create a general Set() to do that, or even make it protected.
        // friend EA3sUniform::operator=() --> circular dependency --> class
        friend EA3sUniform;

        // Point to parent object interface which will never change -> const OK
        const iFrequencies& m_freqs;

        // Removed const to allow assignment of EA3sUniform objs
        bool m_releaseSpars;
    };
    std::ostream& operator<<(std::ostream& os, const EA3sInternal& freqs);

    class EA3sUniform: public FrequenciesUniform, public EA3sInternal
    {
      public:
        // Default and copy ctor - no way to assign frequencies other than through ctor
        EA3sUniform() :
            EA3sInternal(*static_cast<iFrequencies*>(this), nullptr) {}
        EA3sUniform(const EA3sUniform& a);
        EA3sUniform& operator=(const EA3sUniform& b);
        // freqs and spars must exist and have lifetimes greater
        // than this object
        EA3sUniform(const FrequenciesUniform& freqs, Cplx *spars, int numSpars) : 
            FrequenciesUniform(freqs),
            EA3sInternal(*static_cast<iFrequencies*>(this),
                         reinterpret_cast<EA3*>((void*)spars))  {
            assert(numSpars == freqs.GetSize()*3);
        }
        EA3sUniform(const FrequenciesUniform& freqs, double *spars, int numDoubles) : 
            FrequenciesUniform(freqs),
            EA3sInternal(*static_cast<iFrequencies*>(this),
                         reinterpret_cast<EA3*>((void*)spars))  {
                assert(numDoubles == freqs.GetSize()*6);
        }
        EA3sUniform(double start, double stop, double step) :
            FrequenciesUniform(start, stop, step),
            EA3sInternal(*static_cast<iFrequencies*>(this)) { }
        EA3sUniform(double start, double stop, double step,
                    double *spars, int numDoubles) :
            FrequenciesUniform(start, stop, step),
            EA3sInternal(*static_cast<iFrequencies*>(this),
                         reinterpret_cast<EA3*>((void*)spars)) {
            assert(numDoubles == GetSize()*6);
        }
        EA3sUniform(double start, double stop, double step,
                    Cplx *spars, int numSpars) :
            FrequenciesUniform(start, stop, step),
            EA3sInternal(*static_cast<const iFrequencies*>(this),
                         reinterpret_cast<EA3*>((void*)spars)) {
                assert(numSpars ==
                       (*static_cast<const iFrequencies*>(this)).GetSize()*3);
        }
        // Swept-S calfile support
        EA3sUniform(double fileCenterFreq, const double *FactorsFromFile,
                    int calfileDataLength);
        void ToCalfileFormat(double *FactorsToStore, int calfileDataLength) const;

        void InsertAlignedToFreqs(const EA3sUniform& ea3s);
        bool operator==(const EA3sUniform& b) const {
            // EA3sInternal checks frequencies, not just EA3s
            const FrequenciesUniform* tFU = static_cast<const FrequenciesUniform*>(this);
            const FrequenciesUniform* bFU = static_cast<const FrequenciesUniform*>(&b);
            const EA3sInternal* thisEI = static_cast<const EA3sInternal*>(this);
            const EA3sInternal* bEI    = static_cast<const EA3sInternal*>(&b);
            return *tFU == *bFU && *thisEI == *bEI;
        }
        bool operator!=(const EA3sUniform& b) const { return !(*this == b); }
    };
    std::ostream& operator<<(std::ostream& os, const EA3sUniform& ea3s);

};
