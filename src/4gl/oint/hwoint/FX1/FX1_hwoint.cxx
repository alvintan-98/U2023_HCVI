/* Note : This file is no longer used. Instead /vobs/src/4gl/oint/hwoint/hwoint.cxx is used. */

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
#include <reg_arrays.h>
#include <shmem_struct.h>
#include <primitives.h>
#include <tpa.h>
#include <fifo.h>
#include <packet.h>
#include <param_limits.h>
#include <PinGroupExpr.hxx>
#include <etic/EVe_MultiCar.hxx>
#include <symtab.hxx>
#include <TestProg_TRIL.hxx>
#if !defined(PHASE_EV_LIB)
#include <rtls_stubs.h>
#endif
#include <rtus_stubs.h>
#include <hwoint.hxx>
#include <rtls_id.hxx>
#include <EV_RuntimeParamCheck.hxx>

// #ifndef TC_DRIVER_COMM_HXX
// #include <tc_driver_comm.hxx>
// #endif

#include <Profiler/Region_Timer.hxx>

/****************************************************************************************
			ev_HwCell
 ****************************************************************************************/
 /* This class defines each individual HWCell. This class should be considered a private member of
    the ev_HwCellList. */

class ev_HwCell
{
   private:
      ExprPtr expression;		       /* Pointer to the expression (normally the expression is in
                                                  an enVision object. */
      EVO_PinGroupExprPtr instance;      	/* typically pins or power supply # */
      ExprPtr resource;		       	/* Which hardware to affect */
      int range;			       	/* range or timeset, not used for all resources */
      double sort;		       		/* lowest (negative) numbers first */
      int block_num;				/* Used to block a group of cells to act as one */
      int DomainId;				/* Change of DomainId */

