#ifndef FLATARRAY_HXX
#define FLATARRAY_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: FlatArray.hxx

	Created: Mark Deome, 4-30-93

	Purpose: <a description for someone who doesn't know what
		this module does, or why it was developed>

	Example: <show how it is used>

	Performance: <time and / or space measurements>

	Bugs:	<if you know any, describe them here>

	Limitations & Side effects: <cautions to the user>
               This class has a requirement that the default state of the
                class contained within it be all zeros in data. This makes
                it limited for some usages. If the container classes are
                designed correctly, this class is very advantageous for interface
                with RTTS drivers in the TPA Code.

	Coding and Maintenance Information: <notes to however may maintain this>

	History:
		<Short entry for each revision, initials, date and nature of change>

 ***************************************************************************/


#include <PrimitiveArrays.hxx>

class EVO_NullToken;				/* Used to satisfy the compiler */

class FlatArray : public BaseSharedObject
/*
 *	A shared, resizeable array of flat data structures
 *
 */
{
    private:
	int		DataWordSize;		/* how many words long is the class */
	IntArray	Data;

        FlatArray (const FlatArray &);  

    public:
        FlatArray (const ev_ShmDebugInfo&, int class_byte_size = sizeof (int), int step = 1, int start = 0);
        FlatArray (const FlatArray &, const ev_ShmDebugInfo&);
        ~FlatArray ();
        FlatArray &operator= (const FlatArray &other);		/* Assignment operator */

        EVO_NullToken   &operator[] (int index);
	boolean		Valid (int index) const;
        EVO_NullToken   *GetArray () const;
        void            *GetArray (int &NumBytes) const;	/* Used to get Array for tester RPC */
        int             GetSize () const;
        void            Skootch (int index);
        void            Squeeze (int index);
	int		FindEmpty (int start=0);
        int             LargestDefined () const;
        void            PreSize (int index);
        void            Zap (int index);

	int		GetDataWordSize () const;
};
inline int FlatArray::GetDataWordSize () const			{ return DataWordSize; };

#endif
