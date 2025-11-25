#include <PinAttr.hxx>

#ifndef EV_BUFF_HXX
#endif


// Enable the extra code for Array Bounds Check.
#define ARRAY_BOUND_CHECK(x) x


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Definition of Class : evTestChAttr
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// Definition of static variables of class evTestChAttr
const evTestChAttr evTestChAttr::InvalidTestChAttr;

// ---------------------------------------------------------------------------

evTestChAttr::
evTestChAttr ()
{
    Zap ();
}

// ---------------------------------------------------------------------------

evTestChAttr::
evTestChAttr (evAttrFlags f1)
{
    Zap ();
    AddTestChAttr (f1);
}

// ---------------------------------------------------------------------------

evTestChAttr::
evTestChAttr (evAttrFlags f1, evAttrFlags f2)
{
    Zap ();
    AddTestChAttr (f1);
    AddTestChAttr (f2);
}

// ---------------------------------------------------------------------------

evTestChAttr::
evTestChAttr (evAttrFlags f1, evAttrFlags f2, evAttrFlags f3)
{
    Zap ();
    AddTestChAttr (f1);
    AddTestChAttr (f2);
    AddTestChAttr (f3);
}

// ---------------------------------------------------------------------------

evTestChAttr::
evTestChAttr (evAttrFlags f1, evAttrFlags f2, evAttrFlags f3, evAttrFlags f4)
{
    Zap ();
    AddTestChAttr (f1);
    AddTestChAttr (f2);
    AddTestChAttr (f3);
    AddTestChAttr (f4);
}

// ---------------------------------------------------------------------------

void evTestChAttr::
Zap ()
{
    for (int ii = 0; ii < NumEntriesInTestChAttr; ii++) {
	DataStorage [ii] = 0;
    }
}

// ---------------------------------------------------------------------------

evTestChAttr::
evTestChAttr (const evTestChAttr &other)		// Copy constructor
{
    *this = other;
}

// ---------------------------------------------------------------------------

evTestChAttr::
~evTestChAttr ()				// Destructor
{
    // No code at present
}

// ---------------------------------------------------------------------------

evTestChAttr &evTestChAttr::
operator= (const evTestChAttr &other)	// Assignment operator
{
    for (int ii = 0; ii < NumEntriesInTestChAttr; ii++) {
	DataStorage [ii] = other.DataStorage [ii];
    }
    return (*this);
}

// ---------------------------------------------------------------------------

void evTestChAttr::
AddTestChAttr (evAttrFlags f1)
{
    int word_index = ((int) f1) >> STORAGE_TYPE_SHIFT_DIVISOR;
    ARRAY_BOUND_CHECK (if ((word_index >= 0) && (word_index < NumEntriesInTestChAttr))) {
	int bit_offset = ((int) f1) & STORAGE_TYPE_OFFSET_MASK;
	DataStorage[word_index] |= (((STORAGE_TYPE) 0x1) << bit_offset);
    }
}

// ---------------------------------------------------------------------------

// Note: Method evTestChAttr::AddTestChAttr2 () does the same as evTestChAttr::AddTestChAttr ().
//       Instead of using shift operation to set appropriate bits, it uses
//       predefined const values stored in array.
//       During the performance measurement, it was found that shift operation
//       was faster as compared to array operation, hence its been commented out.
// 
// static STORAGE_TYPE set_bit_fields_64bit[] = {
//     0x0000000000000001,     // BIT_0 
//     0x0000000000000002,     // BIT_1 
//     0x0000000000000004,     // BIT_2 
//     0x0000000000000008,     // BIT_3 
//     0x0000000000000010,     // BIT_4 
//     0x0000000000000020,     // BIT_5 
//     0x0000000000000040,     // BIT_6 
//     0x0000000000000080,     // BIT_7 
//     0x0000000000000100,     // BIT_8 
//     0x0000000000000200,     // BIT_9 
//     0x0000000000000400,     // BIT_10
//     0x0000000000000800,     // BIT_11
//     0x0000000000001000,     // BIT_12
//     0x0000000000002000,     // BIT_13
//     0x0000000000004000,     // BIT_14
//     0x0000000000008000,     // BIT_15
//     0x0000000000010000,     // BIT_16
//     0x0000000000020000,     // BIT_17
//     0x0000000000040000,     // BIT_18
//     0x0000000000080000,     // BIT_19
//     0x0000000000100000,     // BIT_20
//     0x0000000000200000,     // BIT_21
//     0x0000000000400000,     // BIT_22
//     0x0000000000800000,     // BIT_23
//     0x0000000001000000,     // BIT_24
//     0x0000000002000000,     // BIT_25
//     0x0000000004000000,     // BIT_26
//     0x0000000008000000,     // BIT_27
//     0x0000000010000000,     // BIT_28
//     0x0000000020000000,     // BIT_29
//     0x0000000040000000,     // BIT_30
//     0x0000000080000000,     // BIT_31
//     0x0000000100000000,     // BIT_32
//     0x0000000200000000,     // BIT_33
//     0x0000000400000000,     // BIT_34
//     0x0000000800000000,     // BIT_35
//     0x0000001000000000,     // BIT_36
//     0x0000002000000000,     // BIT_37
//     0x0000004000000000,     // BIT_38
//     0x0000008000000000,     // BIT_39
//     0x0000010000000000,     // BIT_40
//     0x0000020000000000,     // BIT_41
//     0x0000040000000000,     // BIT_42
//     0x0000080000000000,     // BIT_43
//     0x0000100000000000,     // BIT_44
//     0x0000200000000000,     // BIT_45
//     0x0000400000000000,     // BIT_46
//     0x0000800000000000,     // BIT_47
//     0x0001000000000000,     // BIT_48
//     0x0002000000000000,     // BIT_49
//     0x0004000000000000,     // BIT_50
//     0x0008000000000000,     // BIT_51
//     0x0010000000000000,     // BIT_52
//     0x0020000000000000,     // BIT_53
//     0x0040000000000000,     // BIT_54
//     0x0080000000000000,     // BIT_55
//     0x0100000000000000,     // BIT_56
//     0x0200000000000000,     // BIT_57
//     0x0400000000000000,     // BIT_58
//     0x0800000000000000,     // BIT_59
//     0x1000000000000000,     // BIT_60
//     0x2000000000000000,     // BIT_61
//     0x4000000000000000,     // BIT_62
//     0x8000000000000000      // BIT_63
// };
// 
// void evTestChAttr::
// AddTestChAttr2 (evAttrFlags f1)
// {
//     int word_index = ((int) f1) >> STORAGE_TYPE_SHIFT_DIVISOR;
//     ARRAY_BOUND_CHECK (if ((word_index >= 0) && (word_index < NumEntriesInTestChAttr))) {
// 	int bit_offset = ((int) f1) & STORAGE_TYPE_OFFSET_MASK;
// 	DataStorage[word_index] |= set_bit_fields_64bit[bit_offset];
//     }
// }

