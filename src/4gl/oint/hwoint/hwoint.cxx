/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: hwoint.cxx - Hardware Object Interpretters.

	Created: Don Organ - April 22, 1990

	Purpose: These object interpretters take information defined
		in an enVision object, and send it to the tester hardware.

	History:
	    11-02-93  vas  Revised to process HwCell data in parallel for multiple TPAs
	    05-04-94  vas  Improved bad hardware cell value error message
             7-21-94  vas  Corrected error in micro-fifo allocation for D100 w/TPA1 only
            10-31-95  vas  Revised for D100 (Multisite)
            11-22-96  vas  Added special routines to reg_limits.cxx (SPR LTXtr0xxxx)
            04-07-97  RST  Added AutoProfiler.
            07-29-97  MWS  Removed M_TPA code.
            08-30-97  Niro Added call to GetParamCheckLimit to get actual parameter values
                           checked by the Parameter check routine. (SPR LTXtr08276)
            09-12-97  Niro Added additional parameter "Parameter Name" to the message
                           "RTUS_HWOINT_PARAM_ERR". Also checked for valid BaseSymbolName.
                           (SPR LTXtr08276)
            06-11-99  vas  Added special callback for 'sp_config" routines for reg_limits.cxx (SPR LTXun04682)

 ***************************************************************************/
#include <stdio.h>
#include <etic/EVe_MultiCar.hxx>
#if !defined(PHASE_EV_LIB)
#endif
#include "BasicVarInterface.h"
#include "UTL_ModelInterface.h"
#include "dev/UTLStoredStatesManager.h"
#include <EV_RuntimeParamCheck.hxx>


using namespace UTL;
/****************************************************************************************
			ev_HwCell
 ****************************************************************************************/
 /* This class defines each individual HWCell. This class should be considered a private member of
    the ev_HwCellList. */

class ev_HwCell
{
   private:
      ExprPtr expression;                      /* Pointer to the expression (normally the expression is in
                                                  an enVision object. */
      EVO_PinGroupExprPtr instance;      	/* typically pins or power supply # */
      int resource;		       	/* Which hardware to affect */
      int range;			       	/* range or timeset, not used for all resources */
      double sort;		       		/* lowest (negative) numbers first */
      int block_num;				/* Used to block a group of cells to act as one */
      int DomainId;
      unsigned int  Flags;
      int HwType;					/* ID of a HW type registered by the driver */
      int PropertyID;				/* ID of a driver property to call */
      intptr_t DriverID;			/* ID of a driver that has the above property */

   public:
      ev_HwCell ( const Expr *,
                  int new_resource,
                  const EVO_PinGroupExpr * new_instance = NULL,
                  int new_range                   = -1,
                  double new_sort                 = 0.0,
		  int domain_id              = EVr_INVALID_SEGCXT_ID,
		  unsigned int flags  = ev_hwcell_flags_no_flags,
          int hwType = -1, int property_id = -1, intptr_t driver_id = 0);
      ev_HwCell ();

      ~ev_HwCell ();

#if !defined(PHASE_EV_LIB)
      void Execute (ev_Car**,
                    ev_Car**,
                    int32,
                    boolean ProcessError   = TRUE,
                    boolean IfChanged      = FALSE,
                    boolean do_param_check = TRUE);
      // Puts the Cell information into the CAR. The CAR is normally in a TPA FIFO
      // (CAR is Cell Activation Record. Input parameters are an array of fifo
      // pointers and count of number of pointers 
#endif

      int GetResource () {
         return resource;
      };
      void SetResource (int value ) {
         resource = value;
      };
      EVO_PinGroupExpr *GetInstance () {
         return instance.dref ();
      };
      int GetInstanceID () {
         EVO_PinGroupExpr *ii = instance.dref ();
         if (ii != NULL)
            return ii -> GetPGID ();
         else
            return -1;
      }
      int GetSort () {
         return (int)sort;
      };

      int GetRange () {
         return range;
      };


      Expr *GetExpr () {
         return expression.dref ();
      };

      void SetExpr (const Expr *ee) {
         if (ee != NULL)
            expression = *ee;
      };

      void SetBlockNum (int num) {
         block_num = num;
      }

      void ResetBlockNum () {
         block_num = 0;
      }

      int GetBlockNum () const {
         return block_num;
      }

      void SetDomainId (int domain_id) {
         DomainId = domain_id;
      }

      int GetDomainId () const {
         return DomainId;
      }

      void SetFlags (unsigned int flags) {
	  Flags = flags;
      }

      unsigned int GetFlags () const {
         return Flags;
      }
      int GetHwType() const {
            return HwType;
      }

