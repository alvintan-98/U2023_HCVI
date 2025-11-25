// spar.cpp - S-parameter implementation

#include "rf/reddragon/spar.h"
#include <iomanip>                          // std::setw
using std::endl;
using std::setw;
using std::setprecision;


// Wish list items:

// Allow building spar objects with "push_back" functionality?
// * For swept-s we always know start/stop/step --> can setup frequencies and
//   allcate space for spars up front --> just fill in values as you go.
// * For normal Vector, we probably know our frequency list (# points) up front.
// * Want to detect uniform frequency spacing, but that requires smarts in the
//   code and time when executing.  Also, the space for uniform frequencies is
//   different and need to create correct object --> hard to change from one
//   to the other.  The user knows whether the frequencies will be uniform
//   or not --> not worth it.

// Allow a shared frequencies array in FrequenciesArbitrary?
// * Only benficial if frequency arrays are long, constant, non-uniform, and
//   used multiple times. (e.g. from a FFF for Vector, for OSLT + verify*2)

// Allow assignments of FrequenciesUniform to FrequenciesArbitrary (easy)
// Other way won't always work.  Have IsUniform() look at freq array contents.

namespace Spar
{
    int DbgLvl = 0;

    bool operator==(const iFrequencies& a, const iFrequencies& b)
    {
        const int sz = a.GetSize();
        if (sz != b.GetSize())
            return false;
        // Using operator[] to access elements so uniform and non-uniform
        // Frequencies can be compared
        int iii = 0;
        for (;
             iii < sz && fabs(a[iii]-b[iii]) < FreqEpsilon;
             ++iii) {}
        return iii == sz;
    }
    bool operator!=(const iFrequencies& a, const iFrequencies& b)
    { return !(a == b); }

    bool FrequenciesArbitrary::operator==(const FrequenciesArbitrary& b) const
    {
        return *static_cast<const iFrequencies*>(&b) ==
               *static_cast<const iFrequencies*>(this);
    }
    bool FrequenciesArbitrary::operator!=(const FrequenciesArbitrary& b) const
    {
        return *static_cast<const iFrequencies*>(&b) !=
               *static_cast<const iFrequencies*>(this);
    }

    // Mixed FrequenciesUniform and iFrequencies
    bool FrequenciesUniform::operator==(const iFrequencies& b) const
    {
        // Uniform is faster if we can do it
        if (auto bbb = dynamic_cast<const FrequenciesUniform*>(&b))
            return *this == *bbb;
        else
            return b == *static_cast<const iFrequencies*>(this);
    }
    bool FrequenciesUniform::operator!=(const iFrequencies& b) const
    { return !(*this == b); }
    bool operator==(const iFrequencies& a, const FrequenciesUniform& b)
    { return b == a; }
    bool operator!=(const iFrequencies& a, const FrequenciesUniform& b)
    { return !(b == a); }
    bool operator==(const FrequenciesArbitrary& a, const FrequenciesUniform& b)
    { return *static_cast<const iFrequencies*>(&b) ==
             *static_cast<const iFrequencies*>(&a); }
    bool operator!=(const FrequenciesArbitrary& a, const FrequenciesUniform& b)
    { return !(*static_cast<const iFrequencies*>(&b) ==
               *static_cast<const iFrequencies*>(&a)); }
    bool operator==(const FrequenciesUniform& a, const FrequenciesArbitrary& b)
    { return *static_cast<const iFrequencies*>(&b) ==
             *static_cast<const iFrequencies*>(&a); }
    bool operator!=(const FrequenciesUniform& a, const FrequenciesArbitrary& b)
    { return !(*static_cast<const iFrequencies*>(&b) ==
               *static_cast<const iFrequencies*>(&a)); }
 
    bool FrequenciesUniform::operator==(const FrequenciesUniform& b) const
    {
        return m_num == b.m_num
            && fabs(m_start - b.m_start) < FreqEpsilon
            && fabs(m_stop  - b.m_stop)  < FreqEpsilon
            && fabs(m_step  - b.m_step)  < FreqEpsilon;
    }
    bool FrequenciesUniform::operator!=(const FrequenciesUniform& b) const
    { return !(*this == b); }

    bool operator==(const EA3& a, const EA3& b)
    {
        return
            fabs(a.ed.real() - b.ed.real()) < SparEpsilon &&
            fabs(a.ed.imag() - b.ed.imag()) < SparEpsilon &&
            fabs(a.es.real() - b.es.real()) < SparEpsilon &&
            fabs(a.es.imag() - b.es.imag()) < SparEpsilon &&
            fabs(a.er.real() - b.er.real()) < SparEpsilon &&
            fabs(a.er.imag() - b.er.imag()) < SparEpsilon;
    }
    bool operator!=(const EA3& a, const EA3& b)
    { return !(a == b); }


