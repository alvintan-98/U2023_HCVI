/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "BitMask.h" // Assure can build standalone
#include "BitMaskMemPool.h"
#include <string>
#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/thread_support/AtomicCounter.h"

#include <sstream>

using namespace LTXC;
using Cosmos::BitMask;

namespace {
	const BitMask eMask;
        //!< Arbitrary upper limit of items size. Increased from 8K to 9K for DynamicPinValidator.
        // Need to be redesigned if it crosses 32K limit
	int const maxValidEntry =  LTXC::Cosmos::BitMaskMemPool::MAX_UNITS * sizeof(int) * 8; 
	int BitMaskMin(int a, int b) { return ((a < b) ? a : b); }
	int BitMaskMax(int a, int b) { return ((a > b) ? a : b); }
	bool BitMaskIsspace(char const c) { return ((c == ' ') || (c == '\t') || (c == '\n')); }
	bool BitMaskIsdigit(char const c) { return ((c >= '0') && (c <= '9')); }

	Cosmos::AtomicCounter createCount;
}

const BitMask &BitMask::emptyMask() {
	return eMask;
}

// NOTE with timer enabled, bitMask construction time is almost 
//  doubled, so we only want this capability in a debug setup.
//#define ENABLE_COUNTER 1
#ifdef ENABLE_COUNTER
#define incCreateCounter() createCount.inc();
#else
#define incCreateCounter() ;
#endif

unsigned int BitMask::getCreationCount()
{
	return createCount.get();
}

//-----------------------------------------------------------------------------
/**
* Default constructor of an empty bitMask.
*/
//-----------------------------------------------------------------------------
BitMask::BitMask()
	: _size(1), _base(0), _first(-1), _last(-1)
{
	_maskData.mask = 0;
	incCreateCounter();
}

//-----------------------------------------------------------------------------
/**
* Generic destructor.
*/
//-----------------------------------------------------------------------------
BitMask::~BitMask()
{
	clear(); // Clear all content.  SPR 148501 = Helps to assure no usage after destruction.
}

//-----------------------------------------------------------------------------
/**
* Copy constructor to create a clone of another BitMask object.
* @param BitMap to clone self from.
*/
//-----------------------------------------------------------------------------
BitMask::BitMask(const BitMask &rhs):
	_size(rhs._size), _base(rhs._base), _first(rhs._first), _last(rhs._last)
{
	if (_size <= 1) {
		_maskData.mask = rhs._maskData.mask;
	}
	else {
		_allocateTable(_maskData, _size);
		for (int i = _size; (--i >= 0); _maskData.ptr[i] = rhs._maskData.ptr[i]);
	}
	incCreateCounter();
}

//-----------------------------------------------------------------------------
/**
* Constructor from string, using +=(const char *sptr) operator for parsing 
* the string with error checking. 
* @param char *str pointer to parse for data contents.
*/
//-----------------------------------------------------------------------------
BitMask::BitMask(const std::string &str):
	_size(1), _base(0), _first(-1), _last(-1)
{
	_maskData.mask = 0;
	*this += str;
	incCreateCounter();
}

//-----------------------------------------------------------------------------
/**
* clear the bitmask.
*/
//-----------------------------------------------------------------------------
void BitMask::clear()
{
	_releaseTable();
	_base    =  0;
	_size    =  1; // Internal size is 1 element.
	_first   = -1;
	_last    = -1;
	_maskData.mask = 0;
}

//-----------------------------------------------------------------------------
/**
* Size the bitmask to allow atleast nBits of data.
*/
//-----------------------------------------------------------------------------
void BitMask::reserve(int nBits)
{
	int needed_size = nBits / _itemsPerEntry;
	if (needed_size > _size) {
		//  Always grow to 256 boundary bit-masks.
		needed_size = (((needed_size/_growInc)+1)*_growInc);
		MaskData newMaskData;
		EntryType * newtable = _allocateTable(newMaskData, needed_size);
		EntryType * curtable = _maskData.getTable(_size);
		int i(0);
		for (; (i <       _size); ++i) newtable[i] = curtable[i];
		for (; (i < needed_size); ++i) newtable[i] = 0;
		_releaseTable();
		_maskData = newMaskData;// Set table pointer to new area, local scratch pad is unused.
		_size  = needed_size;	//  Then update the new size and base offset.
	}
}

//-----------------------------------------------------------------------------
/**
* Copy assignment operator, with memory compaction.  Copy another BitMasks data 
* into self and compact memory usage to minimal requirements.  Intended to be 
* used after a series of grow operations (OR / ADD) to build a BitMask that is 
* intended to be kept for a long while.  IE.  The TestProgram participate table.
*/
//-----------------------------------------------------------------------------
BitMask &BitMask::operator=(const BitMask &rhs)
{
	// Allow self assignment to signify compaction
	if (rhs._first < 0) {
		clear();				// Empty rhs
		return (*this);
	}
	int first_used  = (rhs._first / _itemsPerEntry); // first word used in _table[]
	int last_used   = (rhs._last  / _itemsPerEntry); // last  word used in _table[]
	int needed_size = last_used - first_used +1;
	if (needed_size > _size) {
		MaskData newMaskData;
		EntryType * newtable = _allocateTable(newMaskData, needed_size);
		const EntryType * rhstable = rhs._maskData.getTable(rhs._size);
		for (int i = 0, j = first_used; (i < needed_size); i++, j++) newtable[i] = rhstable[j];
		_releaseTable();
		_maskData = newMaskData;
		_size  = needed_size;
		_base  = rhs._base  + first_used;
		_first = rhs._first - (first_used * _itemsPerEntry);
		_last  = rhs._last  - (first_used * _itemsPerEntry);
	}
	else if (this != &rhs) {
		_base  = rhs._base  + first_used;
		_first = rhs._first - (first_used * _itemsPerEntry);
		_last  = rhs._last  - (first_used * _itemsPerEntry);
		EntryType * table = _maskData.getTable(_size);
		const EntryType * rhstable = rhs._maskData.getTable(rhs._size);
		int i(0);
		for (int j = first_used; (i < needed_size); i++, j++) table[i] = rhstable[j];
		for ( ; (i < _size); ++i) table[i] = 0;
	}
	return (*this);
}