      int GetPropertyID() const {
            return PropertyID;
      }

      intptr_t GetDriverID() const {
            return DriverID;
      }

      void Zap ();

      void DebugDump (FILE * fout, int  indent = 0);

      void* operator new(size_t, ev_HwCell* where) { return where; }
};				       /* ev_HwCell */



/*-------------------------------------------
	ev_HwCell()
  -------------------------------------------*/
ev_HwCell::
ev_HwCell ()
{
   TR_DEBUG2 (OINT, BIT_0, 0,
              "Enter ev_HwCell::ev_HwCell(), this=%0*x",
              int(sizeof(uintptr_t)<<1), this);
    expression.SetNull(); 
    resource = -1;
    instance.SetNull(); 
    range = -1;
    TR_DEBUG2 (OINT, BIT_0, 0,
               "Exit  ev_HwCell::ev_HwCell(), this=%0*x", int(sizeof(uintptr_t)<<1), this);
    sort = 0.0;
    block_num = 0;
    DomainId = EVr_INVALID_SEGCXT_ID;
    Flags  = ev_hwcell_flags_no_flags;
    HwType = -1;
    PropertyID = -1;
    DriverID = 0;
};				       /* ev_HwCell::ev_HwCell() */


/*-------------------------------------------
	ev_HwCell()
  -------------------------------------------*/
ev_HwCell::
ev_HwCell (const Expr * ep,
           int new_resource,
           const EVO_PinGroupExpr * new_instance,
	   int new_range, double new_sort, int domain_id, unsigned int flags, 
       int hwType, int property_id, intptr_t driver_id)
{
    expression = ExprPtr(ep);
    resource   = new_resource;

    instance = EVO_PinGroupExprPtr(new_instance);
    range    = new_range;
    sort     = new_sort;
    block_num = 0;
    DomainId = domain_id;
    Flags = flags;
    HwType = hwType;
    PropertyID = property_id;
    DriverID = driver_id;
};				       /* ev_HwCell::ev_HwCell() */


/*-------------------------------------------
	~ev_HwCell()
  -------------------------------------------*/
ev_HwCell::
~ev_HwCell ()
{
    TR_DEBUG2 (OINT, BIT_2, 0, "Enter ev_HwCell::~ev_HwCell() this=%0*x", int(sizeof(uintptr_t)<<1), this);
    TR_DEBUG2 (OINT, BIT_2, 0, "Exit  ev_HwCell::~ev_HwCell() this=%0*x", int(sizeof(uintptr_t)<<1), this);
};				       /* ev_HwCell::~ev_HwCell() */

/*-------------------------------------------
	Zap()
  -------------------------------------------*/
void ev_HwCell::
Zap ()
{
    expression.SetNull(); 
    resource = -1;
    instance.SetNull(); 
    range = -1;
    sort = 0.0;
    block_num = 0;
    DomainId = EVr_INVALID_SEGCXT_ID;
    Flags  = ev_hwcell_flags_no_flags;
    HwType = -1;
    PropertyID = -1;
    DriverID = 0;
};				       /* ev_HwCell::Zap() */

#if !defined(PHASE_EV_LIB)
/*-------------------------------------------
	Execute()
  -------------------------------------------*/
 /* Execution is just putting the appropriate information in the CAR. The CAR should be in a TPA
    packet initialized by the calling routine. The calling routine is responsible for all
    handshaking with the reader. */
void ev_HwCell::
Execute (ev_Car** car_struct,
         ev_Car** car_ptr_array,
         int32 num_fifo_ptrs,
         boolean ProcessError,
         boolean IfChanged,
         boolean do_param_check)
{
}
#endif

/*-------------------------------------------
	DebugDump()
  -------------------------------------------*/
