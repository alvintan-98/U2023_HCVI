

#include <stdio.h>
#include <ev_stored_state.h>

ev_SS_Sequential::
ev_SS_Sequential( int Tcid, int tc_ss_id, ev_ss_type Type, int32 Ss_id )
   : ev_StoredState( Tcid, tc_ss_id, Type, Ss_id ),
     current( NULL ),
     current_type(ev_sb_blk::Illegal)
     
{
        EV_ASSERT1(Type == EV_SS_TY_SEQ, "Creating with wrong type %d", Type);
//         current = (ev_sb_blk *) NULL;
//         current_type = ev_sb_blk::Illegal;
}
 
ev_SS_Sequential::
~ev_SS_Sequential()
{
    delete[] current;
    current = (ev_sb_blk *) NULL;
}
 


void ev_SS_Sequential::
Close()
{
	TR_DEBUG1(EV_STORED_STATE, BIT_3, 0,
		"ev_SS_Sequential::Close() current status = %d", status);
	status = EV_SS_STAT_CLOSE;
	if (current != (ev_sb_blk *) NULL) {	/* if something is openned */
		current->Close();
		if (head != (ev_sb_blk *) NULL) { /* a list already exists */
			tail->Append(current); /* add it to the end of the list */
		}  else head = current; 
		tail = current;
				
	}
	current = (ev_sb_blk *) NULL;	/* end with nothing */
	current_type = ev_sb_blk::Illegal;	
	if (DigSS != NULL)
	    DigSS->Close ();
}

void ev_SS_Sequential::
Open()
{
	TR_DEBUG1(EV_STORED_STATE, BIT_3, 0,
		"ev_SS_Sequential::Open() current status = %d", status);
	status = EV_SS_STAT_OPEN;
}

void ev_SS_Sequential::
Write(ev_sb_blk::ev_sb_type Type, int IType, unsigned32 *Addrs, int NumAddr, unsigned32 *Datas, int NumData) // 32_to_64_porting 
{
	TR_DEBUG7(EV_STORED_STATE, BIT_4, 0,
		"ev_SS_Sequential::Write(%d, %d, %08x, %d, %08x, %d) current = %08x", 
		Type, IType, Addrs, NumAddr, Datas, NumData, current);
	if (current != (ev_sb_blk *) NULL) { 
		if (current->TypeChange(Type)) { /* requires a type change */
			current->Close();	/* close off old stored block */
			if (head != (ev_sb_blk *) NULL) { /* a list already exists */
				tail->Append(current); /* add it to the end of the list */
			}  else head = current; 
			tail = current;
			current = NewBlk(Type);	/* open a new Type */
			current_type = Type;
			current->Write(IType, Addrs, NumAddr, Datas, NumData);
		} else current->Write(IType, Addrs, NumAddr, Datas, NumData);
	} else {
		current = NewBlk(Type);	/* open a new block */
		current_type = Type;
		current->Write(IType, Addrs, NumAddr, Datas, NumData);
	}
}

#ifdef cc_3
void ev_SS_Sequential::
Write(ev_sb_blk::ev_sb_type Type, uintptr_t Addr, unsigned32 Value) // 32_to_64_porting 
#else
void ev_SS_Sequential::
Write(ev_sb_blk::ev_sb_type Type, uintptr_t Addr, unsigned32 Value) // 32_to_64_porting??
#endif
{
	TR_DEBUG4(EV_STORED_STATE, BIT_4, 0,
		"ev_SS_Sequential::Write(%08x, %08x, %08x) current = %08x", 
		Type, Addr, Value, current);
	if (current != (ev_sb_blk *) NULL) { 
		if (current->TypeChange(Type)) { /* requires a type change */
			current->Close();	/* close off old stored block */
			if (head != (ev_sb_blk *) NULL) { /* a list already exists */
				tail->Append(current); /* add it to the end of the list */
			}  else head = current; 
			tail = current;
			current = NewBlk(Type);	/* open a new Type */
			current_type = Type;
			current->Write((unsigned32 *) Addr, Value);
		} else current->Write((unsigned32 *) Addr, Value);
	} else {
		current = NewBlk(Type);	/* open a new block */
		current_type = Type;
		current->Write((unsigned32 *) Addr, Value);
	}
}

/* ********************************************************************** */

void ev_SS_Sequential::
Write (ev_sb_blk::ev_sb_type Type, int32 param, int32 instance, tr_float_t fvalue, float64 dvalue, int32 range)
{
    TR_DEBUG7(EV_STORED_STATE, BIT_4, 0, "ev_SS_Sequential::Write(%d, %d, %d, %f, %g, %d) current = %08x",
	      Type, param, instance, fvalue, dvalue, range, current);
    if (current != (ev_sb_blk *) NULL) { 
	if (current -> TypeChange (Type)) {	/* requires a type change */
	    current -> Close ();		/* close off old stored block */
	    if (head != (ev_sb_blk *) NULL) {	/* a list already exists */
		tail -> Append (current);	/* add it to the end of the list */
	    }
	    else
		head = current; 
	    tail = current;
	    current = NewBlk (Type);		/* open a new Type */
	    current_type = Type;
	    current -> Write (param, instance, fvalue, dvalue, range);
	}
	else
	    current -> Write (param, instance, fvalue, dvalue, range);
    } else {
	current = NewBlk (Type);		/* open a new block */
	current_type = Type;
	current -> Write (param, instance, fvalue, dvalue, range);
    }
}

/* ********************************************************************** */