//-----------------------------------------------------------------------------
/**
* _normalizeMask
*/
//-----------------------------------------------------------------------------
void BitMask::_normalizeMask(int needStart, int needEnd)
{
								// If already contained, return.
	if ((needStart >= _base) && (needEnd <= (_base + _size))) return;

	if (_first < 0) { // Empty, set _base to first page needed.
		_base = needStart;
		return;
	}

	// Check to see if mask can be moved within current memory space to allow room.
	int myStart = (_first / _itemsPerEntry) + _base;
	int myEnd   = (_last  / _itemsPerEntry) + _base +1;
	int needSize = BitMaskMax(myEnd,needEnd) - BitMaskMin(myStart,needStart);
	if (needSize > _size) return; // Not enough room, let caller grow space.

	// Enough room exists, but not aligned correctly, move contents.
	int newBase = (needStart < myStart) ? needStart : myStart;
	int mySize  = myEnd - myStart;
	EntryType *table = _maskData.getTable(_size);
	if (newBase < _base) {
		// Move up, must be from top to bottom.
		int i = myEnd-newBase-1;
		int j = myEnd-_base-1;
		for (; (--mySize >= 0); --i, --j) table[i] = table[j];
		for (; (i > j); --i) table[i] = 0;
	}
	else {
		// Move down, must be from bottom to top.
		int i = myStart-newBase;
		int j = myStart-_base;
		for (; (--mySize >= 0); ++i, ++j) table[i] = table[j];
		for (; (i < j); ++i) table[i] = 0;
	}
	int shft = (_base - newBase) * _itemsPerEntry;
	_base   = newBase;
	_first += shft;
	_last  += shft;
}

//-----------------------------------------------------------------------------
/**
* _updateLimits
*/
//-----------------------------------------------------------------------------
void BitMask::_updateLimits()
{ 
	const EntryType *table = _maskData.getTable(_size);
	EntryType entry = 0;
	int page = 0;
	int byte = 0;
	int bit  = 0;
	while ((page < _size) && ((entry = table[page]) == 0)) page++;
	if (entry == 0) {
		_first = -1;
		_last  = -1;
		_base  = 0;
	}
	else {
		int data(0);
		while ((byte < (int)_bytesPerEntry) && ((data = ((char *) &entry)[byte]) == 0)) byte++;
		while ((bit  <                   8) && ((data & 1) == 0)) bit++, data >>= 1;
		_first = (page*_itemsPerEntry + byte*8 + bit);

		page = _size;
		byte = _bytesPerEntry;
		bit  = 8;
		while ((--page >= 0) && ((entry = table[page]) == 0));
		while ((--byte >= 0) && ((data = ((char *) &entry)[byte]) == 0));
		while ((--bit  >= 0) && ((data & 0x80) == 0)) data <<= 1;
		_last = (page*_itemsPerEntry + byte*8 + bit);
	}
}

//-----------------------------------------------------------------------------
/**
* _allocateTable
* Pop an Entry Table from the pool of objects or creates a new one.
*/
//-----------------------------------------------------------------------------
BitMask::EntryType *BitMask::_allocateTable(MaskData & maskData, unsigned short size)
{
	if (size <= 1) {
		maskData.mask = 0;
		return &maskData.mask;
	}
	else {
		maskData.ptr = BitMaskMemPool::get(size);
		return maskData.ptr;
	}
}

//-----------------------------------------------------------------------------
/**
* _releaseTable
* Push an Entry Table to the pool of objects.
*/
//-----------------------------------------------------------------------------
void BitMask::_releaseTable()
{
	if (_size > 1) {
		BitMaskMemPool::release(_maskData.ptr, _size);
	}
}

//-----------------------------------------------------------------------------
/**
* Assignment set operator, used to init a previously used bitMask to 0
* or some other int64 mask value.  Typical usaged as: bitMask = 0;
*/
//-----------------------------------------------------------------------------
BitMask &BitMask::operator=(BitMask::RawBitVal initValue)
{
	_base = 0;
	if (initValue) {
		reserve(sizeof(initValue)*8);
		EntryType *table = _maskData.getTable(_size);

		Split128 splitter;
		splitter.ui64[0] = initValue;
		int i(0);
		for (; (i < (int)_numEntryPer64); ++i) table[i] = splitter.et[i];
		for (; (i <               _size); ++i) table[i] = 0;
		_updateLimits();
	}
	else {
		_first = -1;
		_last  = -1;
		EntryType *table = _maskData.getTable(_size);
		for (int i = 0; (i < _size); i++) table[i] = 0;
	}
	return (*this);
}

//-----------------------------------------------------------------------------
void BitMask::_unionExpand(const BitMask &rhs)
{
	// For unionExpand, self must be sized to be full inclusive of rhs, 
	//  whether all the rhs space is used or not.

	// First try to normalize to rhs Space before trying to grow.
	//  We must be inclusive of absolute space, don't look at used size.
	_normalizeMask(rhs._base, (rhs._base + rhs._size));

	int needSize(BitMaskMax((_base + _size), (rhs._base + rhs._size)) - BitMaskMin(_base, rhs._base));
	if (needSize > _size) {
		MaskData newMaskData;
		EntryType * newtable = _allocateTable(newMaskData, needSize);
		const EntryType * curtable = _maskData.getTable(_size);
		int offs = BitMaskMax((_base - rhs._base), 0);
		int i = 0, j = 0;
		for (; (i < offs);       i++) newtable[i] = 0;
		for (; (j < _size); j++, i++) newtable[i] = curtable[j];
		for (; (i < needSize);   i++) newtable[i] = 0;
		_releaseTable();
		_maskData = newMaskData;		// Set table pointer to new area, local scratch pad is unused.
		_size  = needSize;
		if (_base > rhs._base) _base = rhs._base;
	}
}

//-----------------------------------------------------------------------------
/**
* Or assignment operator, for OR'ing another bitMasks with self.  Works as
* a set-union with expansion as needed in self to contain the union of data.
*/
//-----------------------------------------------------------------------------
BitMask &BitMask::operator|=(const BitMask &rhs)
{
	if (rhs.empty()) return *this; // No change if Rhs is empty.
	if (this != &rhs) {			// Verify table size for OR operation.
		_unionExpand(rhs);		//  LHS object must be sized to be inclusive.
		EntryType *table = _maskData.getTable(_size);
		const EntryType *rhstable = rhs._maskData.getTable(rhs._size);
		for (int count = rhs._size, j = 0, i = (rhs._base - _base);
			 (--count >= 0); i++, j++) table[i] |= rhstable[j];
		_updateLimits();
	}
	return *this;
}