   public:
      ev_HwCell ( Expr *,
                  const ExprPtr &new_resource,
                  EVO_PinGroupExpr * new_instance = NULL,
                  int new_range                   = -1,
                  double new_sort                 = 0.0);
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
         Expr *expr = resource.dref (); return (int)((expr != NULL) ? expr -> GetValue () : -1);
      };
      void SetResource (int value ) {
         ExprPtr &reg_expr = EV_CURTP -> GetFixedMarkers (value);
         resource = reg_expr;
      };
      const ExprPtr & GetResourceExpr () {
         return resource;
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

      void SetExpr (Expr *ee) {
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
   TR_DEBUG1 (OINT, BIT_0, 0,
              "Enter ev_HwCell::ev_HwCell(), this=%08x",
              this);
    expression.SetNull(); 
    resource.SetNull(); 
    instance.SetNull(); 
    range = -1;
    TR_DEBUG1 (OINT, BIT_0, 0,
               "Exit  ev_HwCell::ev_HwCell(), this=%08x", this);
    sort = 0.0;
    block_num = 0;
    DomainId = EVr_INVALID_SEGCXT_ID;
};				       /* ev_HwCell::ev_HwCell() */


/*-------------------------------------------
	ev_HwCell()
  -------------------------------------------*/
ev_HwCell::
ev_HwCell (Expr * ep,
           const ExprPtr & new_resource,
           EVO_PinGroupExpr * new_instance,
	   int new_range, double new_sort)
{
    TR_DEBUG6 (OINT, BIT_0, 0,
               "Enter ev_HwCell::ev_HwCell(ep=%08x,res=%s:%d, range=%d, sort=%d) this=%08x",
               ep, ev_reg_name_to_name ((reg_names) new_resource.dref () -> GetValue ()), new_instance, new_range, new_sort, this);

    expression = ExprPtr(ep);
    resource   = new_resource;

    instance = EVO_PinGroupExprPtr(new_instance);
    range    = new_range;
    sort     = new_sort;
    block_num = 0;
    DomainId = EVr_INVALID_SEGCXT_ID;
    TR_DEBUG6 (OINT, BIT_0, 0,
               "Exit  ev_HwCell::ev_HwCell(ep=%08x,res=%s:%d, range=%d, sort=%d) this=%08x",
	       ep, ev_reg_name_to_name ((reg_names) resource.dref () -> GetValue ()), instance.to_cmd_line(), 
	       range, sort, this);
};				       /* ev_HwCell::ev_HwCell() */


/*-------------------------------------------
	~ev_HwCell()
  -------------------------------------------*/
ev_HwCell::
~ev_HwCell ()
{
    TR_DEBUG1 (OINT, BIT_2, 0, "Enter ev_HwCell::~ev_HwCell() this=%08x", this);
    TR_DEBUG1 (OINT, BIT_2, 0, "Exit  ev_HwCell::~ev_HwCell() this=%08x", this);
};				       /* ev_HwCell::~ev_HwCell() */

/*-------------------------------------------
	Zap()
  -------------------------------------------*/
void ev_HwCell::
Zap ()
{
    if (this == NULL)
	return;
    expression.SetNull(); 
    resource.SetNull(); 
    instance.SetNull(); 
    range = -1;
    sort = 0.0;
    block_num = 0;
    DomainId = EVr_INVALID_SEGCXT_ID;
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
    if (this==NULL)
	return;

    Expr *value_expr_ptr = expression.dref ();
    EVO_PinGroupExpr *group = instance.dref ();
    reg_names reg = (reg_names)(resource.dref () -> GetValue ());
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

    fprintf (fout, "%s%2g %12s:%3d  %c  %-40s %-40s %12d", EV_NS(BaseSharedObject::Indent (indent)),
	     sort, EV_NS(ev_reg_name_to_name(reg)), (range & ~0xF0000000),
	     ((otherTG == 0) ? ' ' : ('0' + otherTG)),
             EV_NS(group == NULL ? "NULL" : group->Id()), EV_NS(value_expr_ptr == NULL ? "NULL" : value_expr_ptr->Id() ), block_num);
    if (DomainId != EVr_INVALID_SEGCXT_ID) {
	fprintf (fout, ", DomainId = %d", GetDomainId ());
    }
    fprintf (fout, "\n");
};				       /* ev_HwCell::DebugDump() */








/****************************************************************************************
			ev_HwCellList
 ****************************************************************************************/

// const int NumCellsBeforeTCDriverCheck = 16;
// const int NumCellsBeforeTCDriverCheckMask = 0xF;	// (NumCellsBeforeTCDriverCheck - 1)

/*-------------------------------------------
	ev_HwCellList()
  -------------------------------------------*/
ev_HwCellList::
ev_HwCellList ()
{
   TR_DEBUG1 (OINT, BIT_8, 0, "Enter ev_HwCellList::ev_HwCellList() this=%08x",
              this);
   list_ptr.SetNull();
   list_length     = 0;
   number_of_cells = 0;
   status          = ev_HWCL_NoStatus;
   DomainId        = EVr_INVALID_SEGCXT_ID;
   TR_DEBUG1 (OINT, BIT_8, 0, "Exit  ev_HwCellList::ev_HwCellList() this=%08x",
              this);
}




/*-------------------------------------------
	~ev_HwCellList()
  -------------------------------------------*/
ev_HwCellList::
~ev_HwCellList ()
{
    TR_DEBUG1 (OINT, BIT_10, 0, "Enter ev_HwCellList::ev_HwCellList(location=%08x) this=%08x", this);
    if (!list_ptr.IsNull())
	list_ptr.free ();
    TR_DEBUG1 (OINT, BIT_10, 0, "Exit  ev_HwCellList::ev_HwCellList(location=%08x) this=%08x", this);
};				       /* ~ev_HwCellList() */


/*-------------------------------------------
	operator[]
  -------------------------------------------*/
ev_HwCell *ev_HwCellList::
 operator[] (int index) {
    TR_DEBUG2 (OINT, BIT_12, 0, "Enter ev_HwCellList::operator[%d] this=%08x", index, this);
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
    ev_HwCell *return_ptr = &ptr[index];

    TR_DEBUG3 (OINT, BIT_12, 0, "Exit  ev_HwCellList::operator[%d] this=%08x, result=%08x",
	       index, this, return_ptr);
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
                         check_redundancies);
    }
    return rval;
}

boolean ev_HwCellList::
AddHwCell (Expr * ep,
           EVO_PinGroupExpr * instance,
           int resource,
           int range,
           double sort)
{
    return AddHwCell(ep,instance,resource,range,sort, FALSE);
}