// ---------------------------------------------------------------------------

void evTestChAttr::
RemoveTestChAttr (evAttrFlags f1)
{
    int word_index = ((int) f1) >> STORAGE_TYPE_SHIFT_DIVISOR;
    ARRAY_BOUND_CHECK (if ((word_index >= 0) && (word_index < NumEntriesInTestChAttr))) {
	int bit_offset = ((int) f1) & STORAGE_TYPE_OFFSET_MASK;
	DataStorage[word_index] &= ~(((STORAGE_TYPE) 0x1) << bit_offset);
    }
}

// ---------------------------------------------------------------------------

// Note: Method evTestChAttr::RemoveTestChAttr2 () does the same as evTestChAttr::RemoveTestChAttr ().
//       Instead of using shift operation to reset appropriate bits, it uses
//       predefined const values stored in array.
//       During the performance measurement, it was found that shift operation
//       was faster as compared to array operation, hence its been commented out.
// 
// static STORAGE_TYPE reset_bit_fields_64bit[] = {
//     0xfffffffffffffffe,     // BIT_0 
//     0xfffffffffffffffd,     // BIT_1 
//     0xfffffffffffffffb,     // BIT_2 
//     0xfffffffffffffff7,     // BIT_3 
//     0xffffffffffffffef,     // BIT_4 
//     0xffffffffffffffdf,     // BIT_5 
//     0xffffffffffffffbf,     // BIT_6 
//     0xffffffffffffff7f,     // BIT_7 
//     0xfffffffffffffeff,     // BIT_8 
//     0xfffffffffffffdff,     // BIT_9 
//     0xfffffffffffffbff,     // BIT_10
//     0xfffffffffffff7ff,     // BIT_11
//     0xffffffffffffefff,     // BIT_12
//     0xffffffffffffdfff,     // BIT_13
//     0xffffffffffffbfff,     // BIT_14
//     0xffffffffffff7fff,     // BIT_15
//     0xfffffffffffeffff,     // BIT_16
//     0xfffffffffffdffff,     // BIT_17
//     0xfffffffffffbffff,     // BIT_18
//     0xfffffffffff7ffff,     // BIT_19
//     0xffffffffffefffff,     // BIT_20
//     0xffffffffffdfffff,     // BIT_21
//     0xffffffffffbfffff,     // BIT_22
//     0xffffffffff7fffff,     // BIT_23
//     0xfffffffffeffffff,     // BIT_24
//     0xfffffffffdffffff,     // BIT_25
//     0xfffffffffbffffff,     // BIT_26
//     0xfffffffff7ffffff,     // BIT_27
//     0xffffffffefffffff,     // BIT_28
//     0xffffffffdfffffff,     // BIT_29
//     0xffffffffbfffffff,     // BIT_30
//     0xffffffff7fffffff,     // BIT_31
//     0xfffffffeffffffff,     // BIT_32
//     0xfffffffdffffffff,     // BIT_33
//     0xfffffffbffffffff,     // BIT_34
//     0xfffffff7ffffffff,     // BIT_35
//     0xffffffefffffffff,     // BIT_36
//     0xffffffdfffffffff,     // BIT_37
//     0xffffffbfffffffff,     // BIT_38
//     0xffffff7fffffffff,     // BIT_39
//     0xfffffeffffffffff,     // BIT_40
//     0xfffffdffffffffff,     // BIT_41
//     0xfffffbffffffffff,     // BIT_42
//     0xfffff7ffffffffff,     // BIT_43
//     0xffffefffffffffff,     // BIT_44
//     0xffffdfffffffffff,     // BIT_45
//     0xffffbfffffffffff,     // BIT_46
//     0xffff7fffffffffff,     // BIT_47
//     0xfffeffffffffffff,     // BIT_48
//     0xfffdffffffffffff,     // BIT_49
//     0xfffbffffffffffff,     // BIT_50
//     0xfff7ffffffffffff,     // BIT_51
//     0xffefffffffffffff,     // BIT_52
//     0xffdfffffffffffff,     // BIT_53
//     0xffbfffffffffffff,     // BIT_54
//     0xff7fffffffffffff,     // BIT_55
//     0xfeffffffffffffff,     // BIT_56
//     0xfdffffffffffffff,     // BIT_57
//     0xfbffffffffffffff,     // BIT_58
//     0xf7ffffffffffffff,     // BIT_59
//     0xefffffffffffffff,     // BIT_60
//     0xdfffffffffffffff,     // BIT_61
//     0xbfffffffffffffff,     // BIT_62
//     0x7fffffffffffffff      // BIT_63
// };
// 
// void evTestChAttr::
// RemoveTestChAttr2 (evAttrFlags f1)
// {
//     int word_index = ((int) f1) >> STORAGE_TYPE_SHIFT_DIVISOR;
//     ARRAY_BOUND_CHECK (if ((word_index >= 0) && (word_index < NumEntriesInTestChAttr))) {
// 	int bit_offset = ((int) f1) & STORAGE_TYPE_OFFSET_MASK;
// 	DataStorage[word_index] &= reset_bit_fields_64bit[bit_offset];
//     }
// }