//-----------------------------------------------------------------------------
/**
* Xor assignment operator, for XOR'ing another bitMasks with self.  Works as
* a set-conjunction with expansion as needed in self to contain the data.
*/
//-----------------------------------------------------------------------------
BitMask &BitMask::operator^=(const BitMask &rhs)
{
	if (rhs.empty()) return *this; // No change if Rhs is empty.
	if (this != &rhs) {			// Verify table size for OR operation.
		_unionExpand(rhs);		//  LHS object must be sized to be inclusive.
		EntryType *table = _maskData.getTable(_size);
		const EntryType *rhstable = rhs._maskData.getTable(rhs._size);
		for (int count = rhs._size, j = 0, i = (rhs._base - _base);
			 (--count >= 0); i++, j++) table[i] ^= rhstable[j];
		_updateLimits();
	}
	else *this = 0;				// XOR with self, clears selfs.
	return (*this);
}

//-----------------------------------------------------------------------------
/**
* And assignment operator, for AND'ing another BitMasks with self.  Works as
* a set-junction of self with the other BitMask.
*/
//-----------------------------------------------------------------------------
BitMask &BitMask::operator&=(const BitMask &rhs)
{
	if (rhs.empty()) *this = 0; // Clear self if Rhs is empty;
	else if (this != &rhs) {	// For AND operation, no need to grow table.
		EntryType *table = _maskData.getTable(_size);
		const EntryType *rhstable = rhs._maskData.getTable(rhs._size);
		int i = 0;
		int j = BitMaskMax((_base - rhs._base), 0);
		for (int offs = BitMaskMin((rhs._base - _base), _size); (--offs >=0);      i++) table[i]  = 0;
		for (int cnt  = BitMaskMin((_size-i), (rhs._size-j));   (--cnt  >=0); j++, i++) table[i] &= rhstable[j];
		for (;                                           (i < _size);       i++) table[i]  = 0;
		_updateLimits();
	}
	return (*this);
}

//-----------------------------------------------------------------------------
/**
* Boolean test for And result change.
*/
//-----------------------------------------------------------------------------
bool BitMask::isAndChanged(const BitMask &rhs) const
{
	if ((this == &rhs) || (empty())) return false; // No change if same or empty.
	if (rhs.empty()) return true; // if Rhs is empty, result will change.
	const EntryType *table = _maskData.getTable(_size);
	const EntryType *rhstable = rhs._maskData.getTable(rhs._size);
	int i = 0;
	int j = BitMaskMax((_base - rhs._base), 0);
	for (int offs = BitMaskMin((rhs._base - _base), _size); (--offs >=0);      i++) if (table[i]) return true;
	for (int cnt  = BitMaskMin((_size-i), (rhs._size-j));   (--cnt  >=0); j++, i++) 
		if ((table[i] & rhstable[j]) != table[i]) return true;
	for (;                                           (i < _size);       i++) if (table[i]) return true;
	return false;					// No change detected.
}

//-----------------------------------------------------------------------------
/**
* Subtract assignment operator, for subtracting another BitMasks from self.  
*/
//-----------------------------------------------------------------------------
BitMask &BitMask::operator-=(const BitMask &rhs)
{
	if (rhs.empty()) return *this; // No change if Rhs is empty.
	if (this != &rhs) { // For Subtract operation, no need to grow table.
		EntryType *table = _maskData.getTable(_size);
		const EntryType *rhstable = rhs._maskData.getTable(rhs._size);
		int offs = BitMaskMin((rhs._base - _base), _size);
		int i = ((offs > 0) ? offs : 0);
		int j = BitMaskMax((_base - rhs._base), 0);
		for (int cnt = BitMaskMin((_size-i), (rhs._size-j)); (--cnt  >=0); j++, i++) table[i] &= ~rhstable[j];
		_updateLimits();
	}
	else *this = 0; // Subtract with self, clears self.
	return (*this);
}

//-----------------------------------------------------------------------------
/**
* Equality boolean operator, for comparing contents of two bitMasks.
*    Empty bitmask is equal to another empty bitmask.
*/
//-----------------------------------------------------------------------------
bool BitMask::operator==(const BitMask &rhs) const
{
	if (this == &rhs) return true;
	if (_first < 0) return (rhs._first < 0);
	if (rhs._first < 0) return false;
	int offs = ((_base - rhs._base) * _itemsPerEntry);
	if ((_first + offs) != rhs._first) return false;
	if ((_last  + offs) != rhs._last)  return false;
	int i    = _first / _itemsPerEntry;
	int j    = rhs._first / _itemsPerEntry;
	int lst  = _last / _itemsPerEntry;
	const EntryType *table = _maskData.getTable(_size);
	const EntryType *rhstable = rhs._maskData.getTable(rhs._size);
	for ( ; (i <= lst); i++, j++) 
		if (table[i] != rhstable[j]) return false;
	return true;
}

//-----------------------------------------------------------------------------
/**
* Lower than boolean operator, for comparing contents of two bitMasks.
*    Empty bitmask is smaller than all others.
*/
//-----------------------------------------------------------------------------
bool BitMask::operator<(const BitMask &rhs) const
{
	if (this == &rhs) return false;
	if (_first < 0) return (rhs._first >= 0);
	if (rhs._first < 0) return false;
	int offs = (_base - rhs._base) * _itemsPerEntry;
	if ((_first + offs) != rhs._first) return (_first + offs) < rhs._first;
	if ((_last  + offs) != rhs._last)  return (_last  + offs) < rhs._last;
	// First/last are equal, check the mask.
	int i    = _first / _itemsPerEntry;
	int j    = rhs._first / _itemsPerEntry;
	int lst  = _last / _itemsPerEntry;
	const EntryType *table = _maskData.getTable(_size);
	const EntryType *rhstable = rhs._maskData.getTable(rhs._size);
	for ( ; (i <= lst); i++, j++) 
		if (table[i] < rhstable[j]) return true;
        else if (table[i] != rhstable[j]) break; // Only continue to next location if equal
	return false;
}