boolean ev_HwCellList::
AddHwCell (Expr * ep,
           EVO_PinGroupExpr * instance,
           int resource,
           int range,
           double sort,
           boolean check_redundancies)
{
    TR_DEBUG7 (OINT, BIT_14, 0,
	       "Enter ev_HwCellList::AddHwCell(ep=%08x (%s),res=%s:%d,range=%d,sort=%g) this=%08x",
		ep, ep ? ep -> GetValue (NATURAL_FORMAT) : "", ev_reg_name_to_name ((reg_names) resource),
	       instance ? instance -> GetPGID () : 0, range, sort, this);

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
                TR_DEBUG6 (OINT, BIT_14, 0,
                           "Exit  ev_HwCellList::AddHwCell(ep=%08x,res=%s:%d,range=%d,sort=%g) this=%08x FALSE",
                           ep, ev_reg_name_to_name ((reg_names)resource), ((instance != NULL) ? instance -> GetPGID () : 0), 
                           range, sort, this);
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
    ExprPtr &reg_expr = EV_CURTP -> GetFixedMarkers (resource);
    (void) new((*this)[slot_to_use])  ev_HwCell (ep, reg_expr, instance, range, sort);
    // If DomainId is valid, transfer it to the ev_HwCell.DomainId and reset the ev_HwCellList.DomainId
    int domain_id = GetDomainId ();
    if (domain_id != EVr_INVALID_SEGCXT_ID) {
	(*this)[slot_to_use] -> SetDomainId (domain_id);
	SetDomainId (EVr_INVALID_SEGCXT_ID);	// Reset the DomainId of the ev_HwCellList
    }

    number_of_cells++;

    TR_DEBUG7 (OINT, BIT_14, 0,
    "Exit  ev_HwCellList::AddHwCell(ep=%08x,res=%s:%d,range=%d,sort=%g) this=%08x TRUE #cells=%d",
	ep, ev_reg_name_to_name ((reg_names)resource), 
	((instance != NULL) ? instance -> GetPGID () : 0),
	range, sort, this, number_of_cells);
    return TRUE;
};				       /* ev_HwCellList::AddHwCell() */

boolean ev_HwCellList::
AddHwCell (Expr * ep,
           EVO_PinGroupExpr * instance,
           const ExprPtr & resource,
           int range,
           double sort)
{
    Expr *reg_expr = resource.dref ();
    if (reg_expr == NULL)
	return FALSE;

    TR_DEBUG7 (OINT, BIT_14, 0,
	       "Enter ev_HwCellList::AddHwCell(ep=%08x (%s),res=0x%x:%d,range=%d,sort=%g) this=%08x",
		ep, ep ? ep -> GetValue (NATURAL_FORMAT) : "", reg_expr,
	       instance ? instance -> GetPGID () : 0, range, sort, this);

    int slot_to_use = number_of_cells;
    int end_of_list = number_of_cells;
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
    (void) new((*this)[slot_to_use])  ev_HwCell (ep, resource, instance, range, sort);
    // If DomainId is valid, transfer it to the ev_HwCell.DomainId and reset the ev_HwCellList.DomainId
    int domain_id = GetDomainId ();
    if (domain_id != EVr_INVALID_SEGCXT_ID) {
	(*this)[slot_to_use] -> SetDomainId (domain_id);
	SetDomainId (EVr_INVALID_SEGCXT_ID);	// Reset the DomainId of the ev_HwCellList
    }

    number_of_cells++;

    TR_DEBUG7 (OINT, BIT_14, 0,
    "Exit  ev_HwCellList::AddHwCell(ep=%08x,res=0x%X:%d,range=%d,sort=%g) this=%08x TRUE #cells=%d",
	ep, reg_expr, ((instance != NULL) ? instance -> GetPGID () : 0),
	range, sort, this, number_of_cells);
    return TRUE;
};				       /* ev_HwCellList::AddHwCell() */



/*-------------------------------------------
	RemoveHwCell()
  -------------------------------------------*/
