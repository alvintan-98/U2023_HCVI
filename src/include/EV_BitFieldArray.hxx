#ifndef EV_BITFIELDARRAY_HXX
#define EV_BITFIELDARRAY_HXX

#include <PrimitiveArrays.hxx>
#include <dev/VirtArray.h>

class EV_BitFieldArray : public IntArray {
public:
    EV_BitFieldArray ();
    EV_BitFieldArray (const EV_BitFieldArray &other);
    ~EV_BitFieldArray ();

    EV_BitFieldArray &operator =  (const EV_BitFieldArray &other);
    EV_BitFieldArray  operator |  (const EV_BitFieldArray &other) const;
    EV_BitFieldArray &operator |= (const EV_BitFieldArray &other);
    EV_BitFieldArray  operator &  (const EV_BitFieldArray &other) const;
    EV_BitFieldArray &operator &= (const EV_BitFieldArray &other);

    bool operator == (const EV_BitFieldArray &other) const; 
    bool operator != (const EV_BitFieldArray &other) const; 

    void SetBit (int bit);
    bool TestBit (int bit) const;
    int FindEmptyBit (int start = 0) const;

    operator int * () const;

    void Clear ();
    bool IsClear () const;

    /* Will return true if this class is a superset or equal to other */
    bool SuperSetOf (const EV_BitFieldArray &other) const;
    /* Will return true if this class is a subset or equal to other */
    bool SubSetOf (const EV_BitFieldArray &other) const;

    /* given the last bit, will find the next bit that is set. Will return -1
       once the last bit is found */
    int GetNextBit (int last_bit) const;
    /* will return the number of bits set */
    int NumBitsSet (unsigned int start_bit = 0) const;
    /* converts first max_entries bit fields to corresponding integer numbers */
    int ConvertBitFieldsToNumber (int max_entries, VIntArray &bit_fields, unsigned int start_bit = 0) const;

    void DebugDump (FILE *file = stderr, int indent = 0) const;

private:
    // To avoid the Warning about hiding of PrimitiveArray<int>::operator==(const PrimitiveArray<int>&) const
    int  operator == (const PrimitiveArray<int> &) const;  // Compares data only
    // To avoid the Warning about hiding of PrimitiveArray<int>::operator!=(const PrimitiveArray<int>&) const
    int  operator != (const PrimitiveArray<int> &) const;  // Compares data only
};

// Iterator for EV_BitFieldArray
class EV_BitFieldIterator {
public:
    EV_BitFieldIterator (const EV_BitFieldArray &RefObject);
    ~EV_BitFieldIterator ();
    int Next ();
private:
    const EV_BitFieldArray &ReferenceObject;
    int last_bit;
    bool done_bit;

    EV_BitFieldIterator (const EV_BitFieldIterator &);			// Not implemented
    EV_BitFieldIterator &operator = (const EV_BitFieldIterator &);	// Not implemented
};

#endif