//-----------------------------------------------------------------------------
/**
* Greater than boolean operator, for comparing contents of two bitMasks.
*    Empty bitmask is smaller than all others.
*/
//-----------------------------------------------------------------------------
bool BitMask::operator>(const BitMask &rhs) const
{
	if (this == &rhs) return false;
	if (rhs._first < 0) return (_first >= 0);
	if (_first < 0) return false;
	int offs = (_base - rhs._base) * _itemsPerEntry;
	if ((_first + offs) != rhs._first) return (_first + offs) > rhs._first;
	if ((_last  + offs) != rhs._last)  return (_last  + offs) > rhs._last;
	// First/last are equal, check the mask.
	int i    = _first / _itemsPerEntry;
	int j    = rhs._first / _itemsPerEntry;
	int lst  = _last / _itemsPerEntry;
	const EntryType *table = _maskData.getTable(_size);
	const EntryType *rhstable = rhs._maskData.getTable(rhs._size);
	for ( ; (i <= lst); i++, j++) 
		if (table[i] > rhstable[j]) return true;
        else if (table[i] != rhstable[j]) break; // Only continue to next location if equal
	return false;
}

//-----------------------------------------------------------------------------
/**
* Add assignment operator, to parse a string for items adding them to the BitMask.
* Uses += (int) operation for adding the items after being parsed.  The parsing
* includes support for ranges and sequences, as: "0,12,10-20, 30:50, 45,50..65"
* @exception ERROR::BitMask+=(str) Value syntax.
*/
//-----------------------------------------------------------------------------
BitMask &BitMask::operator+=(const std::string &str)
{
	int seqStart = -1;
	int seqSize  = -1;
	int currNum  = -1;
	bool err = 0;

	unsigned int i = 0;
	char c = ((i < str.length()) ? str[i++] : 0);
	int state    = (c) ? 0 : -1; // -1 == empty string
	while (state >= 0) {
		while (BitMaskIsspace(c))  // Skip over whitespace.
			c = ((i < str.length()) ? str[i++] : 0);
		if ((c == 0) || (c == ',')) {
			if (state == 1) {
				*this += currNum;
				seqStart = currNum;
			}
			else if ((state == 3) || (state == 5)) { 
				err = (seqStart > currNum);	// Sequence, fill in values.
				for ( ; (seqStart <= currNum); seqStart += seqSize) 
					*this += seqStart;
				seqStart = seqSize = -1;
			}
			else err = 1;

			state = ((c == 0) ? -1 : 0);
			c = ((i < str.length()) ? str[i++] : 0);
		}
		else if ((c == '0') && ((i+1) < str.length()) && // Hex digit extraction.
				 (str[i] == 'x') && (isxdigit(str[i+1])))
			for (currNum = 0, i++, err = (state++ & 1); 
				 (isxdigit(c = ((i < str.length()) ? str[i++] : 0)));
				 currNum = (currNum*16) + (BitMaskIsdigit(c) ? (c-'0') : (tolower(c)-'a'+10)));
		else if (BitMaskIsdigit(c))	// Normal digit extraction.
			for (currNum = (c-'0'), err = (state++ & 1); 
				 (BitMaskIsdigit(c = ((i < str.length()) ? str[i++] : 0)));
				 currNum = (currNum*10) + (c-'0'));
		else if ((c == '-') || (c == ':')) {
			err = (state != 1);
			seqStart = currNum, seqSize = 1, state = 2;
			c = ((i < str.length()) ? str[i++] : 0);
		}
		else if ((c == '.') && 
				 ((c = ((i < str.length()) ? str[i++] : 0)) == '.')) {
			seqSize = currNum - seqStart;
			err = ((seqStart < 0) || (seqSize <= 0) || (state != 1));
			seqStart = currNum, state = 4;
			c = ((i < str.length()) ? str[i++] : 0);
		}
		else err = 1;

		if (err) 
			COSMOS_THROW(ValueSyntax, "BitMask+=(str) Value syntax error.", ("value="+str));
	}
	return (*this);
}

//-----------------------------------------------------------------------------
/**
* Add assignment operator, for Add bit# to the BitMask.  BitMask is extended as
* needed to contain the new bit.
* @exception ERROR::BitMask+=(int) Value out of range.
*/
//-----------------------------------------------------------------------------
BitMask &BitMask::operator+=(int bit)
{
	if ((bit < 0) || (bit >= maxValidEntry)) {
		std::stringstream detail;
		detail <<"value="<<bit<<" out of range: 0.."<<maxValidEntry;
		COSMOS_THROW(OutOfBounds, "BitMask+=(bit) Value out of range.", detail.str());
	}

	int page = (bit / _itemsPerEntry);
	_normalizeMask(page, page+1); // See if we can normalize mask before trying to grow.
	page -= _base;
	int frst = _first + (_base * _itemsPerEntry);
	int lst  = _last  + (_base * _itemsPerEntry);
	if ((bit < frst) || (_first < 0)) frst = bit;
	if  (bit > lst)  lst  = bit;
	if ((page < 0) || (page >= _size)) {
		int new_base = ((frst / (_itemsPerEntry * _growInc)) * _growInc);
		int start    = new_base * _itemsPerEntry;
		int new_size = ((((lst - start) / (_itemsPerEntry * _growInc)) +1) * _growInc);
		MaskData newMaskData;
		EntryType * newtable = _allocateTable(newMaskData, new_size);
		const EntryType * curtable = _maskData.getTable(_size);
		int i = 0;				// Copy and clear
		if (_size > 0) {
			for (int offs = BitMaskMin((_base - new_base), new_size); (i < offs);      i++) newtable[i] = 0;
			for (int j = 0, cnt = BitMaskMin((new_size-i), _size);    (j <  cnt); j++, i++) newtable[i] = curtable[j];
		}
		for (; (i < new_size); i++) newtable[i] = 0;
		_releaseTable();
		_maskData = newMaskData;	// Set table pointer to new area, local scratch pad is unused.
		_size  = new_size;
		_base  = new_base;
	}
	bit -= (_base*_itemsPerEntry);		// Subtract off base-offset.
	char *chartable = (char *)_maskData.getTable(_size);
	chartable[bit / 8] |= (1 << (bit % 8));
	_first = frst - (_base * _itemsPerEntry);
	_last  = lst  - (_base * _itemsPerEntry);
	return (*this);
}