boolean ev_HwCellList::
RemoveHwCell ( int index )
{
    TR_DEBUG2 (OINT, BIT_16, 0, "Enter ev_HwCellList::RemoveHwCell(index = %d) this = %08x", index, this);
    if (index < 0 || index >= GetSize ()) { /* invalid index */
	return(FALSE);
    }
    ev_HwCell *ptr = (*this)[index]; /* setup the pointer with the address of of the cell */
    /* Move all remaining HwCells up one (overwrite this one) */
    ev_HwCell *next_ptr = ptr; /* because there is no chance of resize, this should work */
    do {
	if (++index >= GetSize ()) {		/* hit end of array - clear last cell */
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
    TR_DEBUG3 (OINT, BIT_16, 0, "Exit  ev_HwCellList::RemoveHwCell(index = %d) this=%08x TRUE #cells=%d",
	       index, this, number_of_cells);
    return TRUE;
}

/*-------------------------------------------
	RemoveHwCell()
  -------------------------------------------*/
boolean ev_HwCellList::
RemoveHwCell (EVO_PinGroupExpr * instance, int resource, int range)
{
    TR_DEBUG3 (OINT, BIT_16, 0, "Enter ev_HwCellList::RemoveHwCell(instance = %x, resource=%d) this=%08x",
	       instance, resource, this);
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
	    TR_DEBUG4 (OINT, BIT_16, 0, "Exit  ev_HwCellList::RemoveHwCell(inst = %x, res=%s) this=%08x TRUE #cells=%d",
		       instance, ev_reg_name_to_name ((reg_names)resource), this, number_of_cells);
	    return TRUE;
	}			       /* found it */
	ptr++;				/* increment to the next cell */
    }				       /* for ii */

    /* Didn't match */
    TR_DEBUG3 (OINT, BIT_16, 0, "Exit  ev_HwCellList::RemoveHwCell(inst = %x, res=%s) this=%08x FALSE",
	       instance, ev_reg_name_to_name ((reg_names)resource), this);
    return FALSE;
};				       /* ev_HwCellList::RemoveHwCell() */

/*-------------------------------------------
	RemoveHwCell()
  -------------------------------------------*/
boolean ev_HwCellList::
RemoveHwCell (EVO_PinGroupExpr * FOR_DEBUG( instance ), const ExprPtr & resource, int)
{
    TR_DEBUG3 (OINT, BIT_16, 0, "Enter ev_HwCellList::RemoveHwCell(instance = %x, resource=%d) this=%08x",
	       instance, resource.dref()->GetValue() , this);
    Expr *reg_expr = resource.dref ();
    if (reg_expr == NULL)
	return FALSE;
    ev_HwCell *ptr = (*this)[0]; /* setup the pointer with the address of of the zeroth cell */
    /* Find it in the list. */
    for (int ii = 0; ii < GetSize (); ii++) {

	if (ptr -> GetResourceExpr () == resource) {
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
	    TR_DEBUG4 (OINT, BIT_16, 0, "Exit  ev_HwCellList::RemoveHwCell(inst = %x, res=%s) this=%08x TRUE #cells=%d",
		       instance, ev_reg_name_to_name ((reg_names)resource.dref () -> GetValue ()), this, number_of_cells);
	    return TRUE;
	}			       /* found it */
	ptr++;				/* increment to the next cell */
    }				       /* for ii */

    /* Didn't match */
    TR_DEBUG3 (OINT, BIT_16, 0, "Exit  ev_HwCellList::RemoveHwCell(inst = %x, res=%s) this=%08x FALSE",
	       instance, ev_reg_name_to_name ((reg_names)resource.dref () -> GetValue ()), this);
    return FALSE;
};				       /* ev_HwCellList::RemoveHwCell() */

/*-------------------------------------------
	Zap()
  -------------------------------------------*/