void ev_HwCell::
DebugDump (FILE * fout, int indent)
{
    Expr *value_expr_ptr = expression.dref ();
    EVO_PinGroupExpr *group = instance.dref ();
    reg_names reg = (reg_names)resource;
    int otherTG = 0;
    // Only if upper 4 bits have other TG, process it. The 2nd condition is to ensure
    // the Timeset value is valid (between : 0 to 127 and not above that)
    if ((range & 0xF0000000) && ((range & 0x0FFFFF80) == 0)) {
	otherTG = (range & 0xF0000000) >> 28;
    }
    // Following is commented out as at present we are not going to support Splitting of
    // OnHigh/OnLow for Dynamic Markers. The split is supported only for Static Markers,
    // which puts it in range (and taken out in above logic). For Dynamic it used to come
    // inside reg name (not supported at present).
    //     if (reg & 0xF0000000) {
    //         otherTG = (reg & 0xF0000000) >> 28;
    //     }

    fprintf (fout, "%s%2g %12d:", EV_NS(BaseSharedObject::Indent (indent)), sort, reg);

    fprintf (fout, "0x%08x  %c  %-40s %-40s %12d",
	     range, 
	     ((otherTG == 0) ? ' ' : ('0' + otherTG)),
             EV_NS(group == NULL ? "NULL" : group->Id()),
	     EV_NS(value_expr_ptr == NULL ? "NULL" : value_expr_ptr->Id() ), 
	     block_num);

    if (DomainId != EVr_INVALID_SEGCXT_ID) {
	fprintf (fout, ", DomainId = %d", GetDomainId ());
    }
    fprintf (fout, ", Flags = 0x%x", GetFlags ());
    int Type = GetHwType();
    int hw_id = ((Type >> UTL_MCL_HWID_SHIFT) & UTL_MCL_HWID_MASK);
    int mcl_attr = ((Type >> UTL_MCL_ATTR_SHIFT) & UTL_MCL_ATTR_MASK);
    fprintf (fout, ", HwType = %d:%d", mcl_attr, hw_id);
    fprintf (fout, ", PropertyID = %d", GetPropertyID());
    fprintf (fout, ", DriverID = %ld", GetDriverID());
    fprintf (fout, ", ExprType = %d", (value_expr_ptr != NULL) ? value_expr_ptr->GetFundementalType() : -1);
    fprintf (fout, "\n");
};				       /* ev_HwCell::DebugDump() */








/****************************************************************************************
			ev_HwCellList
 ****************************************************************************************/


/*-------------------------------------------
	ev_HwCellList()
  -------------------------------------------*/
ev_HwCellList::
ev_HwCellList () : BaseSharedObject()
{
   TR_DEBUG2 (OINT, BIT_8, 0, "Enter ev_HwCellList::ev_HwCellList() this=%0*x",
              int(sizeof(uintptr_t)<<1), this);
   list_ptr.SetNull();
   list_length     = 0;
   number_of_cells = 0;
   status          = ev_HWCL_NoStatus;
   TR_DEBUG2 (OINT, BIT_8, 0, "Exit  ev_HwCellList::ev_HwCellList() this=%0*x",
              int(sizeof(uintptr_t)<<1), this);
}




/*-------------------------------------------
	~ev_HwCellList()
  -------------------------------------------*/
ev_HwCellList::
~ev_HwCellList ()
{
    TR_DEBUG2 (OINT, BIT_10, 0, "Enter ev_HwCellList::ev_HwCellList(location=%08x) this=%0*x", int(sizeof(uintptr_t)<<1), this);
    if (!list_ptr.IsNull())
	list_ptr.free ();
    TR_DEBUG2 (OINT, BIT_10, 0, "Exit  ev_HwCellList::ev_HwCellList(location=%08x) this=%0*x", int(sizeof(uintptr_t)<<1), this);
};				       /* ~ev_HwCellList() */


/*-------------------------------------------
	operator[]
  -------------------------------------------*/
ev_HwCell *ev_HwCellList::
 operator[] (int index) {
    TR_DEBUG3 (OINT, BIT_12, 0, "Enter ev_HwCellList::operator[%d] this=%0*x", index, int(sizeof(uintptr_t)<<1), this);
    tr_assert (index >= 0);	       /* HELP - Should we check for a maximum size too? */

    if (index >= list_length) {	       /* List must be extended? */
	int old = list_length;	       /* Remember this so we can initialize all new elements */

	if (list_length == 0) {
	    tr_assert (list_ptr.IsNull());
	    list_length = index + 1;
	    list_ptr.malloc (list_length * sizeof (ev_HwCell), BASE_SHMINFO);
	}
	else {
	    /* Allocate more than necessary - assume if the list is being extended now, it
	       is likely to be extended again soon. Realloc() can be slow. This alleviates the
	       penality if a user does something like "for(i=0;i<xx;i++) my_HwCellList[i] = zz"
	       since realloc would be called at each step in the for loop. */
            int bump = ((list_length / 64) + 1) * 8;            /* bump up by 12.5% */
            if (bump > 1024) bump = 1024;                       /* up to 1024 steps */
            list_length = index + bump;
	    list_ptr.realloc (list_length * sizeof (ev_HwCell), BASE_SHMINFO);
	}			       /* if list_length == 0 else */

	/* NULL out newly created elements */
	ev_HwCell *ptr = (ev_HwCell *) list_ptr.dref ();

	for (int ii = old; ii < list_length; ii++)
	    (void) new(&ptr[ii]) ev_HwCell();
    }				       /* if index > list_length */

    /* The array is now properly sized - just calculate the return value. */
    ev_HwCell *ptr = (ev_HwCell *) list_ptr.dref ();
    if (ptr == NULL) return NULL;

    ev_HwCell *return_ptr = &ptr[index];

    TR_DEBUG5 (OINT, BIT_12, 0, "Exit  ev_HwCellList::operator[%d] this=%0*x, result=%0*x",
	       index, int(sizeof(uintptr_t)<<1), this, int(sizeof(uintptr_t)<<1), return_ptr);
    return return_ptr;

};				       /* ev_HwCell &ev_HwCellList::operator[] */