//-----------------------------------------------------------------------------
/**
* Subr assignment operator, for removing bit# from the BitMask.
*/
//-----------------------------------------------------------------------------
BitMask &BitMask::operator-=(int bit)
{
	bit -= (_base*_itemsPerEntry);		// Subtract off base-offset.
	int page = (bit / _itemsPerEntry);
	// No need to grow table to subtract an item.
	EntryType *table = _maskData.getTable(_size);
	if ((bit >= 0) && (page < _size)) {
		((char *) table)[bit / 8] &= ~(1 << (bit % 8));
		if ((bit == _first) || (bit == _last)) _updateLimits();
	}
	return (*this);
}

//-----------------------------------------------------------------------------
/** 
* Extract an int64 bit mask, at offsetX from the BitMask.  Intended to be used
* to extract the bitMask data directly as used by the Hardware for writing to the
* siteMask register in the Sapphire CpuIf and Participate memory tables in the 
* Sapphire instruments.
* @param int bitOffset for extraction point.
*/
//-----------------------------------------------------------------------------
BitMask::RawBitVal BitMask::extract(int bitOffset) const
{
	Split128 splitter;
	splitter.ui64[0] = 0;
	splitter.ui64[1] = 0;
	const EntryType *table = _maskData.getTable(_size);
  
	if ((_first >= 0) && (bitOffset >= 0)) {
		int baseOffset = bitOffset - (_base*_itemsPerEntry);
		if ((baseOffset % 32) == 0) {
			int word = (baseOffset / 32);
			int i = 0;
			if (word < 0) {
				i = -word;
				word = 0;
			}
			int wsize = (_size*_bytesPerEntry)/4;
			int count = (_bytesPerEntry*_numEntryPer64)/4;
			for (; ((word < wsize) && (i < count)); word++, i++) 
				splitter.ui32[i] = ((const EntryType*) table)[word];
		}
		else if ((baseOffset % 16) == 0) {
			int word = (baseOffset / 16);
			int i = 0;
			if (word < 0) {
				i = -word;
				word = 0;
			}
			int wsize = (_size*_bytesPerEntry)/2;
			int count = (_bytesPerEntry*_numEntryPer64)/2;
			for (; ((word < wsize) && (i < count)); word++, i++) 
				splitter.ui16[i] = ((const unsigned short*) table)[word];
		}
		else {
			int byte = (baseOffset / 8);
			int shft = (baseOffset % 8);
			int i = 0;
			if (byte < 0) {
				i = -byte;
				byte = 0;
			}
			int bsize = (_size*_bytesPerEntry);
			int count = (_bytesPerEntry*_numEntryPer64);
			if (shft) count++;
			for (; ((byte < bsize) && (i < count)); byte++, i++) 
				splitter.ubyte[i] = ((const char*)table)[byte];
			
			if (shft) {	// If not on a even byte offset, shift value.
				splitter.ui64[0] >>= shft;
				int mask  = (0xff << (8 - shft));
				splitter.ubyte[8] <<= (8 - shft);
				splitter.ubyte[8]  &=  mask;
				splitter.ubyte[7]  &= ~mask;
				splitter.ubyte[7] |= splitter.ubyte[8];
			}      
		}
	}
	return (splitter.ui64[0]);
}

//-----------------------------------------------------------------------------
/** 
* Insert a _int64 bitField, at offsetX.  Intended to be used to insert data 
* into the bitMask data directly from a hardware register, simular to extract.
* Sapphire instruments.
* @param int bitOffset for extraction point.
* @param BitMask::RawBitVal bitField the data to insert.
*/
//-----------------------------------------------------------------------------
void BitMask::insert(int bitOffset, BitMask::RawBitVal bitField)
{
	Split128 msplit;
	Split128 esplit;
	msplit.ui64[0] = ~0;       msplit.ui64[1] = 0;
	esplit.ui64[0] = bitField; esplit.ui64[1] = 0;
	int pOffs = bitOffset % _itemsPerEntry;
	int pcnt  = _numEntryPer64;
	if (pOffs != 0) {
		msplit.ui64[1]   = msplit.ui64[0];  esplit.ui64[1]   = esplit.ui64[0];
		msplit.ui64[0] <<= pOffs;  	        esplit.ui64[0] <<= pOffs;
		msplit.ui64[1]  &= ~msplit.ui64[0]; esplit.ui64[1] >>= 64-pOffs;
		esplit.ui64[0]  &= msplit.ui64[0];  esplit.ui64[1]  &= msplit.ui64[1];
		pcnt++;
	}
	int page  = (bitOffset / _itemsPerEntry);
	_normalizeMask(page, page+pcnt);	// see if we can normalize mask before trying to grow.
	page -= _base;
	int frst = _first + (_base * _itemsPerEntry);
	int lst  = _last  + (_base * _itemsPerEntry);
	if ((bitOffset < frst) || (_first < 0)) frst = bitOffset;
	if ( bitOffset > (lst -((int)(_itemsPerEntry*_numEntryPer64))+1)) lst  = bitOffset+(_itemsPerEntry*_numEntryPer64)-1;
	if ((page < 0) || ((page + pcnt) > _size)) {
		int new_base = ((frst / (_itemsPerEntry * _growInc)) * _growInc);
		int start    = new_base * _itemsPerEntry;
		int new_size = ((((lst - start) / (_itemsPerEntry * _growInc)) +1) * _growInc);
		MaskData newMaskData;
		EntryType * newtable = _allocateTable(newMaskData, new_size);
		const EntryType * curtable = _maskData.getTable(_size);
		int i = 0;				// Copy and clear
		if (_size > 0) {
			for (int offs = BitMaskMin((_base - new_base), new_size); (i < offs);      i++) newtable[i] = 0;
			for (int j = 0, cnt = BitMaskMin((new_size-i), _size);    (j <  cnt); j++, i++) newtable[i] = curtable[j];
		}
		for (; (i < new_size); i++) newtable[i] = 0;
		_releaseTable();
		_maskData = newMaskData;	// Set table pointer to new area, local scratch pad is unused.
		page  += _base;			// Re-adjust insertion point based on new-base offset.
		page  -= new_base;
		_size  = new_size;
		_base  = new_base;
	}
	EntryType *table = _maskData.getTable(_size);
	for (int i = 0; (i < pcnt); ++i) {
		table[page+i] &= ~msplit.et[i];
		table[page+i] |=  esplit.et[i];
	}
	_updateLimits();
}

