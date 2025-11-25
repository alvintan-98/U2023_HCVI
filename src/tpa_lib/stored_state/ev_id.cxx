

#include <stdio.h>
#include <ev_id.h>


ev_id::
ev_id(int r_size, int block_size) :
	id_flag(r_size, block_size, UNOCCUPIED), 
	free_list(), 
	UpdatePtr((D_ARRAY_BASE_TYPE **) NULL) 
{
	TR_DEBUG2(EV_CAL_DEBUG, BIT_2, 0, 
		"ev_id::Constructor (size = %d block_size = %d",
		id_flag.Size(), block_size);
	AddNewId(id_flag.Size(), 0);
}

ev_id::
~ev_id() 
{
	TR_DEBUG0(EV_CAL_DEBUG, BIT_2, 0, "ev_id::Destructor");
	if (UpdatePtr != (D_ARRAY_BASE_TYPE **) NULL) {
		*UpdatePtr = (D_ARRAY_BASE_TYPE *) NULL;
		UpdatePtr = (D_ARRAY_BASE_TYPE **) NULL;
	}
}

void ev_id::
AddNewId(int start, int end) 
{
	EV_ASSERT2((start > end), "ev_id::AddNewId(%d, %d) start > end",
		start, end);
	for(int cnt = --start; cnt >= end; cnt--) {
		free_list.Push(cnt);
	}
}


int ev_id::
GetId(uintptr_t ptr)
{
	TR_DEBUG1(EV_CAL_DEBUG, BIT_2, 0, "ev_id[]::GetId(ptr=%08x)",ptr);
	int tmp;
	if (!free_list.Pop(tmp)) { /* if anymore free list things */
		tmp = id_flag.Size();
		id_flag[tmp] = ptr;
		if (UpdatePtr != (D_ARRAY_BASE_TYPE **) NULL) {
			*UpdatePtr = &id_flag;
		}
		AddNewId(id_flag.Size(), tmp+1);
	} else id_flag[tmp] = ptr;
	if (tmp == 0) {	/* never return an Id of 0 */
		tmp = GetId(ptr);
	}
	return(tmp);
}

void ev_id::
FreeId(int id) 
{
	TR_DEBUG1(EV_CAL_DEBUG, BIT_2, 0, "ev_id[]::FreeId(%d)",id);
	EV_ASSERT2((id_flag[id] != UNOCCUPIED), 
		"ev_id::FreeId() id_flag[%d] = Not Occupied(%d)",
		id, id_flag[id]);
	id_flag[id] = UNOCCUPIED;
	free_list.Push(id);
}

const D_ARRAY_BASE_TYPE &ev_id::
operator[] (int index) {
	if (index > id_flag.Size()) {
	  int tmp = id_flag.Size();	/* store the old size */
	  id_flag[index] = UNOCCUPIED;	/* cause the resize */
	  if (UpdatePtr != (D_ARRAY_BASE_TYPE **) NULL) {
	    *UpdatePtr = &(id_flag);
	  }
	  AddNewId(tmp+1, id_flag.Size());
	}
	return(id_flag[index]);
}

uintptr_t * ev_id::
OwnArray(uintptr_t **ptr) {
	EV_ASSERT1((UpdatePtr == (D_ARRAY_BASE_TYPE **) NULL), 
		   "ev_id::Array() an association already exists! %08x", UpdatePtr);
	*ptr = &(id_flag);
	UpdatePtr = ptr;
	TR_DEBUG2(EV_CAL_DEBUG, BIT_2, 0, 
		  "ev_id::Array(ptr = %08x, *ptr = %08x)",UpdatePtr,*ptr);
	return(*ptr);
}

void ev_id::
Set(int index, uintptr_t Value) {
	EV_ASSERT0(Value != UNOCCUPIED,"UNOCCUPIED is reserved!");
	EV_ASSERT2(index < Size(), 
		   "ev_id:: Set size will cause reize %d > %d",
		   index, Size()); 
	id_flag[index] = Value;
}