/*-------------------------------------------
	AddHwCell()
  -------------------------------------------*/
boolean ev_HwCellList::
AddHwCell (ev_HwCell *cell)
{
    return AddHwCell(cell, FALSE);
}

boolean ev_HwCellList::
AddHwCell (ev_HwCell *cell, boolean check_redundancies)
{
    boolean rval = FALSE;
    if (cell != NULL)
    {
        rval = AddHwCell(cell->GetExpr(),
                         cell->GetInstance(),
                         cell->GetResource(),
                         cell->GetRange(),
                         cell->GetSort(),
                         check_redundancies,
                         cell->GetHwType(),
						 cell->GetPropertyID(),
						 cell->GetDriverID(),
						 cell->GetFlags());
    }
    return rval;
}

boolean ev_HwCellList::
AddHwCell (const Expr * ep,
           const EVO_PinGroupExpr * instance,
           int resource,
           int range,
           double sort,
           int hwType,
           int property_id,
           intptr_t driver_id)
{
    return AddHwCell(ep,instance,resource,range,sort, FALSE, hwType, property_id, driver_id, 0);
}


boolean ev_HwCellList::
AddHwCell (const Expr * ep,
           const EVO_PinGroupExpr * instance,
           int resource,
           int range,
           double sort,
           boolean check_redundancies,
           int hwType,
           int property_id,
           intptr_t driver_id,
	   	   unsigned int flags)
{


    const int id = instance ? instance -> GetPGID () : 0;


    int slot_to_use = number_of_cells;
    int end_of_list = number_of_cells;
    
    if (check_redundancies)
    {
        /* First, scan list, lookig for appropriate slot to insert into. Also, make sure the new entry
        is not already in the list (use instance and reg as the key). */
        int size       = GetSize ();
        ev_HwCell *ptr = (*this)[0]; /* get the starting cell */
	int instance_id = (instance != NULL) ? instance -> GetPgid() :EV_Pgid (-1);
        
        int ii = 0;
        for (ii = 0; ii < size; ii++)
        {
            if ((ptr -> GetResource () == resource)
                && (ptr -> GetInstanceID () == instance_id)
                && (ptr -> GetRange () == range))
            {	/* Already in list? */
                if (ptr -> GetSort () >= sort)  /* If I'm high in precedence or equal, then I win */
                    ptr -> SetExpr (ep);
                return FALSE;
            }
            if (ptr -> GetResource () == -1)
                /* Found empty slot (must be at end - all remaining
                slots should be empty) */
            {
                break;
            }
            if (ptr -> GetSort () <= sort) /* Should the new one be after this one? */
                slot_to_use = ii + 1;      /* Insert after this (may be changed next time through loop) */
            ptr++;	/* increment to the next cell */
        }
        end_of_list = ii;
    }
    
    tr_assert (slot_to_use >= 0);
    tr_assert (slot_to_use <= GetSize ());

    /* Now insert */
    /* If not at end of list, then must move each Cell behind up one. */
    if (end_of_list > slot_to_use)
    {
        ev_HwCell *ptr_upper = (*this)[end_of_list];
        /* Call the upper end first, force realloc() to
        occur now if it is going to. */
        ev_HwCell *ptr_lower = ptr_upper;
        /* Won't realloc(), since there is no way we are
        extending the list (after the previous call) */
        for (int ii = end_of_list; ii > slot_to_use; ii--)
        {
            ptr_lower--;
            /* move the pointers back up through the list */

            /* Be Careful when copy from one slot to another since the []
            operator may realloc!. This means the list may move in
            memory. *(*this)[10] = *(*this)[11]; has two calls to the []
            operator. The compiler is free to choose which one to call first. If
            it calls [10] first, then the call to [11] causes a realloc(), then
            the pointer returned from [10] is no longer valid! */

            tr_assert (ii > 0);

            *ptr_upper = *ptr_lower; /* Move the Cell up by one. */
            ptr_upper--;
        }
    }
    /* use the [] operator here because this may cause a resize to occure */
    (void) new((*this)[slot_to_use])  ev_HwCell (ep, resource, instance, range, sort, EV_Mcl::CurrentDomain(), flags, hwType, property_id, driver_id);
    number_of_cells++;

    return TRUE;
};				       /* ev_HwCellList::AddHwCell() */