void ev_HwCellList::
Zap ()
{
    TR_DEBUG1 (OINT, BIT_16, 0, "Enter ev_HwCellList::Zap() this=%08x", this);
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
    TR_DEBUG3 (OINT, BIT_16, 0, "Enter ev_HwCellList::GetCellPosition(instance = %x, resource=%d) this=%08x",
	       instance, resource, this);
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
/*-------------------------------------------
	Execute()
  -------------------------------------------*/
void ev_HwCellList::
Execute (ev_Car * car_array,
         boolean ProcessError,
         boolean IfChanged,
         boolean do_param_check)
{
   Region_Timer rt( "ev_HwCellList::Execute", __FILE__, __LINE__, 0 );
    ev_Car *car_ptr[1];

    TR_DEBUG2 (OINT, BIT_18, 0, "Enter ev_HwCellList::Execute() this=%08x, #cells=%d", this, number_of_cells);

    car_ptr[0] = car_array + car_array[0].header.last_written + 1;

    // Before processing individual cells, increment the global ChangedValue TransactionCount
    if (IfChanged == TRUE)
	EV_CURTP -> IncGlobalChangedValueTransactionCount ();

    EV_RuntimeParamCheck::SetCheckFail (FALSE);		/* initialize it before use */

    ev_HwCell *cell_ptr = (*this)[0]; /* setup the pointer with the address of of the zeroth cell */
    int ii;
    for (ii = 0; ii < number_of_cells; ii++) {

	TR_DEBUG4 (OINT, BIT_19, 0, "In    ev_HwCellList::Execute() this=%08x, List[%d]=%08x, Car #=%d",
		   this, ii, cell_ptr, car_array[0].header.last_written);

	if (cell_ptr != NULL)
        {
           cell_ptr->Execute (car_ptr,
                              &car_array,
                              1,
                              ProcessError,
                              IfChanged,
                              do_param_check);
	}
	cell_ptr++;

// 	if (((GetHWCellListStatus () & ev_HWCL_NeedsTCDriver) == ev_HWCL_NeedsTCDriver) && ((ii & NumCellsBeforeTCDriverCheckMask) == NumCellsBeforeTCDriverCheckMask)) {
// 	    if (car_array != NULL) {		// Note : header.transaction_number is used as last_read
// 		while ((tr_sp->reset_flag == EVs_RUN_MODE) && (car_array[0].header.transaction_number < car_array[0].header.last_written)) {
// 		    if (tc_driver_tpa_dataWaiting ()) {
// 			tc_driver_server ();
// 		    }
// 		}
// 	    }
// 	}
    }				       /* for ii */

    if (((GetHWCellListStatus () & ev_HWCL_NeedsTCDriver) == ev_HWCL_NeedsTCDriver) && (ii != 0) /* && ((ii & NumCellsBeforeTCDriverCheckMask) != 0) */) {
	if (car_array != NULL) {		// Note : header.transaction_number is used as last_read
	    while ((tr_sp->reset_flag == EVs_RUN_MODE) && (car_array[0].header.transaction_number < car_array[0].header.last_written)) {
// 		if (tc_driver_tpa_dataWaiting ()) {
// 		    tc_driver_server ();
// 		}
	    }
	}
    }

    TR_DEBUG2 (OINT, BIT_18, 0, "Exit  ev_HwCellList::Execute() this=%08x, total written=%d",
	       this, car_array[0].header.last_written);
};				       /* Execute() */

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

    TR_DEBUG2 (OINT, BIT_18, 0, "Enter ev_HwCellList::Execute() this=%08x, #cells=%d", this, number_of_cells);

    // Before processing individual cells, increment the global ChangedValue TransactionCount
    if (IfChanged == TRUE)
	EV_CURTP -> IncGlobalChangedValueTransactionCount ();

    EV_RuntimeParamCheck::SetCheckFail (FALSE);		/* initialize it before use */

    /* initialize the HwCell pointers for each TPA (maintain micro-fifo position from last usage) */
    for (index = 0; index < num_fifo_ptrs; index++)
	car_array[index] = car_ptr_array[index] + car_ptr_array[index]->header.last_written + 1;

    ev_HwCell *cell_ptr = (*this)[0]; /* setup the pointer with the address of of the zeroth cell */
    int ii;
    for (ii = 0; ii < number_of_cells; ii++) {

	TR_DEBUG3 (OINT, BIT_19, 0, "In    ev_HwCellList::Execute() this=%08x, List[%d]=%08x", this, ii, cell_ptr);
	if (cell_ptr != NULL)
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

// 	if (((GetHWCellListStatus () & ev_HWCL_NeedsTCDriver) == ev_HWCL_NeedsTCDriver) && ((ii & NumCellsBeforeTCDriverCheckMask) == NumCellsBeforeTCDriverCheckMask)) {
// 	    for (int fifo_index = 0; fifo_index < num_fifo_ptrs; fifo_index++) {
// 		if (car_ptr_array[fifo_index] != NULL) {		// Note : header.transaction_number is used as last_read
// 		    while ((tr_sp->reset_flag == EVs_RUN_MODE) && (car_ptr_array[fifo_index]->header.transaction_number < car_ptr_array[fifo_index]->header.last_written)) {
// 			if (tc_driver_tpa_dataWaiting ()) {
// 			    tc_driver_server ();
// 			}
// 		    }
// 		}
// 	    }
// 	}
    }				       /* for ii */

    if (((GetHWCellListStatus () & ev_HWCL_NeedsTCDriver) == ev_HWCL_NeedsTCDriver) && (ii != 0) /* && ((ii & NumCellsBeforeTCDriverCheckMask) != 0) */) {
	for (int fifo_index = 0; fifo_index < num_fifo_ptrs; fifo_index++) {
	    if (car_ptr_array[fifo_index] != NULL) {		// Note : header.transaction_number is used as last_read
		while ((tr_sp->reset_flag == EVs_RUN_MODE) && (car_ptr_array[fifo_index]->header.transaction_number < car_ptr_array[fifo_index]->header.last_written)) {
// 		    if (tc_driver_tpa_dataWaiting ()) {
// 			tc_driver_server ();
// 		    }
		}
	    }
	}
    }

    TR_DEBUG2 (OINT, BIT_18, 0, "Exit  ev_HwCellList::Execute() this=%08x, total written=%d", this, total_written);
};				       /* Execute() */

