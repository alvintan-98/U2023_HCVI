#ifndef ARRAYELEM_HXX
#define ARRAYELEM_HXX

//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: Definition of basic Array building block
//  History:     
//    11/25/98 EvB Created
//
//**************************************************************************

class ArrayElem {
public:
// private:
    // These are declared private to remind you to redefine them in whatever
	// Data type you want to use in an Array.
	ArrayElem& clear(void) { return *this; }
	ArrayElem(const ArrayElem&) { }
    ArrayElem& operator =(const ArrayElem&) { return *this; }
	int operator ==(const ArrayElem&) const { return 0; }
public:
    ArrayElem(void) { }
    ~ArrayElem(void) { }
};

#endif /* ARRAYELEM_HXX */