// ---------------------------------------------------------------------------

bool evTestChAttr::
IsAttrFlagSet (evAttrFlags f1) const
{
    bool result = false;
    int word_index = ((int) f1) >> STORAGE_TYPE_SHIFT_DIVISOR;
    ARRAY_BOUND_CHECK (if ((word_index >= 0) && (word_index < NumEntriesInTestChAttr))) {
	int bit_offset = ((int) f1) & STORAGE_TYPE_OFFSET_MASK;
	result = ((DataStorage[word_index] & (((STORAGE_TYPE) 0x1) << bit_offset)) != 0) ? true : false;
    }
    return (result);
}

// ---------------------------------------------------------------------------

// Note: Method evTestChAttr::IsAttrFlagSet2 () does the same as evTestChAttr::IsAttrFlagSet ().
//       Instead of using shift operation to check appropriate bits, it uses
//       predefined const values stored in array.
//       During the performance measurement, it was found that shift operation
//       was faster as compared to array operation, hence its been commented out.
// 
// bool evTestChAttr::
// IsAttrFlagSet2 (evAttrFlags f1) const
// {
//     bool result = false;
//     int word_index = ((int) f1) >> STORAGE_TYPE_SHIFT_DIVISOR;
//     ARRAY_BOUND_CHECK (if ((word_index >= 0) && (word_index < NumEntriesInTestChAttr))) {
// 	int bit_offset = ((int) f1) & STORAGE_TYPE_OFFSET_MASK;
// 	result = ((DataStorage[word_index] & set_bit_fields_64bit[bit_offset]) != 0) ? true : false;
//     }
//     return (result);
// }

// ---------------------------------------------------------------------------

bool evTestChAttr::
IsAnyAttrFlagSet (const evTestChAttr &other) const
{
    for (int ii = 0; ii < NumEntriesInTestChAttr; ii++) {
	if ((DataStorage[ii] & other.DataStorage[ii]) != 0) {
	    return (true);
	}
    }
    return (false);
}

// ---------------------------------------------------------------------------

bool evTestChAttr::
IsAllAttrFlagSet (const evTestChAttr &other) const
{
    for (int ii = 0; ii < NumEntriesInTestChAttr; ii++) {
	if ((DataStorage[ii] & other.DataStorage[ii]) != other.DataStorage[ii]) {
	    return (false);
	}
    }
    return (true);
}

// ---------------------------------------------------------------------------

bool evTestChAttr::
IsNoneAttrFlagSet (const evTestChAttr &other) const
{
    for (int ii = 0; ii < NumEntriesInTestChAttr; ii++) {
	if ((DataStorage[ii] & other.DataStorage[ii]) != 0) {
	    return (false);
	}
    }
    return (true);
}

// ---------------------------------------------------------------------------

bool evTestChAttr::
HasMixedPECAttr () const
{
    int pec_attr_count = 0;
    for (int ii = (int)evAttr_PECAttr_First; ii <= (int)evAttr_PECAttr_Last; ii++) {
	if (IsAttrFlagSet ((evAttrFlags) ii) == true) {
	    pec_attr_count++;
	    if (pec_attr_count > 1) {
		return (true);	// Fouond more than one PEC type attribute set
	    }
	}
    }
    return (false);
}

// ---------------------------------------------------------------------------

evTestChAttr &evTestChAttr::
operator|= (evAttrFlags f1)
{
    AddTestChAttr (f1);
    return (*this);
}

// ---------------------------------------------------------------------------

evTestChAttr &evTestChAttr::
operator&= (evAttrFlags f1)
{
    bool had_f1_set = IsAttrFlagSet (f1);
    Zap ();
    if (had_f1_set) {
	AddTestChAttr (f1);
    }
    return (*this);
}

// ---------------------------------------------------------------------------

evTestChAttr &evTestChAttr::
operator+= (evAttrFlags f1)
{
    AddTestChAttr (f1);
    return (*this);
}

// ---------------------------------------------------------------------------

evTestChAttr &evTestChAttr::
operator-= (evAttrFlags f1)
{
    RemoveTestChAttr (f1);
    return (*this);
}

// ---------------------------------------------------------------------------

evTestChAttr &evTestChAttr::
operator|= (const evTestChAttr &other)
{
    for (int ii = 0; ii < NumEntriesInTestChAttr; ii++) {
	DataStorage[ii] |= other.DataStorage[ii];
    }
    return (*this);
}

// ---------------------------------------------------------------------------

evTestChAttr &evTestChAttr::
operator&= (const evTestChAttr &other)
{
    for (int ii = 0; ii < NumEntriesInTestChAttr; ii++) {
	DataStorage[ii] &= other.DataStorage[ii];
    }
    return (*this);
}

// ---------------------------------------------------------------------------

evTestChAttr &evTestChAttr::
operator+= (const evTestChAttr &other)
{
    for (int ii = 0; ii < NumEntriesInTestChAttr; ii++) {
	DataStorage[ii] |= other.DataStorage[ii];
    }
    return (*this);
}

// ---------------------------------------------------------------------------

evTestChAttr &evTestChAttr::
operator-= (const evTestChAttr &other)
{
    for (int ii = 0; ii < NumEntriesInTestChAttr; ii++) {
	DataStorage[ii] &= ~(other.DataStorage[ii]);
    }
    return (*this);
}

// ---------------------------------------------------------------------------

bool evTestChAttr::
operator== (const evTestChAttr &other) const
{
    for (int ii = 0; ii < NumEntriesInTestChAttr; ii++) {
	if (DataStorage[ii] != other.DataStorage[ii]) {
	    return (false);
	}
    }
    return (true);
}

// ---------------------------------------------------------------------------

