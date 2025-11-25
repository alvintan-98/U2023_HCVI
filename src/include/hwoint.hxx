#ifndef OINT_HXX
#define OINT_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: oint.hxx - include file for the object interpretters.

	Created: Don Organ - April 22, 1990

	History:
	    10-28-93  vas  Revised for multiple TPAs

 ***************************************************************************/
#include <car.h>
#include "param_interchange.h"
#include <expr.hxx>

#include <array_typedefs.hxx>
 /* There is a hierarchy in the Cell interpreter. Cell gets the name from a rectangle in a
    spreadsheet. In the levels tool, for example, a Cell has a single value and corresponds to a
    resource (such as DVH) for a pin group. This is the granularity of HWCell information - a
    value, resource, instance (and possibly a range). A HWCellList is an array of associated
    HWCells, such as all the Cells in a levels tool. HWCellLists normally correspond to a single
    enVision object. 
  */

/***************************************************************************
			class ev_HwCellList
 ***************************************************************************/
 /* A one dimensional array of cells. Each cell contains a pointer to an expression, a RTTS
    enumeration, a instance (pin #), a range (timeset #) etc. By keeping access to the information
    in this consistent organization, it is readily processed (checked for validity, sent to tester,
    optimized, etc.). The array is kept sorted by a sort key. Normally this is not important, but
    does provide a way to guarentee sequence (may be important for power supply sequenceing). */

class EV_Mcl;
class EV_MultiSSMcl;
class ev_HwCell;			/* Corresponds to information in a single cell. This class
				          is essentially private to ev_HwCellList. */

enum EV_HWCellListEnum {
    ev_HWCL_NoStatus      = 0x0,
    ev_HWCL_NeedsTCDriver = 0x1
};


class ev_HwCellList : public BaseSharedObject
{
  friend class EV_Mcl;
  friend class EV_MultiSSMcl;
  private:
    ev_HwCellPtr list_ptr;		/* Pointer to memory which is the array of ev_HwCells */
    int list_length;			/* How much space has been allocated (room for # of cells). */
    int number_of_cells;		/* How many cells are actually in the list (must be <= list_length) */
    EV_HWCellListEnum status;

    ev_HwCell *operator[] (int);	/* Way to access the Nth ev_HwCell in the array.
                                        Caution: This extends the list if necessary. This may do two
                                        things: 1) take awhile (if copying to a new location is
                                        required), 2) screw up existing references (since the list
                                        may be moved). In particular, constructs such as
                                        *object[x] = *object[y] since the compiler may evaluate either
                                        side first and the 2nd call may extend (and move) the list,
                                        invalidating the first reference. */

    boolean AddHwCell (const Expr *,
                       const EVO_PinGroupExpr *instance,
                       int resource,
                       int range,
                       double sort,
                       boolean check_redundant,
                       int hwType,
                       int property_id,
                       intptr_t driver_id,
		       		   unsigned int flags);

  public:
    ev_HwCellList ();
    /* Locate an object at this location - you must
    allocate the memory - must be called with the
    new operator. */
    ~ev_HwCellList ();		/* You must deallocate the memory. */

    void Zap();			/* Truncate list to 0 length. */

    boolean AddHwCell (ev_HwCell *cell);
    boolean AddHwCell (ev_HwCell *cell, boolean check_redundant);
    boolean AddHwCell (const Expr *,
                       const EVO_PinGroupExpr *instance,
                       int resource,
                       int range,
                       double sort = 0.0,
                       int hwType = -1,
                       int property_id = -1,
                       intptr_t driver_id = 0);
    boolean RemoveHwCell (EVO_PinGroupExpr *instance, int resource, int range = 0);
 
    boolean RemoveHwCell (EVO_PinGroupExpr *instance, const ExprPtr &resource, int range = 0);

    /* Reverse of the above. Returns FALSE if the cell is not found. */

    int NumberOfCells ()		{ return number_of_cells; };
    /* How many valid cells are in the list (the
    actual amount of memory allocated may be more than this. */
    int GetSize ()			{ return list_length; };
    /* How much space is in the list? Intended only for testing
    and internal use - use NumberOfCells() instead. */
    int GetResource (int sequence_no);/* The resource number of the indicated HwCell in the array. */
    void SetResource (int sequence_no, int resource);
    EVO_PinGroupExpr *GetInstance (int sequence_no);
    int GetInstanceID (int sequence_no);
    Expr *GetExpr(int sequence_no);
    int GetRange(int sequence_no);
    bool HasSharedResources() const;

				/* Find the offset position of a cell */
    int GetCellPosition (EVO_PinGroupExpr *instance, int resource, int range) const;
				/* Add a blocking attribute to this range. If to = -1, then only
				   add it to the from position. */
    void SetBlockNumber (int num, int from, int to = -1);
				/* Reset any blocking number matching num. If num = -1, then reset
				   all blocking numbers. Value of zero is reset number (no block) */
    void ResetBlockNumber (int num = -1);

    int GetBlockNumber (int cell);
    int FindFirstBlock ();

#if !PHASE_EV_LIB
    void Execute (ev_Car **,
                  int32,
                  boolean ProcessError = TRUE,
                  boolean IsChanged = FALSE,
                  boolean do_param_check = TRUE);
    // Send this list to the hardware. For multiple TPAs. Parameters: array of
    // micro-fifo pointers and count 

    void Execute (boolean ProcessError = TRUE, boolean do_param_check = TRUE, boolean OINT_SS = FALSE);
    void Execute (int32&, int32&, ev_Car **, int32&, boolean ProcessError = TRUE, boolean IsChanged = FALSE, boolean do_param_check = TRUE, boolean OINT_SS = FALSE);	
								/* Send this list to the hardware. For multiple TPAs.
                                                                   Parameters: array of micro-fifo pointers and count */

    //	1. alloc the car
    //	2. call Execute(ev_Car **);
    //	3. dealloc the car

    void ExecuteIfChanged ();       /* Same as Execute above but will only write changing expressions */
    int  ExecuteUnison();
    void UpdateLastLevels();

#endif

    ev_HwCell *GetCell (int sequence_no) {	/* Primarily for testing */
        return (sequence_no >= 0) && (sequence_no < number_of_cells) ?
                               (*this)[sequence_no] : NULL; };
    void DebugDump (FILE * fout, int indent = 0) const;

    void ChangeSortNumber(EVO_PinGroupExpr *instance, double oldsort, double newsort);
    // given an instance, an old sort value, and a new sort value, change the sorting scheme
    // of some of the exprs
//    void* operator new(size_t, ev_HwCellList* where) { return where; }
    EV_HWCellListEnum GetHWCellListStatus () const;

};				       /* ev_HwCellList */




#endif

