#pragma once

#include "UnisonGlobals.h"


// ****************************** Unison ***************************************
// IterVars.h
// Structured variable definitions for S1D Iterator Support classes.
// ****************************** Unison ***************************************

// S1D Internal iterator support class
class Iter1DHelper;

namespace UTL
{

    // S1D Iterator support class
    // Supported types: int, unsigned, double, bool, UTL::StringS, UTL::Object

    class Iter1DDataBase
    {
    public:
        Iter1DDataBase() : HD() {}
        Iter1DDataBase(const Iter1DDataBase &);
        Iter1DDataBase& operator=(const Iter1DDataBase &);
    protected:
        hdr_handle HD;
        friend class ::Iter1DHelper;
    };

    template<class T>
    class Iter1DData : public Iter1DDataBase
    {
    public:
        Iter1DData();
        Iter1DData(const Iter1DData &);
        ~Iter1DData();
        Iter1DData & operator=(const Iter1DData &);

        bool operator==(const Iter1DData & ot) const
        {
            return (start == ot.start && end == ot.end);
        }
        bool operator!=(const Iter1DData & ot) const { return !operator==(ot); }
    
        T & operator*() { return *current; }
        T operator*() const { return *current; }
    
        void Begin()
        {
            if (start && end)
                current = start;
            else
                current = &static_value;
        }
    
        void RBegin()
        {
            if (start && end)
                current = end - 1;
            else
                current = &static_value;
        }
    
        bool End() const { return current == &static_value; }

        void Inc()
        {
            if (current != &static_value)
            {
                ++current;
                if (current >= end)
                    current = &static_value;
            }
        }
    
        void Dec()
        {
            if (current != &static_value)
            {
                --current;
                if (current < start)
                    current = &static_value;
            }
        }

        void Inc(int count)
        {
            if (current != &static_value)
            {
                current += count;
                if (current >= end)
                    current = &static_value;
            }
        }

        void Dec(int count)
        {
            if (current != &static_value)
            {
                current -= count;
                if (current < start)
                    current = &static_value;
            }
        }
    
    private:
        T * current, * start, * end;
    
        friend class ::Iter1DHelper;
        static T static_value;
    };

    template<class T> class RIterBase;
    template<class T> class RWIterBase;

    template<class T>
    class RWIterBase
    {
    public:
        RWIterBase() : Data() {}
        RWIterBase(const RWIterBase & ot) : Data(ot.Data) {}
        RWIterBase & operator=(const RWIterBase & ot)
        {
            Data = ot.Data;
            return *this;
        }


        // Comparison operators
        bool operator == (const RWIterBase & ot) const { return Data == ot.Data; }
        bool operator != (const RWIterBase & ot) const { return Data != ot.Data; }
    
        // Dref operator
        T & operator*() { return *Data; }                 // access for read / write
        T operator*() const { return *Data; }             // access for read only
        void Begin() { Data.Begin(); }                      // start at beginning
        void RBegin() { Data.RBegin(); }                    // start at end
        bool End() const { return Data.End(); }             // have we reached the end?
        bool REnd() const { return Data.End(); }            // have we reached the beginning?
    
        // Traversal operators
        RWIterBase &operator ++ () { Data.Inc(); return *this; }
        RWIterBase &operator += (int count) { Data.Inc(count); return *this; }
        RWIterBase &operator -- () { Data.Dec(); return *this; }
        RWIterBase &operator -= (int count) { Data.Dec(count); return *this; }
    protected:
        Iter1DData<T> Data;
        friend class RIterBase<T>;
    };
    template<class T>
    class RIterBase
    {
    public:
        RIterBase() : Data() {}
        RIterBase(const RIterBase & ot) : Data(ot.Data) {}
        RIterBase(const RWIterBase<T> & ot) : Data(ot.Data) {}
        RIterBase & operator=(const RIterBase & ot)
        {
            Data = ot.Data;
            return *this;
        }
        RIterBase & operator=(const RWIterBase<T> & ot)
        {
            Data = ot.Data;
            return *this;
        }

        // Comparison operators
        bool operator == (const RIterBase & ot) const { return Data == ot.Data; }
        bool operator != (const RIterBase & ot) const { return Data != ot.Data; }
    
        // Dref operator
        T operator*() const { return *Data; }             // access for read only
        void Begin() { Data.Begin(); }                      // start at beginning
        void RBegin() { Data.RBegin(); }                    // start at end
        bool End() const { return Data.End(); }             // have we reached the end?
        bool REnd() const { return Data.End(); }            // have we reached the beginning?
    
        // Traversal operators
        RIterBase &operator ++ () { Data.Inc(); return *this; }
        RIterBase &operator += (int count) { Data.Inc(count); return *this; }
        RIterBase &operator -- () { Data.Dec(); return *this; }
        RIterBase &operator -= (int count) { Data.Dec(count); return *this; }
    protected:
        Iter1DData<T> Data;
    };


} //namespace UTL

