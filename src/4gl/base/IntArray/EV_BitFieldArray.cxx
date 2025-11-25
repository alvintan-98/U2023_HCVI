#include <EV_BitFieldArray.hxx>

/* ***************************************************************************** */
/* Class : EV_BitFieldArray                                                      */
/* ***************************************************************************** */

EV_BitFieldArray::
EV_BitFieldArray () :
    IntArray (BASE_SHMINFO, /* default_value = */ 0, /* step_size = */ 1, /* start_size = */ 0)
{
    // No code at present
}

/* ***************************************************************************** */

EV_BitFieldArray::
EV_BitFieldArray (const EV_BitFieldArray &other) :
    IntArray (other, BASE_SHMINFO)
{
    // No code at present
}

/* ***************************************************************************** */

EV_BitFieldArray::
~EV_BitFieldArray ()
{
    // No code at present
}

/* ***************************************************************************** */

EV_BitFieldArray &EV_BitFieldArray::
operator = (const EV_BitFieldArray &other)
{
    IntArray::operator = (other);
    return *this;
}

/* ***************************************************************************** */

EV_BitFieldArray EV_BitFieldArray::
operator | (const EV_BitFieldArray &other) const
{
    EV_BitFieldArray temp (*this);
    temp |= other;
    return temp;
}

/* ***************************************************************************** */

EV_BitFieldArray &EV_BitFieldArray::
operator |= (const EV_BitFieldArray &other)
{
    int other_size = other.GetSize ();
    PreSize (other_size - 1);
    int *current_bits = GetArray ();
    int *other_bits = other.GetArray ();
    for (int ii = 0; ii < other_size; ii++) {
	current_bits[ii] |= other_bits[ii];
    }
    return *this;
}

/* ***************************************************************************** */

EV_BitFieldArray EV_BitFieldArray::
operator & (const EV_BitFieldArray &other) const
{
    EV_BitFieldArray temp (*this);
    temp &= other;
    return temp;
}

/* ***************************************************************************** */

EV_BitFieldArray &EV_BitFieldArray::
operator &= (const EV_BitFieldArray &other)
{
    int current_size = GetSize ();
    int other_size = other.GetSize ();
    int min_size = (current_size <= other_size) ? current_size : other_size;
    int *current_bits = GetArray ();
    int *other_bits = other.GetArray ();
    for (int ii = 0; ii < min_size; ii++) {
	current_bits[ii] &= other_bits[ii];
    }
    // Reset the unused bits from the current object to default value
    for (int jj = min_size; jj < current_size; jj++) {
	current_bits[jj] = GetDefault ();
    }
    return *this;
}

/* ***************************************************************************** */

bool EV_BitFieldArray::
operator == (const EV_BitFieldArray &other) const
{
    int current_size = GetSize ();
    int other_size = other.GetSize ();
    int min_size = (current_size <= other_size) ? current_size : other_size;
    int *current_bits = GetArray ();
    int *other_bits = other.GetArray ();
    for (int ii = 0; ii < min_size; ii++) {
	if (current_bits[ii] != other_bits[ii]) {
	    return false;
	}
    }
    if (current_size > min_size) {
	for (int ii = min_size; ii < current_size; ii++) {
	    if (current_bits[ii] != 0) {
		return false;
	    }
	}
    }
    if (other_size > min_size) {
	for (int ii = min_size; ii < other_size; ii++) {
	    if (other_bits[ii] != 0) {
		return false;
	    }
	}
    }
    return true;
}

/* ***************************************************************************** */

bool EV_BitFieldArray::
operator != (const EV_BitFieldArray &other) const
{
    return ((*this == other) ? false : true);
}

/* ***************************************************************************** */

void EV_BitFieldArray::
SetBit (int bit)
{
    int bit_index = bit >> 5;
    int bit_offset = bit & 0x1F;
    PreSize (bit_index);
    int *current_bits = GetArray ();
    current_bits [bit_index] |= (0x1 << bit_offset);
}


/* ***************************************************************************** */

bool EV_BitFieldArray::
TestBit (int bit) const
{
    int bit_index = bit >> 5;
    int bit_offset = bit & 0x1F;
    if (bit_index < GetSize ()) {
	int *current_bits = GetArray ();
	if (current_bits[bit_index] & (0x1 << bit_offset)) {
	    return true;
	}
    }
    return false;
}

/* ***************************************************************************** */

int EV_BitFieldArray::
FindEmptyBit (int start) const
{
    int bit_index = start >> 5;
    int bit_offset = start & 0x1F;
    int current_size = GetSize ();
    if (current_size > 0) {
	int *current_bits = GetArray ();
	for (; bit_index < current_size; bit_index++) {
	    for (; bit_offset < 32; bit_offset++) {
		if ((current_bits[bit_index] & (0x1 << bit_offset)) == 0) {
		    return ((bit_index << 5) + bit_offset);
		}
	    }
	    bit_offset = 0;
	}
	return (current_size << 5);
    }
    return (start);
}

/* ***************************************************************************** */

EV_BitFieldArray::
operator int * () const
{
    return (GetArray ());
}

/* ***************************************************************************** */

void EV_BitFieldArray::
Clear ()
{
    Zap ();
}

/* ***************************************************************************** */

bool EV_BitFieldArray::
IsClear () const
{
    int current_size = GetSize ();
    int *current_bits = GetArray ();
    for (int ii = 0; ii < current_size; ii++) {
	if (current_bits[ii] != 0) {
	    return false;
	}
    }
    return true;
}

/* ***************************************************************************** */