/*-------------------------------------------
	RemoveHwCell()
  -------------------------------------------*/
boolean ev_HwCellList::
RemoveHwCell (EVO_PinGroupExpr * instance, int resource, int range)
{
    TR_DEBUG4 (OINT, BIT_16, 0, "Enter ev_HwCellList::RemoveHwCell(instance = %x, resource=%d) this=%0*x",
	       instance, resource, int(sizeof(uintptr_t)<<1), this);
    ev_HwCell *ptr = (*this)[0]; /* setup the pointer with the address of of the zeroth cell */
    /* Find it in the list. */
    for (int ii = 0; ii < GetSize (); ii++) {

	if ((ptr -> GetResource () == resource) && 
		(ptr -> GetInstance () == instance) &&
		(ptr -> GetRange() == range)) {	/* Found it! */
	    /* Move all remaining HwCells down one (overwrite this one) */
	    ev_HwCell *next_ptr = ptr; /* because there is no chance of resize, this should work */
	    do {
		if (++ii >= GetSize ()) {		/* hit end of array - clear last cell */
		    ptr -> Zap ();
		    break;
		}
	        next_ptr++; /* point to the next cell so it can be copied to this cell */
		*ptr = *next_ptr;
		ptr++;
	    } while (ptr -> GetResource () != -1);

	    number_of_cells--;
	    if (number_of_cells == 0) {
		list_ptr.free ();
		list_length = 0;
		status = ev_HWCL_NoStatus;
	    }
	    return TRUE;
	}			       /* found it */
	ptr++;				/* increment to the next cell */
    }				       /* for ii */

    /* Didn't match */
    return FALSE;
};				       /* ev_HwCellList::RemoveHwCell() */


/*-------------------------------------------
	Zap()
  -------------------------------------------*/
void ev_HwCellList::
Zap ()
{
    TR_DEBUG2 (OINT, BIT_16, 0, "Enter ev_HwCellList::Zap() this=%0*x", int(sizeof(uintptr_t)<<1), this);
    int size = GetSize ();

    ev_HwCell *ptr = (*this)[0]; /* setup the pointer with the address of of the zeroth cell */
    for (int ii = 0; ii < size; ii++)
	(ptr++) -> Zap ();

    number_of_cells = 0;	       /* Don't free the memory - intended to be used by Waco
				          (CycleFormats) which will Zap the list, then rebuild.
				          Freeing would waste time. */

    status = ev_HWCL_NoStatus;
};				       /* Zap() */



int ev_HwCellList::
GetCellPosition (EVO_PinGroupExpr *instance, int resource, int range) const
{
    TR_DEBUG4 (OINT, BIT_16, 0, "Enter ev_HwCellList::GetCellPosition(instance = %x, resource=%d) this=%0*x",
	       instance, resource, int(sizeof(uintptr_t)<<1), this);
    ev_HwCellList *Ptr = (ev_HwCellList *) this;
    ev_HwCell *ptr = (*Ptr)[0]; /* setup the pointer with the address of of the zeroth cell */
    /* Find it in the list. */
    for (int ii = 0; ii < Ptr -> GetSize (); ii++) {
	if ((ptr -> GetResource () == resource) && (ptr -> GetInstance () == instance) &&
		(ptr -> GetRange() == range)) 	/* Found it! */
	    return ii;
	ptr++;				/* increment to the next cell */
    }
    return -1;
}

void ev_HwCellList::
SetBlockNumber (int num, int from, int to)
{
    if (to < from)
	to = from;
    if (to >= GetSize ())
	to = GetSize () - 1;
    if (from >= GetSize ())
	return;
    ev_HwCell *ptr = (*this)[from]; /* setup the pointer with the address of of the first cell */
    for (int ii = from; ii <= to; ii++) {
	if (ptr -> GetResource () != -1)
	    ptr -> SetBlockNum (num);
	ptr++;
    }
}

void ev_HwCellList::
ResetBlockNumber (int num)
{
    int size = GetSize ();
    ev_HwCell *ptr = (*this)[0]; /* setup the pointer with the address of of the first cell */
    if (num < 0) {			/* reset all non zeros */
    	for (int ii = 0; ii < size; ii++) {
	    ptr -> ResetBlockNum ();
	    ptr++;
	}
    }
    else {
    	for (int ii = 0; ii < size; ii++) {
	    if (ptr -> GetBlockNum () == num)
	    	ptr -> ResetBlockNum ();
	    ptr++;
	}
    }
}