//-----------------------------------------------------------------------------
/** 
* Shift the bitmask by the specified amount.
*  + shifts higher, - shifts lower
* @param int bitOffset for shift amount
*/
//-----------------------------------------------------------------------------
void BitMask::shift(int bitOffset)
{
	if ((_first >= 0) && (bitOffset != 0)) {
		int newFirst = _first + (_base * _itemsPerEntry);
		int newLast  = _last  + (_base * _itemsPerEntry);
		newFirst += bitOffset;
		newLast  += bitOffset;
		if ((newFirst >= maxValidEntry) || (newLast < 0)) {
			(*this) = 0;		// Out of range, clear data.
			return;
		}
		int newBase  = newFirst / ((int)_itemsPerEntry);
		int baseOffs = newFirst % ((int)_itemsPerEntry);
		baseOffs -= _first;
		bool truncated((newFirst < 0) || (newLast >= maxValidEntry));
		if (newBase >= 0) _base = newBase;
		else {
			_base = 0;
			baseOffs += newBase * _itemsPerEntry;
		}

		if (baseOffs == 0) return; // Even value adjustment, done.
		EntryType *table = _maskData.getTable(_size);
		if ((baseOffs < 0)) {
			// Run splitter in 32bit mode (4bytes per entry) independent from table size.
			//  This allows shifting in 64bit mode so the 32bit word boundary is handled in the CPU.
			int wordIdx(-baseOffs/32);
			int bitShft(-baseOffs%32);
			unsigned int prevWord(((unsigned int *)table)[wordIdx]);
			int to(0);
			for(int ed((_last/32)+1); (wordIdx++ < ed); ) {
				Split128 split;
				split.ui32[0] = prevWord;
				split.ui32[1] = prevWord = (wordIdx < ed) ? ((unsigned int *)table)[wordIdx] : 0;
				// Shift using 64bit datatype so data is shifted through bits 32->31.
				split.ui64[0] >>= bitShft; // Shift bits lower.
				((unsigned int *)table)[to++] = split.ui32[0];
			}
			for(int ed((_last/32)+1); to < ed; ) 
				((unsigned int *)table)[to++] = 0; // Clear out trailing.
		}
		else {
			unsigned char *bTbl((unsigned char*)table);
			MaskData newMaskData;
			EntryType *newTable(0);
			int actLast(newLast);
			if (newLast >= maxValidEntry) actLast = maxValidEntry-1;
			_last -= (newLast - actLast); // Account for truncation effect.
			actLast -= (_base * ((int)_itemsPerEntry));
			int needSize((actLast / ((int)_itemsPerEntry))+1);
			if (needSize > _size) { 
				// need to grow.
				bTbl = ((unsigned char*) (newTable = _allocateTable(newMaskData, needSize)));
				for(int i(actLast/_itemsPerEntry); (i < needSize); ++i)
					newTable[i] = 0; // Clear data space that transfer will not touch.
			}
			// Run splitter in 32bit mode (4bytes per entry) independent from table size.
			//  This allows shifting in 64bit mode so the 32bit word boundary is handled in the CPU.
			unsigned int *wTbl((unsigned int *)bTbl); // Point to output table.
			int wordIdx(   _last/32);
			int bitShft(baseOffs%32);
			// If we grew, start with an empty word to shift data into.
			unsigned int prevWord = ((newTable) ? 0 : ((unsigned int *)table)[wordIdx--]);
			int to(actLast/32); // Walk top to bottom
			Split128 split;
			if (wordIdx < 0) {
				split.ui32[1] = 0;
				split.ui32[0] = prevWord;
				// Shift using 64bit datatype so data is shifted through bits 32->31.
				split.ui64[0] <<= bitShft; // Shift bits higher.
				if (to==0) wTbl[to--] = split.ui32[0];
				else       wTbl[to--] = split.ui32[1];
			}
			while(wordIdx >= 0) {
				split.ui32[1] = prevWord;
				split.ui32[0] = prevWord = (wordIdx >= 0) ? ((unsigned int *)table)[wordIdx--] : 0;
				// Shift using 64bit datatype so data is shifted through bits 32->31.
				split.ui64[0] <<= bitShft; // Shift bits higher.
				wTbl[to--] = split.ui32[1];
			}
			if (to >= 0) wTbl[0] = split.ui32[0];
			if (newTable) {
				_releaseTable();
				_maskData = newMaskData;
				_size  = needSize;
			}
		}
		_first += baseOffs;
		_last  += baseOffs;
		if (truncated)
			_updateLimits();
	}
}

//-----------------------------------------------------------------------------
/** 
* Convert the BitMask to string format
*/
//-----------------------------------------------------------------------------
std::string BitMask::str() const
{
	std::ostringstream theStream;
	theStream << (*this);
	return theStream.str();
}

//-----------------------------------------------------------------------------
/**
* Return number of bits (items) selected in the bitMask.
*/
//-----------------------------------------------------------------------------
unsigned int BitMask::numBits() const
{
	unsigned int num = 0;
	EntryType entry;
	const EntryType *table = _maskData.getTable(_size);
	for (int page = 0; (page < _size); page++) {
		// This is a fast way of counting the number of 1's in a word.
		// There is just one iteration for each set bit: X &= X-1 clears the
		// least significant bit set in X irrespective of bit position.
		for (entry = table[page]; entry != 0; entry &= entry - 1) {
			num++;
		}
	}
	return num;
}

//-----------------------------------------------------------------------------
/**
* Return number of bits (items selected) between bitNum1 and bitNum2.
*/
//-----------------------------------------------------------------------------
int BitMask::deltaBits(int bit1, int bit2) const
{
	bit1 -= (_base * _itemsPerEntry);
	bit2 -= (_base * _itemsPerEntry);
	int lidx, hidx, inc, delta = 0;
	if (bit1 < bit2) lidx = bit1, hidx = bit2, inc =  1;
	else             hidx = bit1, lidx = bit2, inc = -1;
	if (lidx < 0) lidx = 0;
	//return 1;
	if (hidx > lidx) {
		while (lidx <= _last) {
			const EntryType *table = _maskData.getTable(_size);
			EntryType val  = table[lidx / _itemsPerEntry];
			if (val == 0) {
				lidx += _itemsPerEntry;
				lidx &= _itemsEntryMsk; // Adjust to next Entry bit boundary.
			}
			else {
				EntryType mask8 = 0xff;
				EntryType mask1 = 1;
				// Shift needs to be applied separately for correct 64 bit operation.
				int offs = lidx % _itemsPerEntry;
				mask8 <<= offs;
				mask1 <<= offs;
				do {
					if ((val & mask8) == 0) { // Skip over next 8bits, if possible
						mask8 <<= 8;
						mask1 <<= 8;
						lidx   += 8;
						if (mask1 == 0) lidx &= _itemsEntryMsk; // Adjust to next 64 bit boundary.
					}
					else {
						do {
							if ((val & mask1) != 0)
							{
								if (lidx >= hidx)
									return delta;
								else
									delta += inc;
							}
							mask1 <<= 1;
							lidx++;
						}
						while ((mask1 & mask8) != 0);
						mask8 <<= 8;
					}
				} while ((mask1 != 0) && (lidx <= _last));
			}
		}
	}
	return delta;
}