bool evTestChAttr::
operator!= (const evTestChAttr &other) const
{
    for (int ii = 0; ii < NumEntriesInTestChAttr; ii++) {
	if (DataStorage[ii] != other.DataStorage[ii]) {
	    return (true);
	}
    }
    return (false);
}

// ---------------------------------------------------------------------------

struct EV_PinAttrBoardNameStruct {
    evAttrFlags BoardEnumBit;
    const char *BoardName;
} EV_PinAttrBoardNames[] = {
    { evAttr_PECFX, "FX1"  },
    { evAttr_PECHV, "FXHV" },
    { evAttr_PECHS, "FXHS" },
    { evAttr_PECHD, "FX2"  }
};
const int EV_NumPinAttrBoardNames = sizeof (EV_PinAttrBoardNames) / sizeof (struct EV_PinAttrBoardNameStruct);

// ---------------------------------------------------------------------------

// Note: Use union data_converter in order to ensure that evTestChAttr::DebugDump ()
//       gives the same output on both Solaris as well as Linux nodes. And also
//       it works the same whether 32-bit or 64-bit storage is used.

#include <byteswap.h>

union data_converter {
    STORAGE_TYPE full_data;
    struct {
	BITFIELD2(
	    STORAGE_TYPE_HALF upper,
	    STORAGE_TYPE_HALF lower
	)
    } half_data;
};