int ev_HwCellList::
GetBlockNumber (int cell)
{
    if (cell < GetSize ()) {
	ev_HwCell *ptr = (*this)[cell];
	return ptr -> GetBlockNum ();
    }
    return 0;
}

#if !defined(PHASE_EV_LIB)

void ev_HwCellList::
Execute (ev_Car **car_ptr_array,
         int32 num_fifo_ptrs,
         boolean ProcessError,
         boolean IfChanged,
         boolean do_param_check)
{
   Region_Timer rt( "ev_HwCellList::Execute", __FILE__, __LINE__, 0 );
    int32 index;			/* index to micro-fifo pointer arrays */
    ev_Car *car_array[MAX_TPA];		/* micro-fifo pointers for the HwCell to execute (for each mapped TPA) */
    int32 total_written = 0;

    TR_DEBUG3 (OINT, BIT_18, 0, "Enter ev_HwCellList::Execute() this=%0*x, #cells=%d", int(sizeof(uintptr_t)<<1), this, number_of_cells);

    // Before processing individual cells, increment the global ChangedValue TransactionCount
    if (IfChanged == TRUE)
	EV_CURTP -> IncGlobalChangedValueTransactionCount ();

    EV_RuntimeParamCheck::SetCheckFail (FALSE);		/* initialize it before use */

    /* initialize the HwCell pointers for each TPA (maintain micro-fifo position from last usage) */
    for (index = 0; index < num_fifo_ptrs; index++)
	car_array[index] = car_ptr_array[index] + car_ptr_array[index]->header.last_written + 1;

    ev_HwCell *cell_ptr = (*this)[0]; /* setup the pointer with the address of of the zeroth cell */
    for (int ii = 0; ii < number_of_cells; ii++) {

	TR_DEBUG4 (OINT, BIT_19, 0, "In    ev_HwCellList::Execute() this=%0*x, List[%d]=%08x", int(sizeof(uintptr_t)<<1), this, ii, cell_ptr);
	if ((cell_ptr != NULL) && (cell_ptr -> GetHwType() == -1))
        {
           cell_ptr->Execute(car_array,
                             car_ptr_array,
                             num_fifo_ptrs,
                             ProcessError,
                             IfChanged,
                             do_param_check);
	}			       /* if != NULL */
	cell_ptr++;
	total_written++;
    }				       /* for ii */

    TR_DEBUG3 (OINT, BIT_18, 0, "Exit  ev_HwCellList::Execute() this=%0*x, total written=%d", int(sizeof(uintptr_t)<<1), this, total_written);
};				       /* Execute() */

void ev_HwCellList::
Execute (boolean ProcessError, boolean, boolean OINT_SS)
{
   Region_Timer rt( "ev_HwCellList::Execute", __FILE__, __LINE__, 0 );
    int nUnison = ExecuteUnison();
}