    bool EA3sInternal::operator==(const EA3sInternal& b) const
    {
        // Do NOT check freqs - higher level code knows
        // whether they are Uniform or not --> faster.
        int numPts = m_freqs.GetSize();
        const EA3 *aaa =   m_spars;
        const EA3 *bbb = b.m_spars;
        int iii = numPts;
        for ( ; iii && *aaa == *bbb; --iii, ++aaa, ++bbb) {}
        return iii == 0;
    }


    FrequenciesArbitrary::FrequenciesArbitrary(const double* fff, int numFreqs) :
        m_array(numFreqs)
    {
        FreqVect::iterator aaa = m_array.begin();
        const double *ddd = fff;
        for (int iii = numFreqs ; iii; --iii)
            *aaa++ = *ddd++;
    }


    EA3sUniform::EA3sUniform(const EA3sUniform& a) :
        FrequenciesUniform(*static_cast<const FrequenciesUniform*>(&a)),
        EA3sInternal(*static_cast<iFrequencies*>(this))
//new EA3[a.GetSize()]
//                     (void*)(a.m_releaseSpars ? new EA3[a.GetSize()] : a.m_spars))
    {
        if (a.m_releaseSpars)
            // Object we are copying from owns its own spars.  The spars
            // array has no mechanism for sharing --> copy.
            memcpy(m_spars, a.m_spars, a.GetSize()*sizeof(EA3));
    }

    EA3sUniform& EA3sUniform::operator=(const EA3sUniform& a)
    {
        if (m_releaseSpars)
            delete[] m_spars;
        if (a.m_releaseSpars)
        {   // do a copy
            m_spars = new EA3[a.m_num];
            memcpy(m_spars, a.m_spars, a.m_num*sizeof(EA3));
        }
        else
            // Just overwrite pointer
            m_spars = a.m_spars;
        // m_freqs still points to iFrequencies on "this"
        m_releaseSpars = a.m_releaseSpars;
        m_start = a.m_start;
        m_stop  = a.m_stop;
        m_step  = a.m_step;
        m_num   = a.m_num;
        return *this;
    }

    // Insert new EA3s into array such that EA3s come out sorted
    // Need this to generate EA3s of resolution requested by customer to
    // support ReadCalFactors[12]PortSwept()
    // TODO Need this for general s-parameters too --> templatize (after testing)
    void EA3sUniform::InsertAlignedToFreqs(const EA3sUniform& ea3s)
    {
        // This interleave code assumes uniform step sizes
        assert(ea3s.IsUniform());
        int stride = ea3s.GetStep()/GetStep();
        assert(fabs(stride * GetStep() - ea3s.GetStep()) < 1);
        // Need to handle inserted array being slightly long.
        // Swept-S architecture inherently results in pairs of measurements,
        // so if 2nd part of pair goes beyond the end it's OK to drop it.
        // This could happen at the front also. (i.e. if tail end is up
        // against a discriminator change.)
        // If frequency range of interest to customer is a multiple of Step
        // but center frequency is not then will have an extra point.
        assert(ea3s.GetStop()  <= GetStop() +ea3s.GetStep());
        assert(ea3s.GetStart() >= GetStart()-ea3s.GetStep());
        const EA3* spars = ea3s.m_spars;
        int numEA3s = ea3s.GetSize();
        double firstFreq = ea3s.GetStart();
        while (firstFreq < GetStart() && numEA3s) {
            firstFreq += ea3s.GetStep();
            ++spars;
            --numEA3s;
        }
        while (firstFreq + ea3s.GetStep()*(numEA3s-1) > GetStop() && numEA3s)
            // Expect this to only happen once, but 
            --numEA3s;
        assert(firstFreq + ea3s.GetStep()*(numEA3s-1) <= GetStop());
        // If swept-s bandwidth > 190MHz then the second batch of
        // EA3s will start at the end of the first, possibly with overlap.
        int firstIdx = GetIndexForFreq(firstFreq);
        assert(firstFreq == (*this)[firstIdx]); // new code - this can go away later
        EA3 *dst = m_spars + firstIdx;
        for ( ; numEA3s; --numEA3s, ++spars, dst += stride)
            *dst = *spars;
    }

    // Calfile entries for swept-s start w. #points, span, and step
    // as doubles.
    static constexpr int CalfileLinePrefixDoubles = 3;

    // Formats 3-term error adapters for writing to the calfile (from Cal)
    // FactorsFromFile is a fixed length: SweptSCalfileEA3DataLength
    void EA3sUniform::ToCalfileFormat(double *FactorsToFile,
                                      int calfileDataLengthDoubles) const
    {
        // EA3 arrays used internally will normally be much less than 190MHz
        // wide --> don't see a good way around copying here.
        int numPoints = GetSize();  // # EA3s @ 6 doubles each
        assert(numPoints > 0);
        assert(numPoints*doublesPerEA3 + CalfileLinePrefixDoubles <=
               calfileDataLengthDoubles);
        double *ppp = FactorsToFile;
        *ppp++ = numPoints;
        *ppp++ = GetSpan();
        *ppp++ = GetStep();
        assert(ppp-FactorsToFile == CalfileLinePrefixDoubles);
        size_t copySize = numPoints * sizeof(EA3);  // copySize in bytes
        memcpy((void*)ppp, (void*)m_spars, copySize);
        ppp += numPoints*doublesPerEA3;
        size_t remSize = (calfileDataLengthDoubles - CalfileLinePrefixDoubles)
            * sizeof(double) - copySize;
        memset(ppp, 0, remSize);
    }