void ev_HwCellList::
Execute (boolean ProcessError,
         boolean)
{
   Region_Timer rt( "ev_HwCellList::Execute", __FILE__, __LINE__, 0 );
    ev_Car *car_ptr_array[MAX_TPA];	/* micro-fifo pointers for each mapped TPA */
    int32 fifo_ptr_count = 0;		/* This is set and changed inside Execute */
    int total_cells = number_of_cells + 1 /* 1 is for the header */ ;
    int MicroFifoCellsLeft = total_cells;	/* This is set and changed inside Execute */
    int CellsLeft = 0;			/* This is set and changed inside Execute */

    EV_RuntimeParamCheck::SetCheckFail (FALSE);		/* initialize it before use */

    for (int cnt = 0; cnt < MAX_TPA; cnt++) {
	car_ptr_array[cnt] = NULL;
    }

    /* Micro FIFO packet allocation is now in Execute */

    Execute (MicroFifoCellsLeft, CellsLeft, car_ptr_array, fifo_ptr_count, ProcessError);

    for (int ii = 0; (ii < fifo_ptr_count) && (car_ptr_array[ii] != NULL); ii++) {
	tr_assert (car_ptr_array[ii]->header.magic == CAR_MAGIC);
    }
}

void ev_HwCellList::
Execute (int32 &MicroFifoCellsLeft, int32 &CellsLeft,  ev_Car **car_array, int32 &fifo_ptr_count, boolean ProcessError, boolean IfChanged, boolean do_param_check)
{
   Region_Timer rt( "ev_HwCellList::Execute", __FILE__, __LINE__, 0 );
    ev_Car *car_ptr[MAX_TPA];
    int32 trans_num = 0;		        /* transaction number is keep in micro_packet.c */

    TR_DEBUG5 (OINT, BIT_18, 0,"Enter ev_HwCellList::Execute() this=%08x,#cells=%d MicroFifoCellsLeft=%d CellsLeft=%d fifo_ptr_count=%d", 
		this, number_of_cells, MicroFifoCellsLeft, CellsLeft, fifo_ptr_count);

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


    int ii;
    for (ii = 0; (ii < number_of_cells); ii++) {

	if (CellsLeft <= 0) {
		/* The EVc_CAR_EXTRA_CELLS protects the total size of the ufifo. The alloc_micro_packet
		   function will add space at the end of the list for a ev_CarFifoD struct. */
	    int SegmentSize = ((MICRO_FIFO_SIZE/sizeof(ev_Car))/2) - (10 + EVc_CAR_EXTRA_CELLS) ;
	    if (SegmentSize > MicroFifoCellsLeft) {
		SegmentSize = MicroFifoCellsLeft;
	    }
	    fifo_ptr_count = 0;
	    /* allocate space on the micro-fifo(s), notification of TPA(s) is taken care of */
	    int tpa_num = 0;
	    {
                car_array[fifo_ptr_count] = ev_alloc_micro_packet (tpa_num, SegmentSize, &trans_num);
                car_ptr[fifo_ptr_count] = car_array[fifo_ptr_count] + 1;
                TR_DEBUG4 (OINT, BIT_19, 0, "     MicroPacket [%d]  ev_HwCellList::Execute() car_ptr[]=%x car_array[]=%x (%x)", 
                           fifo_ptr_count, car_ptr[fifo_ptr_count],  car_array[fifo_ptr_count], car_array[fifo_ptr_count]->header.magic);
                fifo_ptr_count++;
	    }
	    CellsLeft = SegmentSize - 1 /* for the header */;
        }

	if (cell_ptr != NULL) {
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

// 	if (((GetHWCellListStatus () & ev_HWCL_NeedsTCDriver) == ev_HWCL_NeedsTCDriver) && ((ii & NumCellsBeforeTCDriverCheckMask) == NumCellsBeforeTCDriverCheckMask)) {
// 	    for (int fifo_index = 0; fifo_index < fifo_ptr_count; fifo_index++) {
// 		if (car_array[fifo_index] != NULL) {		// Note : header.transaction_number is used as last_read
// 		    while ((tr_sp->reset_flag == EVs_RUN_MODE) && (car_array[fifo_index]->header.transaction_number < car_array[fifo_index]->header.last_written)) {
// 			if (tc_driver_tpa_dataWaiting ()) {
// 			    tc_driver_server ();
// 			}
// 		    }
// 		}
// 	    }
// 	}
    }				       /* for ii */

    if (((GetHWCellListStatus () & ev_HWCL_NeedsTCDriver) == ev_HWCL_NeedsTCDriver) && (ii != 0) /* && ((ii & NumCellsBeforeTCDriverCheckMask) != 0) */) {
	for (int fifo_index = 0; fifo_index < fifo_ptr_count; fifo_index++) {
	    if (car_array[fifo_index] != NULL) {		// Note : header.transaction_number is used as last_read
		while ((tr_sp->reset_flag == EVs_RUN_MODE) && (car_array[fifo_index]->header.transaction_number < car_array[fifo_index]->header.last_written)) {
// 		    if (tc_driver_tpa_dataWaiting ()) {
// 			tc_driver_server ();
// 		    }
		}
	    }
	}
    }

    TR_DEBUG2 (OINT, BIT_18, 0, "Exit  ev_HwCellList::Execute() this=%08x, total written=%d",
	       this, (car_array[0] != NULL ? car_array[0]->header.last_written : 0));
};				       /* Execute() */



#endif

/*-------------------------------------------
	GetResource()
  -------------------------------------------*/
int ev_HwCellList::
GetResource (int sequence_no)
{
    return GetCell (sequence_no) -> GetResource ();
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

/*-------------------------------------------
	GetSort()
  -------------------------------------------*/
int ev_HwCellList::
GetSort (int sequence_no)
{
    return GetCell (sequence_no) -> GetSort ();
};				       /* GetSort() */

/*-------------------------------------------
	DebugDump()
  -------------------------------------------*/
void ev_HwCellList::
DebugDump (FILE * fout, int indent)
{
    if (this==NULL)
	return;
    fprintf (fout, "%sDebugDump of ev_HwCellList (this=0x%08x), status = 0x%08x, DomainId = %d\n", EV_NS(BaseSharedObject::Indent (indent)), this, GetHWCellListStatus(), GetDomainId ());
    fprintf (fout, "%sSrt Registr Reg:Rng Alt         Pin Expr",  EV_NS(BaseSharedObject::Indent (indent)));
    fprintf (fout, "                            Value Expr                                 Blknum\n");
    for (int ii = 0; ii < number_of_cells; ii++) {
	(*this)[ii] -> DebugDump (fout, indent);
    }				       /* for ii */
};				       /* ev_HwCellList::DebugDump() */

/* ******************************************************************************** */

EV_HWCellListEnum ev_HwCellList::
GetHWCellListStatus () const
{
    return (status);
}

/* ******************************************************************************** */

void ev_HwCellList::
SetHWCellListStatus (EV_HWCellListEnum stat)
{
    status = (EV_HWCellListEnum) (status | stat);
}

/* ******************************************************************************** */

void ev_HwCellList::
ResetHWCellListStatus (EV_HWCellListEnum stat)
{
    status = (EV_HWCellListEnum) (status & ~stat);
}

/* ******************************************************************************** */

void ev_HwCellList::
SetDomainId (int domain_id)
{
    DomainId = domain_id;
}

/* ******************************************************************************** */

int ev_HwCellList::
GetDomainId () const
{
    return (DomainId);
}

/* ******************************************************************************** */


/* Mike said to remove cell blocks from this file */