void ev_HwCellList::
Execute (int32 &MicroFifoCellsLeft, int32 &CellsLeft,  ev_Car **car_array, int32 &fifo_ptr_count, boolean ProcessError, boolean IfChanged, boolean do_param_check, boolean OINT_SS)
{
   Region_Timer rt( "ev_HwCellList::Execute", __FILE__, __LINE__, 0 );
    ev_Car *car_ptr[MAX_TPA];
    int32 trans_num = 0;		        /* transaction number is keep in micro_packet.c */

    TR_DEBUG6 (OINT, BIT_18, 0,"Enter ev_HwCellList::Execute() this=%0*x,#cells=%d MicroFifoCellsLeft=%d CellsLeft=%d fifo_ptr_count=%d", 
		int(sizeof(uintptr_t)<<1), this, number_of_cells, MicroFifoCellsLeft, CellsLeft, fifo_ptr_count);

    ev_HwCell *cell_ptr = (*this)[0]; /* setup the pointer with the address of of the zeroth cell */

    // Before processing individual cells, increment the global ChangedValue TransactionCount
    if (IfChanged == TRUE)
	EV_CURTP -> IncGlobalChangedValueTransactionCount ();

    EV_RuntimeParamCheck::SetCheckFail (FALSE);		/* initialize it before use */

    int cnt = 0;
    {
	    if (car_array[cnt] != NULL && CellsLeft != 0) {
		car_ptr[cnt] = car_array[cnt] + car_array[cnt]->header.last_written + 1;
	    }
    }


    for (int ii = 0; (ii < number_of_cells); ii++) {

	if (CellsLeft <= 0) {
		/* The EVc_CAR_EXTRA_CELLS protects the total size of the ufifo. The alloc_micro_packet
		   function will add space at the end of the list for a ev_CarFifoD struct. */
	    int SegmentSize = ((MICRO_FIFO_SIZE/sizeof(ev_Car))/2) - (10 + EVc_CAR_EXTRA_CELLS) ;
	    if (SegmentSize > MicroFifoCellsLeft) {
		SegmentSize = MicroFifoCellsLeft;
	    }
	    fifo_ptr_count = 0;
	    /* allocate space on the micro-fifo(s), notification of TPA(s) is taken care of */
	    {
                car_array[fifo_ptr_count] = ev_alloc_micro_packet (OINT_SS, SegmentSize, &trans_num);
                car_ptr[fifo_ptr_count] = car_array[fifo_ptr_count] + 1;
                TR_DEBUG4 (OINT, BIT_19, 0, "     MicroPacket [%d]  ev_HwCellList::Execute() car_ptr[]=%x car_array[]=%x (%x)", 
                           fifo_ptr_count, car_ptr[fifo_ptr_count],  car_array[fifo_ptr_count], car_array[fifo_ptr_count]->header.magic);
                fifo_ptr_count++;
	    }
	    CellsLeft = SegmentSize - 1 /* for the header */;
        }

	if ((cell_ptr != NULL) && (cell_ptr -> GetHwType() == -1)) {
	    TR_DEBUG7 (OINT, BIT_19, 0, "In    ev_HwCellList::Execute() car_ptr[0]=%x, List[%d]=%08x, Car #=%d (%d %d) (%x)",
		   car_ptr[0] , ii, cell_ptr, (car_array[0] != NULL ? car_array[0]->header.last_written : 0),
		   CellsLeft, MicroFifoCellsLeft,  car_array[0]->header.magic);
	    cell_ptr -> Execute (car_ptr,
                                 car_array,
                                 fifo_ptr_count,
                                 ProcessError,
                                 IfChanged,
                                 do_param_check);
	    CellsLeft--;
	    MicroFifoCellsLeft--;
	}
	cell_ptr++;
    }				       /* for ii */

    TR_DEBUG3 (OINT, BIT_18, 0, "Exit  ev_HwCellList::Execute() this=%0*x, total written=%d",
	       int(sizeof(uintptr_t)<<1), this, (car_array[0] != NULL ? car_array[0]->header.last_written : 0));
};				       /* Execute() */

int ev_HwCellList::
ExecuteUnison()
{
    Region_Timer rt( "ev_HwCellList::ExecuteUnison", __FILE__, __LINE__, 0 );

    if(UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording()) {
        tr_error_handler (ERR_EVERROR, OINT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
                          "Execution of Levels object, Search object, DIGITAL.AdjustTiming, DIGITAL.AdjustPeriod, or DIGITAL.AdjustFrequency is not supported when a sequence is recording");
        return 0;
    }

    static FloatM value;

    EV_RuntimeParamCheck::SetCheckFail(FALSE); // initialize it before use

    TR_DEBUG3 (OINT, BIT_18, 0, "Enter ev_HwCellList::ExecuteUnison() this=%0*x, #cells=%d", int(sizeof(uintptr_t)<<1), this, number_of_cells);
    for (int ii = 0; (ii < number_of_cells); ii++) {
        // currently, there is no mix Diamond and X series instrument. And
        // only diamond drivers pass in the hardware type. So by checking the
        // hwcell->hwType == -1 to determine if it is selfsufficient driver.
        // in next gen tester, we have to reconsider this to handle mix types(
        // selfsufficient and non-selfsufficient drivers).
        ev_HwCell *hwcell = GetCell(ii);
	if (hwcell == NULL) {
	  
	  tr_error_handler (ERR_SEVERE, OINT, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
			    "Internal Error, ev_HwCellList::ExecuteUnison, GetCell returns NULL");

	  return 0;
	}

	EVO_PinGroupExpr *pins = hwcell->GetInstance();
	Expr *expr = hwcell->GetExpr();
        bool haveValue = false;
	if ( expr ) 
        {
            if ((expr->GetFundementalType() == EXPR_REAL) || (expr->GetFundementalType() == EXPR_ANY_REAL) || (expr->GetFundementalType() == EXPR_RATIO))
            {
                haveValue = ExprToBasicVar(*expr, (BasicVar&)value, EV_CURTP->GetActiveSites(), NULL, false);
            }
            else if (expr->GetFundementalType() == EXPR_INTEGER)
            {
                static IntM intValue;
                haveValue = ExprToBasicVar(*expr, (BasicVar&)intValue, EV_CURTP->GetActiveSites(), NULL, false);
                value = intValue;
            }
	}
        int hwType = hwcell->GetHwType();
        if (haveValue || (hwType == -1))
        {
            unsigned int flags = hwcell->GetFlags();
            if ((flags != 0) && ((ii >= (number_of_cells - 1)) || (GetCell(ii + 1)->GetFlags() == 0)))
                flags |= BIT_31;
            UTL_ExecHwCell((pins != NULL) ? pins->GetPGID() : -1, hwcell->GetResource(), value, hwcell->GetRange(), hwType, hwcell->GetPropertyID(), hwcell->GetDriverID(), flags);
        }
    }
    return number_of_cells; // HELP! This service needs to be updated to include SetBFT and FlowNode ID updates to the model interface. .MED.
}