    // FactorsFromFile is a fixed length, passed through calfileDataLengthDoubles
    // to avoid dependencies on specific drivers/hardware configs.
    // (e.g. may be different when go to wider bandwidth instruments)
    EA3sUniform::EA3sUniform(double fileCenterFreq,
                             const double *FactorsFromFile,
                             int calfileDataLengthDoubles) :
       FrequenciesUniform(fileCenterFreq-FactorsFromFile[1]/2, // start
                           fileCenterFreq+FactorsFromFile[1]/2, // stop
                           FactorsFromFile[2]),                 // step
       EA3sInternal(*static_cast<const iFrequencies*>(this))
    {
        assert(GetSize() == FactorsFromFile[0]);
        assert(calfileDataLengthDoubles*sizeof(double) >=
               FactorsFromFile[0]*sizeof(EA3) +
               CalfileLinePrefixDoubles*sizeof(double));
        // Can this function just grab the memory instead of copying?
        // EA3 arrays generally shorter than a full sweep --> would waste mem
        // This is a driver side function --> will stick around for a while
        memcpy(reinterpret_cast<void*>(m_spars), FactorsFromFile+CalfileLinePrefixDoubles,
               FactorsFromFile[0]*sizeof(EA3));
    }

    const std::vector<double>& FrequenciesUniform::GetFreqVector()
    {
        if (m_array.size() != m_num)
            GetFreqVector(m_array);
        return m_array;
    }
    void FrequenciesUniform::GetFreqVector(std::vector<double>& freqs) const
    {
        if (freqs.size() != m_num)
            freqs.resize(m_num);
        std::vector<double>::iterator iii     = freqs.begin();
        std::vector<double>::iterator iii_end = freqs.end();
        double fff = m_start;
        for ( ; iii != iii_end; ++iii, fff += m_step)
            *iii = fff;
    }

    std::ostream& operator<<(std::ostream& os, const iFrequencies& freqs)
    {
        // FrequenciesUniform format is much more compact, if available
        if (auto fff = dynamic_cast<const FrequenciesUniform*>(&freqs))
            return os << *fff;

        // Spew a potentially really long freq list
        os << setw(0) << freqs.GetSize() << " freqs: {"
           << std::fixed << std::setprecision(3);
        const int iii_end = freqs.GetSize();
        for (int iii = 0; iii < iii_end; ++iii)
            os << setw(8) << freqs[iii]*1e-6 << "e6,";
        os << "}";
        return os;
    }


    std::ostream& operator<<(std::ostream& os, const FrequenciesUniform& freqs)
    {
        os << "{" << std::fixed << std::setprecision(3)
           << setw(8) << freqs.GetStart()*1e-6 << "e6:"
           << setw(8) << freqs.GetStop() *1e-6 << "e6:"
           << setw(6) << freqs.GetStep() *1e-6 << "e6; "
           << setw(5) << freqs.GetSize() << "}";
        return os;
    }

    std::ostream& operator<<(std::ostream& os, const EA3& ea3)
    {
        os << "{" << std::fixed << std::setprecision(4)
           << setw(7) << ea3.ed.real() <<", "<< setw(7) << ea3.ed.imag() << "; "
           << setw(7) << ea3.es.real() <<", "<< setw(7) << ea3.es.imag() << "; "
           << setw(7) << ea3.er.real() <<", "<< setw(7) << ea3.er.imag() << "}";
        return os;
    }


    std::ostream& operator<<(std::ostream& os, const EA3sInternal& ea3s)
    {
        const iFrequencies& freqs = ea3s.GetFreqs();
        const int numPts = freqs.GetSize();
        if (1 || 0 == numPts)
        {
            char old = os.fill('0');
            os << " m_freqs pointer = "
               << "0x" << std::setw(8) << std::hex << ea3s.GetSpars();
            os.fill(old);
            os << "  " << std::setw(5) << std::dec << numPts
               << " Points" << std::endl;
        }
#if 1
        const EA3 *sss = ea3s.GetSpars();
        for (int iii = 0; iii < numPts; ++iii, ++sss)
            os << std::fixed << setw(4) << iii << " " << setw(7) << setprecision(4)
               << freqs[iii]*1e-6 << " "
               << *sss << std::endl;
#endif
        return os;
    }

    std::ostream& operator<<(std::ostream& os, const EA3sUniform& ea3s)
    {
        os << static_cast<const FrequenciesUniform&>(ea3s) << endl;
        return operator<<(os, static_cast<const EA3sInternal&>(ea3s));
    }

};