//-----------------------------------------------------------------------------
/**
* Boolean operator to check for a specific bit, as:  if (BitMask[x])
*/
//-----------------------------------------------------------------------------
bool BitMask::operator[](int index) const
{
	index -= (_base * _itemsPerEntry);
	int page = (index / _itemsPerEntry);
	if ((index < 0) || (page >= _size)) return (0);
	const char *chartable = (const char *)_maskData.getTable(_size);
	return ((chartable[index / 8] & (1 << (index % 8))) != 0);
}

//-----------------------------------------------------------------------------
/**
* Return the index of the first intersect point, or -1 if no itersect.
*/
//-----------------------------------------------------------------------------
int BitMask::firstIntersect(const BitMask &rhs) const
{
	if (this == &rhs) return ((_first < 0) ? -1 : (int)(_first + (_base * _itemsPerEntry)));
	int i = BitMaskMax((rhs._base - _base), 0);
	int j = BitMaskMax((_base - rhs._base), 0);
	int count = BitMaskMin((_size-i), (rhs._size-j));
	if (count <= 0) return -1;
	const EntryType *table = _maskData.getTable(_size);
	const EntryType *rhstable = rhs._maskData.getTable(rhs._size);
	for ( ; (--count >= 0); i++, j++) {
		EntryType mask = (table[i] & rhstable[j]);
		if (mask != 0) {
			int k(0);
			for (; ((mask & 1) == 0); mask >>= 1, k++);
			return (k + ((i + _base) * _itemsPerEntry));
		}
	}
	return -1;
}

//-----------------------------------------------------------------------------
/**
* Boolean operator for an AND of any data. Set Intersection was:: (BitMask && BitMask)
*/
//-----------------------------------------------------------------------------
bool BitMask::hasIntersect(const BitMask &rhs) const
{
	if (this == &rhs) return (_first >= 0);
	int i = BitMaskMax((rhs._base - _base), 0);
	int j = BitMaskMax((_base - rhs._base), 0);
	int count = BitMaskMin((_size-i), (rhs._size-j));
	const EntryType *table = _maskData.getTable(_size);
	const EntryType *rhstable = rhs._maskData.getTable(rhs._size);
	for ( ; (--count >= 0); i++, j++) if (table[i] & rhstable[j]) return (1);
	return (0);
}

//-----------------------------------------------------------------------------
/**
* Boolean operator for set Exclusion. Boolean operation of ((bool) (BitMask ^ BitMask)) without temp-object creation.
*/
//-----------------------------------------------------------------------------
bool BitMask::hasConjunction(const BitMask &rhs) const
{
	if (this == &rhs) return (0);
	int i = 0, j = 0, cnt;
	const EntryType *table = _maskData.getTable(_size);
	const EntryType *rhstable = rhs._maskData.getTable(rhs._size);
	for (cnt = BitMaskMin((rhs._base - _base),     _size); (--cnt >=0);      i++) if (table[i])     return (1);
	for (cnt = BitMaskMin((_base - rhs._base), rhs._size); (--cnt >=0); j++     ) if (rhstable[j]) return (1);
	for (cnt = BitMaskMin((_size-i), (rhs._size-j));       (--cnt >=0); j++, i++) if (table[i] ^ rhstable[j]) return(1);
	for (;                                          (i < _size);      i++) if (table[i])     return (1);
	for (;                                      (j < rhs._size); j++     ) if (rhstable[j]) return (1);
	return (0);
}

//-----------------------------------------------------------------------------
/**
* Boolean operator for set Inclusive where rhs is fully included.
*/
//-----------------------------------------------------------------------------
bool BitMask::isInclusive(const BitMask &rhs) const
{
	if ((this == &rhs) || (rhs._first < 0)) return (1); // Null set is included in all sets.
	if (_first < 0) return (0); // Null set can not contain any setup other than null set.
	int i = BitMaskMax((rhs._base - _base), 0);
	int j = 0;
	const EntryType *table = _maskData.getTable(_size);
	const EntryType *rhstable = rhs._maskData.getTable(rhs._size);
	for (int offs = BitMaskMin((_base - rhs._base), rhs._size); (--offs >=0); j++) if (rhstable[j]) return (0);
	for (int cnt  = BitMaskMin((_size-i), (rhs._size-j)); (--cnt >=0); j++, i++)
		if (~table[i] & (table[i] ^ rhstable[j])) return(0);
	for (; (j < rhs._size); j++ ) if (rhstable[j]) return (0);
	return (1);
}

//-----------------------------------------------------------------------------
/**
* Assignment of the current index.  
*/
//-----------------------------------------------------------------------------
BitMask::iterator &BitMask::iterator::operator=(int bitNum)
{ 
	if (!_bitMask) return *this;
	_current = bitNum - (_bitMask->_base*_bitMask->_itemsPerEntry);
	if (!(*_bitMask)[bitNum]) {
		if (_current < _bitMask->_first) _current = -1;
		else _next(1);
	}
	return *this;
}