void ev_HwCellList::
UpdateLastLevels()
{
    for (int ii = 0; (ii < number_of_cells); ii++) {
        ev_HwCell *hwcell = GetCell(ii);
        if (hwcell != NULL)
        {
            // These names are similar to those used in UTL_HWCellStoredState
            // and logic taken from UTL_HWCellStoredStateArray::Execute() in StoredState_TRIL.cxx
            // used to check before calling UTL_OptimizeLevels to cache last Levels used in optimization
            auto id = hwcell->GetResource();
            auto type = hwcell->GetHwType();
            auto modifier = hwcell->GetRange();
            if ((id == EVp_LEVELS_ID) && (type == -1) && (modifier >= 0))
                UTL_OptimizeLevels(modifier); // update last levels run while creating stored state (ie modifier)
                break;
        }
    }
}

#endif

/*-------------------------------------------
	GetResource()
  -------------------------------------------*/
int ev_HwCellList::
GetResource (int sequence_no)
{
    int hwType = GetCell (sequence_no) -> GetHwType();
    if (hwType < 0)			// Need to filter out instrument based resources because they could match a generic resource identifier.
    	return GetCell (sequence_no) -> GetResource ();
    return -1;
};				       /* GetResource() */

/*-------------------------------------------
	SetResource()
  -------------------------------------------*/
void ev_HwCellList::
SetResource (int sequence_no, int resource)
{
    GetCell (sequence_no) -> SetResource (resource);
};				       /* SetResource() */

/*-------------------------------------------
	GetInstance()
  -------------------------------------------*/
EVO_PinGroupExpr *ev_HwCellList::
GetInstance (int sequence_no)
{
    return GetCell (sequence_no) -> GetInstance ();
};				       /* GetInstance() */

/*-------------------------------------------
	GetInstanceID()
  -------------------------------------------*/
int ev_HwCellList::
GetInstanceID (int sequence_no)
{
    return GetCell (sequence_no) -> GetInstanceID ();
};				       /* GetInstance() */

Expr *ev_HwCellList::
GetExpr(int sequence_no)
{
    return GetCell (sequence_no) -> GetExpr ();
}

int ev_HwCellList::
GetRange(int sequence_no)
{
    return GetCell (sequence_no) -> GetRange ();
}

bool ev_HwCellList::
HasSharedResources() const
{
    for (int ii = 0; (ii < number_of_cells); ii++) {
        ev_HwCell *hwcell = ((ev_HwCellList *)this) -> GetCell(ii);
	if (hwcell != NULL) {
	    int hwtype = hwcell -> GetHwType();
	    if (hwtype != -1) {
		if (hwtype & UTL_MCL_GLOBAL_RES_BIT)
		    return true;
	    }
	    else if (hwcell -> GetResource() == EVp_MASTER_CLOCK)
		return true;
	}
    }
    return false;
}


/*-------------------------------------------
	DebugDump()
  -------------------------------------------*/
void ev_HwCellList::
DebugDump (FILE * fout, int indent) const
{
    ev_HwCellList *Ptr = (ev_HwCellList *)this;
    fprintf (fout, "%sDebugDump of ev_HwCellList (this=%p), status = 0x%08x\n", EV_NS(BaseSharedObject::Indent (indent)), this, GetHWCellListStatus());
    fprintf (fout, "%sSrt Registr Reg:Rng Alt         Pin Expr",  EV_NS(BaseSharedObject::Indent (indent)));
    fprintf (fout, "                            Value Expr                                 Blknum\n");
    for (int ii = 0; ii < number_of_cells; ii++) {
        (*Ptr)[ii] -> DebugDump (fout, indent);
    }				       /* for ii */
};				       /* ev_HwCellList::DebugDump() */

/* ******************************************************************************** */

EV_HWCellListEnum ev_HwCellList::
GetHWCellListStatus () const
{
    return (status);
}

/* ******************************************************************************** */
/* ******************************************************************************** */


/* Mike said to remove cell blocks from this file */