void evTestChAttr::
DebugDump (FILE *file, int /* indent */) const
{
    fprintf (file, "evTestChAttr (this = %p) DataStorage: ", this);
    for (int ii = (NumEntriesInTestChAttr - 1); ii >= 0; ii--) {
	data_converter converter;
	converter.full_data = DataStorage[ii];
	fprintf (file, "0x%0x%0x", converter.half_data.upper, converter.half_data.lower);
	if (ii > 0) {
	    fprintf (file, " ");
	}
    }
    fprintf (file, "\n");
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Definition of Class : evTestChAttrArray
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

evTestChAttrArray::
evTestChAttrArray (int step, int start)
    : FLAT_ARRAY (BASE_SHARED_SHMINFO, sizeof (evTestChAttr), step, start)
{
}

// ---------------------------------------------------------------------------

evTestChAttrArray::
~evTestChAttrArray ()
{
    // No code at present
}

// ---------------------------------------------------------------------------

evTestChAttr *evTestChAttrArray::
operator[] (int index)
{
    evTestChAttr *return_value = NULL;
    PreSize (index);
    return_value = (GetArray () + index);
    return (return_value);
}

// ---------------------------------------------------------------------------

evTestChAttr *evTestChAttrArray::
operator[] (int index) const
{
    evTestChAttr *return_value = NULL;
    if ((index >= 0) && (index < GetSize ())) {
	return_value = (GetArray () + index);
    }
    return (return_value);
}

// ---------------------------------------------------------------------------

evTestChAttr *evTestChAttrArray::
GetArray () const
{
    return (evTestChAttr *)(FLAT_ARRAY::GetArray ());
}

// ---------------------------------------------------------------------------

void evTestChAttrArray::
DebugDump (FILE *file, int indent) const
{
    fprintf (file, "%sDebugDump of evTestChAttrArray (this = %p)\n", EV_NS(ev_Indent (indent)), this);
    int NumElements = LargestDefined () + 1;
    for (int index = 0; index < NumElements; index++) {
	evTestChAttr *TestChAttrPtr = (*this)[index];
	if (TestChAttrPtr != NULL) {
	    fprintf (file, "%s[%4d] : ", EV_NS(ev_Indent (indent + 1)), index);
	    TestChAttrPtr -> DebugDump (file, indent + 1);
	}
    }
    fprintf (file, "%sDone with DebugDump of evTestChAttrArray (this = %p)\n", EV_NS(ev_Indent (indent)), this);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Definition of Class : evTestChAttrFilter
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// Definition of static variables of class evTestChAttrFilter
int        evTestChAttrFilter::StackIndex = -1;		// -1 indicates empty stack
VFlatArray evTestChAttrFilter::TestChAttrFilterStack (sizeof (evTestChAttr), 10, 10);
VIntArray  evTestChAttrFilter::TestChAttrModeStack (evAttrFilterInvalid, 10, 10);

// ---------------------------------------------------------------------------

evTestChAttrFilter::
evTestChAttrFilter (evAttrFlags f1, evTestChAttrFilterMode TestChAttrFilterMode)
{
    StackIndex++;	// Push new data on stack
    evTestChAttr &StackTestChAttr = (evTestChAttr &)(TestChAttrFilterStack[StackIndex]);
    StackTestChAttr.Zap ();
    StackTestChAttr.AddTestChAttr (f1);
    TestChAttrModeStack[StackIndex] = (int)TestChAttrFilterMode;
    StackIndex++;	// Push evAttrFilterInvalid as second filter (as only first filter is to be used)
    TestChAttrModeStack[StackIndex] = (int)evAttrFilterInvalid;
}

// ---------------------------------------------------------------------------

evTestChAttrFilter::
evTestChAttrFilter (evAttrFlags f1, evTestChAttrFilterMode TestChAttrFilterMode1, evAttrFlags f2, evTestChAttrFilterMode TestChAttrFilterMode2)
{
    StackIndex++;	// Push new data on stack
    evTestChAttr &StackTestChAttr1 = (evTestChAttr &)(TestChAttrFilterStack[StackIndex]);
    StackTestChAttr1.Zap ();
    StackTestChAttr1.AddTestChAttr (f1);
    TestChAttrModeStack[StackIndex] = (int)TestChAttrFilterMode1;
    StackIndex++;	// Push new data on stack
    evTestChAttr &StackTestChAttr2 = (evTestChAttr &)(TestChAttrFilterStack[StackIndex]);
    StackTestChAttr2.Zap ();
    StackTestChAttr2.AddTestChAttr (f2);
    TestChAttrModeStack[StackIndex] = (int)TestChAttrFilterMode2;
}

// ---------------------------------------------------------------------------

evTestChAttrFilter::
evTestChAttrFilter (evAttrFlags f1, evAttrFlags f2, evTestChAttrFilterMode TestChAttrFilterMode)
{
    StackIndex++;	// Push new data on stack
    evTestChAttr &StackTestChAttr = (evTestChAttr &)(TestChAttrFilterStack[StackIndex]);
    StackTestChAttr.Zap ();
    StackTestChAttr.AddTestChAttr (f1);
    StackTestChAttr.AddTestChAttr (f2);
    TestChAttrModeStack[StackIndex] = (int)TestChAttrFilterMode;
    StackIndex++;	// Push evAttrFilterInvalid as second filter (as only first filter is to be used)
    TestChAttrModeStack[StackIndex] = (int)evAttrFilterInvalid;
}

// ---------------------------------------------------------------------------

evTestChAttrFilter::
evTestChAttrFilter (evAttrFlags f1, evAttrFlags f2, evAttrFlags f3, evTestChAttrFilterMode TestChAttrFilterMode)
{
    StackIndex++;	// Push new data on stack
    evTestChAttr &StackTestChAttr = (evTestChAttr &)(TestChAttrFilterStack[StackIndex]);
    StackTestChAttr.Zap ();
    StackTestChAttr.AddTestChAttr (f1);
    StackTestChAttr.AddTestChAttr (f2);
    StackTestChAttr.AddTestChAttr (f3);
    TestChAttrModeStack[StackIndex] = (int)TestChAttrFilterMode;
    StackIndex++;	// Push evAttrFilterInvalid as second filter (as only first filter is to be used)
    TestChAttrModeStack[StackIndex] = (int)evAttrFilterInvalid;
}

// ---------------------------------------------------------------------------

evTestChAttrFilter::
evTestChAttrFilter (evAttrFlags f1, evAttrFlags f2, evAttrFlags f3, evAttrFlags f4, evTestChAttrFilterMode TestChAttrFilterMode)
{
    StackIndex++;	// Push new data on stack
    evTestChAttr &StackTestChAttr = (evTestChAttr &)(TestChAttrFilterStack[StackIndex]);
    StackTestChAttr.Zap ();
    StackTestChAttr.AddTestChAttr (f1);
    StackTestChAttr.AddTestChAttr (f2);
    StackTestChAttr.AddTestChAttr (f3);
    StackTestChAttr.AddTestChAttr (f4);
    TestChAttrModeStack[StackIndex] = (int)TestChAttrFilterMode;
    StackIndex++;	// Push evAttrFilterInvalid as second filter (as only first filter is to be used)
    TestChAttrModeStack[StackIndex] = (int)evAttrFilterInvalid;
}

// ---------------------------------------------------------------------------

evTestChAttrFilter::
evTestChAttrFilter (evTestChAttr &TestChAttr, evTestChAttrFilterMode TestChAttrFilterMode)
{
    StackIndex++;	// Push new data on stack
    evTestChAttr &StackTestChAttr = (evTestChAttr &)(TestChAttrFilterStack[StackIndex]);
    StackTestChAttr = TestChAttr;
    TestChAttrModeStack[StackIndex] = (int)TestChAttrFilterMode;
    StackIndex++;	// Push evAttrFilterInvalid as second filter (as only first filter is to be used)
    TestChAttrModeStack[StackIndex] = (int)evAttrFilterInvalid;
}

// ---------------------------------------------------------------------------

evTestChAttrFilter::
evTestChAttrFilter (evTestChAttr &TestChAttr1, evTestChAttrFilterMode TestChAttrFilterMode1, evTestChAttr &TestChAttr2, evTestChAttrFilterMode TestChAttrFilterMode2)
{
    StackIndex++;	// Push new data on stack
    evTestChAttr &StackTestChAttr1 = (evTestChAttr &)(TestChAttrFilterStack[StackIndex]);
    StackTestChAttr1 = TestChAttr1;
    TestChAttrModeStack[StackIndex] = (int)TestChAttrFilterMode1;
    StackIndex++;	// Push new data on stack
    evTestChAttr &StackTestChAttr2 = (evTestChAttr &)(TestChAttrFilterStack[StackIndex]);
    StackTestChAttr2 = TestChAttr2;
    TestChAttrModeStack[StackIndex] = (int)TestChAttrFilterMode2;
}

// ---------------------------------------------------------------------------

evTestChAttrFilter::
evTestChAttrFilter (evTestChAttr *TestChAttrPtr, evTestChAttrFilterMode TestChAttrFilterMode)
{
    StackIndex++;	// Push new data on stack
    evTestChAttr &StackTestChAttr = (evTestChAttr &)(TestChAttrFilterStack[StackIndex]);
    if (TestChAttrPtr != NULL) {
	StackTestChAttr = (*TestChAttrPtr);
    }
    else {
	StackTestChAttr.Zap ();
    }
    TestChAttrModeStack[StackIndex] = (int)TestChAttrFilterMode;
    StackIndex++;	// Push evAttrFilterInvalid as second filter (as only first filter is to be used)
    TestChAttrModeStack[StackIndex] = (int)evAttrFilterInvalid;
}

// ---------------------------------------------------------------------------

evTestChAttrFilter::
~evTestChAttrFilter ()
{
    if (StackIndex >= 1) {
	StackIndex--;	// Pop data from stack
	StackIndex--;	// Pop data from stack
    }
}

// ---------------------------------------------------------------------------

int evTestChAttrFilter::
CheckFilterAttr (int channel)
{
    int filtered_channel = channel;	// by default return channel
    if (StackIndex >= 1) {
	evTestChAttr *TestChAttrPtr = GetAttrForTesterCh (channel);	// Defined in $ms/rtus/STSupport.cxx
	if (TestChAttrPtr != NULL) {
	    for (int filter_depth = 1; ((filter_depth >= 0) && (filtered_channel != TR_NULL_PIN)); filter_depth--) {
		evTestChAttrFilterMode currentFilterMode = (evTestChAttrFilterMode)(TestChAttrModeStack[StackIndex - filter_depth]);
		if (currentFilterMode != evAttrFilterInvalid) {
		    evTestChAttr &currentFilterAttr = (evTestChAttr &)(TestChAttrFilterStack[StackIndex - filter_depth]);
		    switch (currentFilterMode) {
			case evAttrFilterMatchesAny: {
			    if (TestChAttrPtr -> IsAnyAttrFlagSet (currentFilterAttr) == false) {
				filtered_channel = TR_NULL_PIN;
			    }
			}
			break;
			case evAttrFilterMatchesAll: {
			    if (TestChAttrPtr -> IsAllAttrFlagSet (currentFilterAttr) == false) {
				filtered_channel = TR_NULL_PIN;
			    }
			}
			break;
			case evAttrFilterMatchesNone: {
			    if (TestChAttrPtr -> IsNoneAttrFlagSet (currentFilterAttr) == false) {
				filtered_channel = TR_NULL_PIN;
			    }
			}
			break;
			default:
			break;
		    } // switch (currentFilterMode)
		} // if (currentFilterMode != evAttrFilterInvalid)
	    } // for (int filter_depth = 1; ...)
	} // if (TestChAttrPtr != NULL)
    } // if (StackIndex >= 1)
    return (filtered_channel);
} // evTestChAttrFilter::CheckFilterAttr ()

// ---------------------------------------------------------------------------

bool evTestChAttrFilter::
IsFilterAttrSet ()
{
    return ((StackIndex >= 1) ? true : false);
}

// ---------------------------------------------------------------------------

bool evTestChAttrFilter::
ForceSetTestChAttrFilter (evTestChAttr &TestChAttr, evTestChAttrFilterMode TestChAttrFilterMode)
{
    StackIndex++;	// Force Push new data on stack
    evTestChAttr &StackTestChAttr = (evTestChAttr &)(TestChAttrFilterStack[StackIndex]);
    StackTestChAttr = TestChAttr;
    TestChAttrModeStack[StackIndex] = (int)TestChAttrFilterMode;
    StackIndex++;	// Push evAttrFilterInvalid as second filter (as only first filter is to be used)
    TestChAttrModeStack[StackIndex] = (int)evAttrFilterInvalid;
    return (true);
}

// ---------------------------------------------------------------------------

bool evTestChAttrFilter::
ForceSetTestChAttrFilter (evTestChAttr &TestChAttr1, evTestChAttrFilterMode TestChAttrFilterMode1, evTestChAttr &TestChAttr2, evTestChAttrFilterMode TestChAttrFilterMode2)
{
    StackIndex++;	// Force Push new data on stack
    evTestChAttr &StackTestChAttr1 = (evTestChAttr &)(TestChAttrFilterStack[StackIndex]);
    StackTestChAttr1 = TestChAttr1;
    TestChAttrModeStack[StackIndex] = (int)TestChAttrFilterMode1;
    StackIndex++;	// Force Push new data on stack
    evTestChAttr &StackTestChAttr2 = (evTestChAttr &)(TestChAttrFilterStack[StackIndex]);
    StackTestChAttr2 = TestChAttr2;
    TestChAttrModeStack[StackIndex] = (int)TestChAttrFilterMode2;
    return (true);
}

// ---------------------------------------------------------------------------

bool evTestChAttrFilter::
ForceResetTestChAttrFilter (evTestChAttr &TestChAttr, evTestChAttrFilterMode TestChAttrFilterMode)
{
    bool return_status = false;
    if (StackIndex >= 1) {
	evTestChAttr &StackTestChAttr = (evTestChAttr &)(TestChAttrFilterStack[StackIndex - 1]);
	// Validate that we are resetting the TestChAttrFilter which we know we had set earlier
	if ((StackTestChAttr == TestChAttr) && (TestChAttrModeStack[StackIndex - 1] == (int)TestChAttrFilterMode)) {
	    return_status = true;
	    StackIndex--;	// Pop data from stack
	    StackIndex--;	// Pop data from stack
	}
    }
    return (return_status);
}

// ---------------------------------------------------------------------------

bool evTestChAttrFilter::
ForceResetTestChAttrFilter (evTestChAttr &TestChAttr1, evTestChAttrFilterMode TestChAttrFilterMode1, evTestChAttr &TestChAttr2, evTestChAttrFilterMode TestChAttrFilterMode2)
{
    bool return_status = false;
    if (StackIndex >= 1) {
	evTestChAttr &StackTestChAttr1 = (evTestChAttr &)(TestChAttrFilterStack[StackIndex - 1]);
	evTestChAttr &StackTestChAttr2 = (evTestChAttr &)(TestChAttrFilterStack[StackIndex]);
	// Validate that we are resetting the TestChAttrFilter which we know we had set earlier
	if ((StackTestChAttr1 == TestChAttr1) && (TestChAttrModeStack[StackIndex - 1] == (int)TestChAttrFilterMode1) &&
	    (StackTestChAttr2 == TestChAttr2) && (TestChAttrModeStack[StackIndex] == (int)TestChAttrFilterMode2)) {
	    return_status = true;
	    StackIndex--;	// Pop data from stack
	    StackIndex--;	// Pop data from stack
	}
    }
    return (return_status);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Definition of Class : EV_PinAttrSites
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

EV_PinAttrSites::
EV_PinAttrSites () :
    BaseSharedObject (),
    PinAttribute (),
    Sites ()
{
    // No code at present
}

// ---------------------------------------------------------------------------

EV_PinAttrSites::
EV_PinAttrSites (const evTestChAttr &attr, ev_SiteNumber site) :
    BaseSharedObject (),
    PinAttribute (attr),
    Sites (site)
{
    // No code at present
}

// ---------------------------------------------------------------------------

EV_PinAttrSites::
~EV_PinAttrSites ()
{
    // No code at present
}

// ---------------------------------------------------------------------------

void EV_PinAttrSites::
AddSites (ev_SiteNumber site)
{
    Sites.AddSite (site);
}

// ---------------------------------------------------------------------------

const evTestChAttr &EV_PinAttrSites::
GetPinAttribute () const
{
    return (PinAttribute);
}

// ---------------------------------------------------------------------------

const ev_SiteInfo &EV_PinAttrSites::
GetSites () const
{
    return (Sites);
}

// ---------------------------------------------------------------------------

void EV_PinAttrSites::
DebugDump (FILE *file, int indent) const
{
    fprintf (file, "%sPinAttribute:\n", EV_NS(ev_Indent (indent)));
    // since evTestChAttr::DebugDump () does not add starting indentation
    fprintf (file, "%s", EV_NS(ev_Indent (indent + 1)));
    PinAttribute.DebugDump (file, indent + 1);
    fprintf (file, "%sSites:\n", EV_NS(ev_Indent (indent)));
    Sites.DebugDump (file, indent + 1);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Definition of Class : EV_PinAttr2dArray
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

EV_PinAttr2dArray::
EV_PinAttr2dArray (int step, int start) :
    TestChAttr_2d_array (BASE_SHMINFO, /* a_step = */ step, /* a_start = */ start)
{
    // No code at present
}

// ---------------------------------------------------------------------------

EV_PinAttr2dArray::
~EV_PinAttr2dArray ()
{
    Zap ();
}

// ---------------------------------------------------------------------------

// returns composite evTestChAttr of given Pgid for sites defined in site_info
evTestChAttr EV_PinAttr2dArray::
GetPinAttr (int PgidIndex, const ev_SiteInfo &site_info)
{
    evTestChAttr ComositePinAttr;
    int row_index = PgidIndex;
    int NumElements = TestChAttr_2d_array[row_index].LargestDefined () + 1;
    for (int col_index = 0; col_index < NumElements; col_index++) {
	EV_PinAttrSites *PinAttrSiteObjPtr = (EV_PinAttrSites *)((TestChAttr_2d_array[row_index][col_index]).dref ());
	if (PinAttrSiteObjPtr != NULL) {
	    if (PinAttrSiteObjPtr -> GetSites ().HasIntersection (site_info) == TRUE) {
		ComositePinAttr |= PinAttrSiteObjPtr -> GetPinAttribute ();
	    }
	}
    }
    return (ComositePinAttr);
}

// ---------------------------------------------------------------------------

// returns PinAttr of given Pgid for given site
evTestChAttr EV_PinAttr2dArray::
GetPinAttr (int PgidIndex, ev_SiteNumber site)
{
    evTestChAttr ComositePinAttr;
    int row_index = PgidIndex;
    int NumElements = TestChAttr_2d_array[row_index].LargestDefined () + 1;
    for (int col_index = 0; col_index < NumElements; col_index++) {
	EV_PinAttrSites *PinAttrSiteObjPtr = (EV_PinAttrSites *)((TestChAttr_2d_array[row_index][col_index]).dref ());
	if (PinAttrSiteObjPtr != NULL) {
	    if (PinAttrSiteObjPtr -> GetSites ().IsSiteSet (site) == TRUE) {
		ComositePinAttr |= PinAttrSiteObjPtr -> GetPinAttribute ();
	    }
	}
    }
    return (ComositePinAttr);
}

// ---------------------------------------------------------------------------

bool EV_PinAttr2dArray::
HasMixedPECAttr (int PgidIndex, const ev_SiteInfo &site_info)
{
    int row_index = PgidIndex;
    int NumElements = TestChAttr_2d_array[row_index].LargestDefined () + 1;
    // OR the PinAttr from all the elements which matches site_info
    evTestChAttr TestChAttrForSiteInfo;
    for (int col_index = 0; col_index < NumElements; col_index++) {
	EV_PinAttrSites *PinAttrSiteObjPtr = (EV_PinAttrSites *)((TestChAttr_2d_array[row_index][col_index]).dref ());
	if (PinAttrSiteObjPtr != NULL) {
	    if (PinAttrSiteObjPtr -> GetSites ().HasIntersection (site_info) == TRUE) {
		TestChAttrForSiteInfo += PinAttrSiteObjPtr -> GetPinAttribute ();
	    }
	}
    }
    // Check on the OR'ed PinAttr whether it has MixAttr or not
    if (TestChAttrForSiteInfo.HasMixedPECAttr () == true) {
	return (true);
    }
    return (false);
}

// ---------------------------------------------------------------------------

bool EV_PinAttr2dArray::
HasMixedPECAttr (int PgidIndex, ev_SiteNumber site)
{
    int row_index = PgidIndex;
    int NumElements = TestChAttr_2d_array[row_index].LargestDefined () + 1;
    // OR the PinAttr from all the elements which matches site
    evTestChAttr TestChAttrForSite;
    for (int col_index = 0; col_index < NumElements; col_index++) {
	EV_PinAttrSites *PinAttrSiteObjPtr = (EV_PinAttrSites *)((TestChAttr_2d_array[row_index][col_index]).dref ());
	if (PinAttrSiteObjPtr != NULL) {
	    if (PinAttrSiteObjPtr -> GetSites ().IsSiteSet (site) == TRUE) {
		TestChAttrForSite += PinAttrSiteObjPtr -> GetPinAttribute ();
	    }
	}
    }
    // Check on the OR'ed PinAttr whether it has MixAttr or not
    if (TestChAttrForSite.HasMixedPECAttr () == true) {
	return (true);
    }
    return (false);
}

// ---------------------------------------------------------------------------

bool EV_PinAttr2dArray::
HasPinAttr (int PgidIndex, evAttrFlags flag, const ev_SiteInfo &site_info)
{
    int row_index = PgidIndex;
    int NumElements = TestChAttr_2d_array[row_index].LargestDefined () + 1;
    for (int col_index = 0; col_index < NumElements; col_index++) {
	EV_PinAttrSites *PinAttrSiteObjPtr = (EV_PinAttrSites *)((TestChAttr_2d_array[row_index][col_index]).dref ());
	if (PinAttrSiteObjPtr != NULL) {
	    if (PinAttrSiteObjPtr -> GetSites ().HasIntersection (site_info) == TRUE) {
		if ((PinAttrSiteObjPtr -> GetPinAttribute ()).IsAttrFlagSet (flag) == true) {
		    return (true);
		}
	    }
	}
    }
    return (false);
}

// ---------------------------------------------------------------------------

bool EV_PinAttr2dArray::
HasPinAttr (int PgidIndex, evAttrFlags flag, ev_SiteNumber site)
{
    int row_index = PgidIndex;
    int NumElements = TestChAttr_2d_array[row_index].LargestDefined () + 1;
    for (int col_index = 0; col_index < NumElements; col_index++) {
	EV_PinAttrSites *PinAttrSiteObjPtr = (EV_PinAttrSites *)((TestChAttr_2d_array[row_index][col_index]).dref ());
	if (PinAttrSiteObjPtr != NULL) {
	    if (PinAttrSiteObjPtr -> GetSites ().IsSiteSet (site) == TRUE) {
		if ((PinAttrSiteObjPtr -> GetPinAttribute ()).IsAttrFlagSet (flag) == true) {
		    return (true);
		}
		return (false);
	    }
	}
    }
    return (false);
}

// ---------------------------------------------------------------------------

// Add the PinAttr of given Pgid, Site
void EV_PinAttr2dArray::
AddPinAttr (int PgidIndex, const evTestChAttr &pin_attr, ev_SiteNumber site)
{
    int row_index = PgidIndex;
    bool added_pin_attr = false;
    // Compare the pin_attr with exiting definitions and if found, add site to it
    int NumElements = TestChAttr_2d_array[row_index].LargestDefined () + 1;
    for (int col_index = 0; col_index < NumElements; col_index++) {
	EV_PinAttrSites *PinAttrSiteObjPtr = (EV_PinAttrSites *)((TestChAttr_2d_array[row_index][col_index]).dref ());
	if (PinAttrSiteObjPtr != NULL) {
	    if (PinAttrSiteObjPtr -> GetPinAttribute () == pin_attr) {
		added_pin_attr = true;
		if (PinAttrSiteObjPtr -> GetSites ().IsSiteSet (site) == FALSE) {
		    PinAttrSiteObjPtr -> AddSites (site);
		}
	    }
	}
    }
    // If not found in existing definitions, create a new one
    if (added_pin_attr == false) {
	EV_PinAttrSites *PinAttrSiteObjPtr = new(BASE_SHMINFO) EV_PinAttrSites (pin_attr, site);
	if (PinAttrSiteObjPtr != NULL) {
	    TestChAttr_2d_array[row_index][NumElements] = PinAttrSiteObjPtr;
	}
    }
}

// ---------------------------------------------------------------------------

// Reset all the PinAttr of given Pgid
void EV_PinAttr2dArray::
Zap (int PgidIndex)
{
    int row_index = PgidIndex;
    int NumElements = TestChAttr_2d_array[row_index].LargestDefined () + 1;
    for (int col_index = 0; col_index < NumElements; col_index++) {
	EV_PinAttrSites *PinAttrSiteObjPtr = (EV_PinAttrSites *)((TestChAttr_2d_array[row_index][col_index]).dref ());
	if (PinAttrSiteObjPtr != NULL) {
	    delete PinAttrSiteObjPtr;
	    PinAttrSiteObjPtr = NULL;
	    TestChAttr_2d_array[row_index][col_index].SetNull ();
	}
    }
}

// ---------------------------------------------------------------------------

// Reset all PinAttr for all Pgid(s)
void EV_PinAttr2dArray::
Zap ()
{
    int LargestPin = TestChAttr_2d_array.LargestDefined () + 1;
    for (int row_index = 0; row_index < LargestPin; row_index++) {
	int NumElements = TestChAttr_2d_array[row_index].LargestDefined () + 1;
	for (int col_index = 0; col_index < NumElements; col_index++) {
	    EV_PinAttrSites *PinAttrSiteObjPtr = (EV_PinAttrSites *)((TestChAttr_2d_array[row_index][col_index]).dref ());
	    if (PinAttrSiteObjPtr != NULL) {
		delete PinAttrSiteObjPtr;
		PinAttrSiteObjPtr = NULL;
		TestChAttr_2d_array[row_index][col_index].SetNull ();
	    }
	}
    }
}

// ---------------------------------------------------------------------------

void EV_PinAttr2dArray::
DebugDump (FILE *file, int indent, int offset) const
{
    fprintf (file, "%sDebugDump of EV_PinAttr2dArray (this = %p)\n", EV_NS(ev_Indent (indent)), this);
    int LargestPin = TestChAttr_2d_array.LargestDefined () + 1;
    for (int row_index = 0; row_index < LargestPin; row_index++) {
	int NumElements = TestChAttr_2d_array[row_index].LargestDefined () + 1;
	for (int col_index = 0; col_index < NumElements; col_index++) {
	    EV_PinAttrSites *PinAttrSiteObjPtr = (EV_PinAttrSites *)((TestChAttr_2d_array[row_index][col_index]).dref ());
	    if (PinAttrSiteObjPtr != NULL) {
		fprintf (file, "%s[%5d][%2d]:\n", EV_NS(ev_Indent (indent)), (row_index + offset), col_index);
		PinAttrSiteObjPtr -> DebugDump (file, indent + 1);
	    }
	}
    }
    fprintf (file, "%sDone with DebugDump of EV_PinAttr2dArray (this = %p)\n", EV_NS(ev_Indent (indent)), this);
}

// ---------------------------------------------------------------------------