bool EV_BitFieldArray::
SuperSetOf (const EV_BitFieldArray &other) const
{
    int current_size = GetSize ();
    int other_size = other.GetSize ();
    int min_size = (current_size <= other_size) ? current_size : other_size;
    int *current_bits = GetArray ();
    int *other_bits = other.GetArray ();
    for (int ii = 0; ii < min_size; ii++) {
	if ((current_bits[ii] & other_bits[ii]) != other_bits[ii]) {
	    return false;
	}
    }
    if (other_size > min_size) {
	for (int ii = min_size; ii < other_size; ii++) {
	    if (other_bits[ii] != 0) {
		return false;
	    }
	}
    }
    return true;
}

/* ***************************************************************************** */

bool EV_BitFieldArray::
SubSetOf (const EV_BitFieldArray &other ) const
{
    int current_size = GetSize ();
    int other_size = other.GetSize ();
    int min_size = (current_size <= other_size) ? current_size : other_size;
    int *current_bits = GetArray ();
    int *other_bits = other.GetArray ();
    for (int ii = 0; ii < min_size; ii++) {
	if ((current_bits[ii] & other_bits[ii]) != current_bits[ii]) {
	    return false;
	}
    }
    if (current_size > min_size) {
	for (int ii = min_size; ii < current_size; ii++) {
	    if (current_bits[ii] != 0) {
		return false;
	    }
	}
    }
    return true;
}

/* ***************************************************************************** */

int EV_BitFieldArray::
GetNextBit (int last_bit) const
{
    int new_last_bit = last_bit + 1;
    int new_last_bit_index = new_last_bit >> 5;
    int new_last_bit_offset = new_last_bit & 0x1F;
    int current_size = GetSize ();
    if (current_size > 0) {
	int *current_bits = GetArray ();
	for (; new_last_bit_index < current_size; new_last_bit_index++) {
	    for (; new_last_bit_offset < 32; new_last_bit_offset++) {
		if (current_bits[new_last_bit_index] & (0x1 << new_last_bit_offset)) {
		    return ((new_last_bit_index << 5) + new_last_bit_offset);
		}
	    }
	    new_last_bit_offset = 0;
	}
    }
    return (-1);
}

/* ***************************************************************************** */

int EV_BitFieldArray::
NumBitsSet (unsigned int start_bit) const
{
    int num_bits = 0;
    int current_size = GetSize ();
    int *current_bits = GetArray ();
    int ii = start_bit >> 5;	// Start with word index m = (start_bit >> 5) for first word
    int jj = start_bit & 0x1F;	// Start with bit n = (start_bit & 0x1F) for first word
    for (; ii < current_size; ii++) {
	if (current_bits[ii] != 0) {
	    for (; jj < 32; jj++) {
		if (current_bits[ii] & (0x1 << jj)) {
		    num_bits++;
		}
	    }
	    // Continue with bit 0 for next word
	    jj = 0;
	}
    }
    return (num_bits);
}

/* ***************************************************************************** */

int EV_BitFieldArray::
ConvertBitFieldsToNumber (int max_entries, VIntArray &bit_fields, unsigned int start_bit) const
{
    int num_valid_entries = 0;
    bit_fields.PreSize (max_entries);
    int *bit_fields_array = bit_fields.GetArray ();
    EV_BitFieldIterator BFIter (*this);
    while (num_valid_entries < max_entries) {
	int next_bit = BFIter.Next ();
	if (next_bit != -1) {
	    // Only add bit entries which are >= start_bit
	    if (next_bit >= start_bit) {
		bit_fields_array[num_valid_entries++] = next_bit;
	    }
	}
	else {
	    // Done with all valid bits
	    break;
	}
    }
    return (num_valid_entries);
}

/* ***************************************************************************** */

void EV_BitFieldArray::
DebugDump (FILE *file, int /* indent */) const
{
    fprintf (file, "NumBitsSet: %2d, [", NumBitsSet ());
    int last_bit = -1;
    bool first = true;
    while ((last_bit = GetNextBit (last_bit)) != -1) {
	if (first == false) {
	    fprintf (file, ", ");
	}
	fprintf (file, "%d", last_bit);
	if (first == true) {
	    first = false;
	}
    }
    fprintf (file, "]\n");

#if defined (SHOW_BITS)
    fprintf (file, "[");
    int current_size = GetSize ();
    int *current_bits = GetArray ();
    for (int ii = 0; ii < current_size; ii++) {
	if (ii > 0) {
	    // Add space between each 32-bit words
	    fprintf (file, " ");
	}
	for (int jj = 0; jj < 32; jj++) {
	    // Add space between each nibble (4-bits)
	    if ((jj > 0) && ((jj & 0x3) == 0)) {
		fprintf (file, " ");
	    }
	    if (current_bits[ii] & (0x1 << jj)) {
		fprintf (file, "1");
	    }
	    else {
		fprintf (file, "0");
	    }
	}
    }
    fprintf (file, "]\n");
#endif
}

/* ***************************************************************************** */
/* Class : EV_BitFieldIterator                                                   */
/* ***************************************************************************** */

EV_BitFieldIterator::
EV_BitFieldIterator (const EV_BitFieldArray &RefObject) :
    ReferenceObject (RefObject),
    last_bit (-1),
    done_bit (false)
{
    // No code at present
}

/* ***************************************************************************** */

EV_BitFieldIterator::
~EV_BitFieldIterator ()
{
    // No code at present
}

/* ***************************************************************************** */

int EV_BitFieldIterator::
Next ()
{
    if (done_bit == false) {
	last_bit = ReferenceObject.GetNextBit (last_bit);
	if (last_bit == -1) {
	    done_bit = true;
	}
    }
    return (last_bit);
}

/* ***************************************************************************** */
/* ***************************************************************************** */
