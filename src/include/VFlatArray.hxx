#ifndef VFLATARRAY_HXX
#define VFLATARRAY_HXX

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: VFlatArray.hxx

	Created: Niraj Rangwala, 09-05-2002

	Purpose: Virtual memory counterpart of FlatArray.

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

#ifndef VIRTARRAY_HXX
#include <dev/VirtArray.h>
#endif

class EVO_NullToken;				/* Used to satisfy the compiler */

class VFlatArray
/*
 *	A resizeable array of flat data structures
 *
 */
{
private:
    int		DataWordSize;			/* how many words long is the class */
    VIntArray	Data;

public:
    VFlatArray (const ev_ShmDebugInfo&, int class_byte_size = sizeof (int), int step = 1, int start = 0);
    VFlatArray	(int class_byte_size = sizeof (int), int step = 1, int start = 0);
    VFlatArray	(const VFlatArray &);		/* Copy constructor    */
    VFlatArray &operator= (const VFlatArray &);	/* Assignment operator */
    ~VFlatArray	();

    EVO_NullToken	&operator[] (int index);
    EVO_NullToken	*GetArray () const;
    int			 GetSize () const;
    void		 Skootch (int index);
    int			 LargestDefined () const;

    void		 PreSize (int index);
    void		 Zap (int index);
    int			 GetDataWordSize () const;
};

/* *************************************************************************** */

// ---------------------------------------------------------------------------
// Class:   VFlat2dArray
// Purpose: A resizeable 2d array of flat data structures
// ---------------------------------------------------------------------------
class VFlat2dArray
{
private:
    VIntPtrArray List;
    int       astep;
    int       bstep;
    int       astart;
    int       bstart;
    int	      DataWordSize;		/* how many words long is the class */

public:
    VFlat2dArray (int class_byte_size = 0, int a_step_size = 1, int a_start_size = 0, int b_step_size = 1, int b_start_size = 0);
    VFlat2dArray (const VFlat2dArray &other_array);
    VFlat2dArray &operator= (const VFlat2dArray &other_array);
    ~VFlat2dArray ();

    // This is the normal way a user uses this class. Using this[a][b] acts as
    // a 2d array lookup and returns what VFlatArray::operator[] does.
    VFlatArray &operator[] (int index);
    // This is the const version of subscript [] operator. Nothing in the class
    // is modified no resize, no pre-allocation.
    const VFlatArray &operator[] (int index) const;

    // Returns how long the list is (as presently allocated - may be longer then the highest index used)
    int GetSize () const;

    // Wipe out all contents and free all memory.
    void Zap ();
}; // class VFlat2dArray

#endif
