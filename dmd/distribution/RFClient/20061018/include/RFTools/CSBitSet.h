/*======================================================================*
 |                                                                      |
 | Copyright (C) 2003, Credence Systems Corp.                           |
 | 7899 Lexington Drive, Suite 201                                      |
 | Colorado Springs, CO 80920                                           |
 |                                                                      |
 | All rights reserved.                                                 |
 | The source code contained in this file is a proprietary trade secret |
 | of Credence Systems Corp. No part of this program may be copied,     |
 | transmitted, or duplicated by any means without prior written        |
 | approval of Credence Systems Corp.                                   |
 |                                                                      |
 *======================================================================*/

#ifndef CSBitSet_h
#define CSBitSet_h

// Credence headers
#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "CSTypes.h"

INTERNAL_USE_FILE

/*======================================================================*

    CSBitSet32

    Class that provides a set of 32 bits that can be set (value of one)
    or cleared (value of zero) individually.  This can be used to implement
    a mask, set of states or any functionality that requires a group of
    logical boolean values in a minimal space.

 *======================================================================*/
class RFTOOLS_LINKSPEC CSBitSet32
{

public:

/*======================================================================*
    Default constructor
 *======================================================================*/
    CSBitSet32();

/*======================================================================*
    Initial value constructor
 *======================================================================*/
    CSBitSet32
    (
        CSUInt32 initialValue
    );

/*======================================================================*
    Destructor
 *======================================================================*/
    virtual ~CSBitSet32();

/*======================================================================*
    Changes a bit based upon the operation flag 
 *======================================================================*/
    void ChangeBit
    (
        CSUInt32            bitPos,     // [in] Bit position (0..31)
        CSBoolean           operation   // [in] True to set, false to clear
    );

/*======================================================================*
    Clears all bits in bitset to zero values
 *======================================================================*/
    void ClearAllBits();

/*======================================================================*
    Clears a single bit in bitset to zero value
 *======================================================================*/
    void ClearBit
    (
        CSUInt32            bitPos      // [in] Bit position (0..31)
    );

/*======================================================================*
    Flips all bits in bitset (ones become zeros, zeros become ones)
 *======================================================================*/
    void FlipAllBits();

/*======================================================================*
    Flips a single bit in bitset (one becomes zero, zero becomes one)
 *======================================================================*/
    void FlipBit
    (
        CSUInt32            bitPos      // [in] Bit position (0..31)
    );

/*======================================================================*
    Returns value cast as CSUInt32
 *======================================================================*/
    CSUInt32 GetValue() const;

/*======================================================================*
    Returns true if bit in bitset at passed position is a zero
 *======================================================================*/
    CSBoolean IsBitClear
    (
        CSUInt32            bitPos      // [in] Bit position (0..31)
    ) const;

/*======================================================================*
    Returns true if bit in bitset at passed position is a one
 *======================================================================*/
    CSBoolean IsBitSet
    (
        CSUInt32            bitPos      // [in] Bit position (0..31)
    ) const;

/*======================================================================*
    Sets all bits in bitset to one value
 *======================================================================*/
    void SetAllBits();

/*======================================================================*
    Sets a single bit in bitset to a one value
 *======================================================================*/
    void SetBit
    (
        CSUInt32            bitPos      // [in] Bit position (0..31)
    );

/*======================================================================*
    Sets with CSUInt32 value 
 *======================================================================*/
    void SetValue
    (
        CSUInt32            value       // [in] 32 bit value
    );

private:

    void VerifyBitPos(CSUInt32 bitPos, const CSChar* methodName) const;

    CSUInt32                m_bitset;
};

#endif