//-----------------------------------------------------------------------------
/**
* Private iteration to next, updates the _current index to the next item in the BitMask, or -1 if none.
*/
//-----------------------------------------------------------------------------
BitMask::iterator &BitMask::iterator::_next(int delta)
{
	if ((_current >= -1) && (_bitMask)) {
		_current++;
		const EntryType *table = _bitMask->_maskData.getTable(_bitMask->_size);
		while (_current <= _bitMask->_last) {
			EntryType val  = table[_current / _iPerEntry()];
			if (val == 0) {
				_current += _iPerEntry();
				_current &= _iEntryMsk(); // Adjust _current to next entry bit boundary.
			}
			else {
				EntryType mask8 = 0xff;
				EntryType mask1 = 1;
				// Shift needs to be applied separately for correct 64 bit operation.
				int offs = _current % _iPerEntry();
				mask8 <<= offs;
				mask1 <<= offs;
				do {
					if ((val & mask8) == 0) { // Skip over next 8bits, if possible
						mask8 <<= 8;
						mask1 <<= 8;
						_current += 8;
						if (mask1 == 0) _current &= _iEntryMsk(); // Adjust _current to next entry boundary.
					}
					else {
						do {
							if (((val & mask1) != 0) && (--delta <= 0)) return *this;
							mask1 <<= 1;
							_current++;
						}
						while ((mask1 & mask8) != 0);
						mask8 <<= 8;
					}
				} while ((mask1 != 0) && (_current <= _bitMask->_last));
			}
		}
	}
	if (_bitMask) _current = _bitMask->_last+1;
	return *this;
}

//-----------------------------------------------------------------------------
/**
* Private iteration to prev, updates the _current index to the prev item in the BitMask, or -1 if none.
*/
//-----------------------------------------------------------------------------
BitMask::iterator &BitMask::iterator::_prev(int delta)
{
	_current--;
	if ((_bitMask) && (_current >= _bitMask->_first) && (_current < (_bitMask->_size * (int)_iPerEntry()))) {
		const EntryType *table = _bitMask->_maskData.getTable(_bitMask->_size);
		while (_current >= 0) {
			EntryType val  = table[_current / _iPerEntry()];
			int offs = _current % _iPerEntry();
			if (val == 0) _current -= (offs +1); // Adjust to next 64 bit boundary.
			else {
				EntryType mask8 = 0xff;
				EntryType mask1 = 1;
				// Shift needs to be applied separately for correct 64 bit operation.
				mask1 <<= offs;
				offs -= 7;
				if      (offs > 0) mask8 <<=  offs;
				else if (offs < 0) mask8 >>= -offs;
				do {
					if ((val & mask8) == 0) { // Skip over next 8bits, if possible
						mask8 >>= 8;
						mask1 >>= 8;
						_current -= ((mask1 == 0) ? ((_current % _iPerEntry())+1) : 8);
					}
					else {
						do {
							if (((val & mask1) != 0) && (--delta <= 0)) return *this;
							mask1 >>= 1;
							_current--;
						}
						while ((mask1 & mask8) != 0);
						mask8 >>= 8;
					}
				} while ((mask1 != 0) && (_current >= 0));
			}
		}
	}
	_current = -1;
	return *this;
}

//-----------------------------------------------------------------------------
/**
* Delta between self and a compatible bitMask iter.
*/
//-----------------------------------------------------------------------------
int BitMask::iterator::_delta(const BitMask::iterator &rhs) const
{
	if ((_current >= 0) && (rhs._current >= 0)) { // Get true bit number from Rhs.
		int rhsBit = rhs._current + (rhs._bitMask->_base * rhs._iPerEntry());
		if ((*_bitMask)[rhsBit]) // Assure rhsBit is selected in our bitMask.
			return _bitMask->deltaBits(rhsBit, (_current+(_bitMask->_base*_iPerEntry())));
	}
	return 0;
}


// use namespace and not absolute name because of doxygen warning
namespace LTXC { 
	namespace Cosmos {
		//-----------------------------------------------------------------------------
		/**
		* Print BitMask into a stream operator as:  0, 5, 10-17, 20,22..28, 31
		*/
		//-----------------------------------------------------------------------------
		std::ostream &operator<<(std::ostream &str, BitMask const &bitmask)
		{
			int needComma = 0; // Flag to print , between numbers.
			// To detect and print as sequences,
			int seqStart = bitmask._first; //  Start current sequence.
			int seqSize  =  0; //  Sequence step size.
			int seqLast  = -1; //  Last valid value in sequence.
			int currNum  = seqStart + 1;	// Current value, which could break sequence.
			// causing a print to be needed.

			// Base offset to add to all values.
			int baseOffset = bitmask._base * bitmask._itemsPerEntry;
			int nBits      = bitmask._size * bitmask._itemsPerEntry;

			if (seqStart < 0) return str;	// Nothing to print.

			str << std::dec; // Output in decimal.
			const char *chartable = reinterpret_cast<const char *>(bitmask._maskData.getTable(bitmask._size));
			bool done  = 0;
			while (!done) {
				for ( ; (currNum < nBits); currNum++) 
					if (chartable[currNum/8] & (1 << (currNum % 8)))
						break;
				if (currNum > bitmask._last) done = 1;

				if ((!done) && (seqLast < 0)) {
					seqLast = currNum++;
					seqSize = seqLast - seqStart;
				}
				else {
					int currStep = currNum - seqLast;
					if ((!done) && (currStep == seqSize)) {
						seqLast = currNum++;
						if (currNum > bitmask._last) done = 1;
					}
					// Done or sequence broken.
					if ((done) || (currStep != seqSize)) {
						// Comma not needed before first number
						if (needComma) str << ", ";
						needComma = 1;

						str << (seqStart+baseOffset);	// Output first number.

						if (seqLast > seqStart) {
							int nextSeqNum = seqStart + seqSize;
							if ((seqLast == nextSeqNum) && (!done)) {
								seqStart = seqLast;	// Detected new sequence start.
								seqLast  = currNum++;
								seqSize  = seqLast - seqStart;
							}
							else {
								if ((seqLast > nextSeqNum) && (seqSize == 1)) str << "-";
								else                                          str << ",";

								// For non-consequtive sequence, put seqSize number in buffer
								if (seqSize > 1) {
									nextSeqNum += seqSize;
									if (seqLast >= nextSeqNum) {
										if (seqLast == nextSeqNum) str << " ";
										str << (seqStart+seqSize+baseOffset);
										if (seqLast > nextSeqNum) str << "..";
										else if (done) str << ",";
									}
								}
								if ((seqLast == nextSeqNum) && (!done)) {
									seqStart = seqLast;	// Detected new sequence start.
									seqLast  = currNum++;
									seqSize  = seqLast - seqStart;
								}
								else {
									if (seqLast <= nextSeqNum) str << " ";
									str << (seqLast + baseOffset);
									seqStart = currNum++;
									seqLast  = -1;
								}
							}
						}
						else if (done) break;
					}
				}
			}
			return str;
		}
	}
}
