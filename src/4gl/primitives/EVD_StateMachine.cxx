
#include <EVD_StateMachine.hxx>
#include <ctype.h>
#include <malloc.h>

#if defined (STAND_ALONE)
const EVD_StateDataId EVD_StateMachine::ErrId = INT_MIN;
#endif // defined (STAND_ALONE)

EVD_StateDataId::
EVD_StateDataId() : 
	Id(INT_MIN)
{
}

double state_init_time = 0.0;
void EVD_StateInfo::
Init(int alphabet_size)
{
#if !defined (STAND_ALONE)
	double start = ev_GetTime();
#endif // !defined (STAND_ALONE)


	DataId = INT_MIN;
	AcceptCount = 0;
	UsageCount = 0;
	for (int ii = 0; ii < alphabet_size; ii++)
		NextState[ii] = INT_MIN;

#if !defined (STAND_ALONE)
	double end = ev_GetTime();
	state_init_time += (end-start);
#endif // !defined (STAND_ALONE)
}

EVD_StateMachine::
EVD_StateMachine(int alphabet_size, int realloc_size) :
   BaseSharedObject(), FreeDataId(BASE_SHARED_SHMINFO, 32 ), 
   FreeState(BASE_SHARED_SHMINFO, 32 ),
	Machine(), NumUsedStates(0), NumStates(realloc_size), 
	NumDataIds(0), InputAlphabetSize(alphabet_size), ReallocSize(realloc_size),
	RowSize(sizeof(EVD_StateInfo) + (alphabet_size-1)*sizeof(int))
{
	EV_ASSERT1((alphabet_size > 0) && (alphabet_size <= UCHAR_MAX), "Illegal alphabet size: %d",alphabet_size);
	EV_ASSERT1(realloc_size > 0, "Illegal realloc_size: %d",realloc_size);
	for (int cc = 0; cc < UCHAR_MAX; cc++)
		InputAlphabet[cc] = cc%alphabet_size;
	Machine.malloc(NumStates*RowSize, BASE_SHARED_SHMINFO);
	int initial_state = AllocState();
	EV_ASSERT1(initial_state == 0, "Bad initial state: %d",initial_state);				/* set up the state machine with its initial state */
	TR_DEBUG2(STATE_MACHINE, BIT_1, FALSE, "EXIT  EVD_StateMachine::EVD_StateMachine(alphabet_size=%d),this=%s",alphabet_size,Id());
}

EVD_StateMachine::
~EVD_StateMachine()
{
	Machine.free();
	TR_DEBUG1(STATE_MACHINE, BIT_2, FALSE, "EXIT  EVD_StateMachine::~EVD_StateMachine(),this=%s",Id());
}

EVD_StateInfo &EVD_StateMachine::
GetState(int state)                          /* Get the address of the state, offset from `VMachine`. */
{
    if (state>=NumStates) {
        while (state>=NumStates)
            NumStates+=ReallocSize;
        Machine.realloc(NumStates*RowSize, BASE_SHARED_SHMINFO);
        SetVMachine();
    }
    return *(EVD_StateInfo *)(((char *)VMachine)+(state*RowSize));
}

int EVD_StateMachine::
AllocState()                                        /* Allocate a new state, and return which state it is */
{
    SetVMachine();
    int state = FreeState.Pop();
    if (state < 0)                                  /* stack is empty */
        state = NumUsedStates++;
    GetState(state).Init(InputAlphabetSize);
    return state;
}

void EVD_StateMachine::
DeallocState(int state)
{
    SetVMachine();
    if (state == 0) return; // cannot dealloc state 0, this is the first state for all lookups.
    EV_ASSERT1(state >= 0, "Illegal state to free: %d!",state);
        EVD_StateDataId id = GetState(state).GetDataId();
        if (id.Valid())
        FreeDataId.Push(id);
    FreeState.Push(state);
}


const EVD_StateDataId &EVD_StateMachine::
Insert(const char *value, int size, int incr_by)
{
	TR_DEBUG4(STATE_MACHINE, BIT_4, FALSE, "ENTER EVD_StateMachine::Insert(value=%0*x,size=%d),this=%s", int(sizeof(uintptr_t)<<1),value,size,Id());
	SetVMachine();									/* Must be done before any states are examined */
	int current_state_index = 0;					/* all reductions start at state zero */
	if (value != NULL) {
		if (size < 0) 									/* A NULL terminated string is expected */
			size = strlen(value);
		for (int ii = 0; ii < size; ii++) {
			TR_DEBUG2(STATE_MACHINE, BIT_6, FALSE, "\t\tcurrent_state_index=%d, next input=%c",current_state_index,value[ii]);
			EVD_StateInfo &state_info = GetState(current_state_index);
			state_info.IncUsageCount(incr_by);
			int next_state_index = state_info.GetNextState(InputAlphabet[value[ii]]);
			if (next_state_index < 0) {
				next_state_index = AllocState();
				GetState(current_state_index).SetNextState(InputAlphabet[value[ii]],next_state_index);
												/* Can't use state_info here because the AllocState call may
												have re-alloced the memory for the state machine */
			}
			current_state_index = next_state_index;
		}
	}
	TR_DEBUG1(STATE_MACHINE,BIT_5, FALSE, "\tFinal state index: %d",current_state_index);
	EVD_StateInfo &state_info = GetState(current_state_index);
	if (!state_info.GetDataId().Valid())
		state_info.SetDataId(AllocDataId());
	state_info.IncAcceptCount(incr_by);
	TR_DEBUG5(STATE_MACHINE,BIT_4,FALSE,"EXIT  EVD_StateMachine::Insert(value=%0*x,size=%d)=%d,this=%s", int(sizeof(uintptr_t)<<1),value,size,(int)state_info.GetDataId(),Id());
	return state_info.GetDataId();
}

void EVD_StateMachine::
Delete(const char *value, int size, int decr_by)
{
	TR_DEBUG4(STATE_MACHINE, BIT_4, FALSE, "ENTER EVD_StateMachine::Delete(value=%0*x,size=%d),this=%s", int(sizeof(uintptr_t)<<1),value,size,Id());
	if (value != NULL) {
		SetVMachine();									/* Must be done before any states are examined */
		int current_state_index = 0;					/* all reductions start at state zero */
		int prev_state_index = -1;
		char prev_input = 0;
		if (size < 0) 									/* A NULL terminated string is expected */
			size = strlen(value);
		for (int ii = 0; ii < size; ii++) {
			TR_DEBUG2(STATE_MACHINE, BIT_6, FALSE, "\t\tcurrent_state_index=%d, next input=%c",current_state_index,value[ii]);
			EVD_StateInfo &state_info = GetState(current_state_index);
			EV_ASSERT4(state_info.GetUsageCount() > 0, "Bad usage count encountered on input %s character %c, state %d: %d\n",
				value,value[ii],current_state_index,state_info.GetUsageCount());
			state_info.DecUsageCount(decr_by);
			int next_state_index = state_info.GetNextState(InputAlphabet[value[ii]]);
			EV_ASSERT1(next_state_index >= 0, "Illegal next_state_index in delete: %d",next_state_index);
			if ((state_info.GetUsageCount() == 0) && (state_info.GetAcceptCount() == 0)) {
				if ((prev_state_index >= 0) && (prev_input >= 0)) {
					EV_ASSERT4(GetState(prev_state_index).GetNextState(InputAlphabet[prev_input]) == current_state_index, 
						"Bad prev pointer, prev_state_index=%d,prev_input=%c,next_state=%d,current_state_index=%d",
						prev_state_index,prev_input,GetState(prev_state_index).GetNextState(InputAlphabet[prev_input]),current_state_index);
					GetState(prev_state_index).ResetNextState(InputAlphabet[prev_input]);
				}
				DeallocState(current_state_index);
			}
			prev_state_index = current_state_index;
			current_state_index = next_state_index;
			prev_input = value[ii];
		}
		EVD_StateInfo &state_info = GetState(current_state_index);
		EV_ASSERT0(state_info.GetDataId().Valid(), "Illegal accept state");
		state_info.DecAcceptCount(decr_by);
		if (state_info.GetAcceptCount() == 0) {
			EVD_StateDataId id = state_info.GetDataId();
			if (id.Valid()) {
				FreeDataId.Push(id);
				state_info.SetDataId(ErrId);
			}
		}
			
		if ((state_info.GetUsageCount() == 0) && (state_info.GetAcceptCount() == 0)) {
			if ((prev_state_index >= 0) && (prev_input >= 0)) {
				EV_ASSERT4(GetState(prev_state_index).GetNextState(InputAlphabet[prev_input]) == current_state_index, 
					"Bad prev pointer, prev_state_index=%d,prev_input=%c,next_state=%d,current_state_index=%d",
					prev_state_index,prev_input,GetState(prev_state_index).GetNextState(InputAlphabet[prev_input]),current_state_index);
				GetState(prev_state_index).ResetNextState(InputAlphabet[prev_input]);
			}
			DeallocState(current_state_index);
		}
	}
	TR_DEBUG4(STATE_MACHINE, BIT_4, FALSE, "EXIT  EVD_StateMachine::Delete(value=%0*x,size=%d),this=%s", int(sizeof(uintptr_t)<<1),value,size,Id());
}

const EVD_StateDataId &EVD_StateMachine::
Find(const char *value, int size)
{
//	TR_DEBUG3(STATE_MACHINE, BIT_4, FALSE, "ENTER EVD_StateMachine::Find(value=%08x,size=%d),this=%s",value,size,Id());
	//EVD_StateDataId rval = ErrId;
	if (value != NULL) {
		SetVMachine();									/* Must be done before any states are examined */
		int current_state_index = 0;							/* all reductions start at state zero */
		boolean found = TRUE;
		if (size < 0) 									/* A NULL terminated string is expected */
			size = strlen(value);
		for (int ii = 0; ii < size; ii++) {
//			TR_DEBUG2(STATE_MACHINE, BIT_6, FALSE, "\t\tcurrent_state_index=%d, next input=%c",current_state_index,value[ii]);
			int next_state_index = GetState(current_state_index).GetNextState(InputAlphabet[value[ii]]);
			if (next_state_index < 0) {
				found = FALSE;
				break;
			}
			current_state_index = next_state_index;
		}
		if (found) {
//			TR_DEBUG3(STATE_MACHINE, BIT_4, FALSE, "EXIT  EVD_StateMachine::Find(value=%08x,size=%d)=%d,this=%s",
//				value,size,(int)GetState(current_state_index).GetDataId());
			return GetState(current_state_index).GetDataId();					/* current_state_index now points at the accept state */
		}
	}
//	TR_DEBUG3(STATE_MACHINE, BIT_4, FALSE, "EXIT  EVD_StateMachine::Find(value=%08x,size=%d)=%d,this=%s",value,size,(int)ErrId);
	return ErrId;
}

void EVD_StateMachine::
DumpInfo(FILE *file, int indent) const
{
        EVD_StateMachine *nc = (EVD_StateMachine *)this;
	nc->SetVMachine();
#if !defined (STAND_ALONE)
	fprintf(file,"%sStateMachine %s\n",EV_NS(Indent(indent)),EV_NS(Id()));
#endif // !defined (STAND_ALONE)

	fprintf(file,"%sVMachine = %0*tx\n",EV_NS(Indent(indent+1)), int(sizeof(uintptr_t)<<1),(uintptr_t)VMachine); // 32_to_64_porting
	fprintf(file,"%sMemoryUsage = %d\n",EV_NS(Indent(indent+1)),RowSize*NumStates);
	fprintf(file,"%sRowSize = %d\n",EV_NS(Indent(indent+1)),RowSize);
	fprintf(file,"%sReallocSize = %d\n",EV_NS(Indent(indent+1)),ReallocSize);
	fprintf(file,"%sInputAlphabetSize = %d\n",EV_NS(Indent(indent+1)),InputAlphabetSize);
	fprintf(file,"%sNumUsedStates = %d\n",EV_NS(Indent(indent+1)),NumUsedStates);
	fprintf(file,"%sNumStates = %d\n",EV_NS(Indent(indent+1)),NumStates);
	fprintf(file,"%sFreeStates: ",EV_NS(Indent(indent+1)));
	int size = FreeState.GetTop();
	int ii = 0;
	for (ii = 0; ii < size; ii++)
		fprintf(file,"%6d",FreeState[ii]);
	fprintf(file,"\n");
	fprintf(file,"%sNumDataIds = %d\n",EV_NS(Indent(indent+1)),NumDataIds);
	fprintf(file,"%sFreeDataIds: ",EV_NS(Indent(indent+1)));
	size = FreeDataId.GetTop();
	for (ii = 0; ii < size; ii++)
		fprintf(file,"%6d",FreeDataId[ii]);
	fprintf(file,"\n");
}

void EVD_StateMachine::
StateDump(int state, FILE *file, int indent, boolean print_titles) const
{
	if ((state >= 0) && (state < NumUsedStates)) {
                EVD_StateMachine *nc = (EVD_StateMachine *)this;
		nc->SetVMachine();
		if (print_titles) {
			fprintf(file,"\n");
			fprintf(file,"%s%6s%6s%6s%6s", EV_NS(Indent(indent)),EV_NS("St"),EV_NS("DId"),EV_NS("ACnt"),EV_NS("UCnt"));
			for (int ii = 0; ii < InputAlphabetSize; ii++)
				fprintf(file,"%6d",ii);
			fprintf(file,"\n");
		}
		fprintf(file,"%s",EV_NS(Indent(indent)));
		EVD_StateInfo &state_info = nc->GetState(state);
		if (state_info.GetDataId().Valid())
			fprintf(file,"%6d%6d%6d%6d",state,(int)state_info.GetDataId(),state_info.GetAcceptCount(),state_info.GetUsageCount());
		else
			fprintf(file,"%6d%6s%6d%6d", state,EV_NS("-"),state_info.GetAcceptCount(),state_info.GetUsageCount());

		for (int ii = 0; ii < InputAlphabetSize; ii++) {
			if (state_info.GetNextState(ii) < 0)
				fprintf(file,"%6s", EV_NS("-"));
			else
				fprintf(file,"%6d",state_info.GetNextState(ii));
		}
		fprintf(file,"\n");
	}
	else
		fprintf(file,"%s(Bad state number %d)\n",EV_NS(Indent(indent)),state);
}

void EVD_StateMachine::
DumpAlphabet(FILE *file, int indent) const
{
        EVD_StateMachine *nc = (EVD_StateMachine *)this;
	nc->SetVMachine();
	fprintf(file,"%s                                 Input\n",EV_NS(Indent(indent)));
	fprintf(file,"%s%24s", EV_NS(Indent(indent)),EV_NS(""));
	for (int ii = 0; ii < InputAlphabetSize; ii++)
		fprintf(file,"%6s", EV_NS("======"));
	fprintf(file,"\n");
	fprintf(file,"%s%24s", EV_NS(Indent(indent)),EV_NS(""));
	int char_count = 1;
	for (unsigned char cc = 0; cc < UCHAR_MAX; cc++, char_count++) {
		if (isprint(cc))
			fprintf(file,"%6c",cc);
		else {
			char buf[8];
			sprintf(buf,"[%d]",cc);
			fprintf(file,"%6s",EV_NS(buf));
		}
	
		if (char_count >= InputAlphabetSize) {
			fprintf(file,"\n%s%24s", EV_NS(Indent(indent)),EV_NS(""));
			char_count = 0;
		}
	}
	fprintf(file,"\n");
}

void EVD_StateMachine::
SetVMachine()
{
    VMachine = (EVD_StateInfo *)Machine.dref();
}

void EVD_StateMachine::
DebugDump(FILE *file, int indent) const
{
        EVD_StateMachine *nc = (EVD_StateMachine *)this; //The non_const member function SetVMachine should
                                                         //not be called from this const function. For now
                                                         //I am cheating inside here to make the code work
                                                         //under C++3.0    Neela 8/16/93
	nc->SetVMachine();
	DumpInfo(file,indent);
	DumpAlphabet(file,indent);
	for (int state = 0; state < NumUsedStates; state++)
		StateDump(state,file,indent,boolean((state%24)==0));
}


OverlapSymbols::
OverlapSymbols()
{
}


OverlapSymbols::
~OverlapSymbols()
{
}


#define USAGES_REALLOC_STEP 8
int *OverlapSymbols::
operator[](int index)
{
	char 		*mem = NULL;
	OverlapSymHdr 	*acct =NULL;
	int 		*usages = NULL;
	int		 malloc_size = 0;

	if ((mem = (char*)dref()) != NULL) {
		acct=(OverlapSymHdr*)mem;

		if (index >= acct->alloc_num) {
			int old_alloc_num = acct->alloc_num;
			int new_alloc_num = ((index / USAGES_REALLOC_STEP) + 1) * USAGES_REALLOC_STEP;
			malloc_size = sizeof(OverlapSymHdr) + new_alloc_num * sizeof(int);
			realloc(malloc_size, BASE_SHMINFO);

			mem=(char*)dref();
			acct=(OverlapSymHdr*)mem;
			acct->alloc_num = new_alloc_num;
			acct->used_num = index + 1;

			usages = (int*)(mem+sizeof(OverlapSymHdr)); 
			memset((char*)&usages[old_alloc_num], (char)0xFF, (acct->alloc_num - old_alloc_num) * sizeof(int));
		} else if (index >= acct->used_num) {
			acct->used_num = index + 1;
		}
	} else {
		int init_step = ((index / USAGES_REALLOC_STEP) + 1) * USAGES_REALLOC_STEP;
		malloc_size = sizeof(OverlapSymHdr) + init_step * sizeof(int);
		malloc(malloc_size, BASE_SHMINFO);

		mem=(char*)dref();
		acct=(OverlapSymHdr*)mem;
		acct->alloc_num = init_step;
		acct->used_num = index + 1;
		usages = (int*)(mem+sizeof(OverlapSymHdr)); 
		memset((char*)usages, (char)0xFF, acct->alloc_num * sizeof(int));
	}

	usages = (int*)(mem+sizeof(OverlapSymHdr)); 
	return &usages[index];
}


int OverlapSymbols::
GetSize()
{
	OverlapSymHdr *acct=NULL;

	if ((acct = (OverlapSymHdr*)dref()) == NULL)
		return 0;

	return acct->used_num;
}


void OverlapSymbols::
Squeeze(int index)
{
	char 		*mem = NULL;
	OverlapSymHdr 	*acct = NULL;
	int 		*usages = NULL;

	if ((mem = (char*)dref()) == NULL)
		return;

	acct = (OverlapSymHdr*)mem;
	usages = (int*)(mem+sizeof(OverlapSymHdr)); 

	int ii = 0;
	for (ii = index; ii < acct->used_num - 1; ii++)
		usages[ii] = usages[ii+1];
	usages[ii] = -1;

	acct->used_num--;
}


EVD_SymbolLookup::
EVD_SymbolLookup(int alphabet_size, int realloc_size)
  : state_machine(alphabet_size, realloc_size),
    overlap_symbols(BASE_SHARED_SHMINFO, 10, 10), num_free_id(0), alloc_free_id(0)
{
	initialized = FALSE;
}


void EVD_SymbolLookup::
Init(const char *name_pool, const int *idx_ary, const int *usage_ary, int ary_size)
{
	EVD_StateDataId		 state_id;
	OverlapSymbols 		*overlaps = NULL;
	int			 overlap_size = 0;
	int			*usages = NULL;

	for (int ii = 0; ii < ary_size; ii++) {

		if (idx_ary[ii] == -1) 
			continue;

		// Note : When this insert method is called, it would create these symbols with
		//        each character having usage count and accept count of token = 1.
		//        Instead they represent usage_ary[ii] as the respective count set that value.
		state_id = state_machine.Insert(&name_pool[idx_ary[ii]], -1, usage_ary[ii]);    // 2nd parameter (-1) is the default value.
		overlaps = (OverlapSymbols *)&overlap_symbols[(int)state_id];
		overlap_size = overlaps->GetSize();
		usages = (*overlaps)[overlap_size];
		(*usages) = ii;
		(*usage_cnt[ii]) = usage_ary[ii];
	}
}

EVD_SymbolLookup::
EVD_SymbolLookup(const char *name_pool, const int *idx_ary, const int *usage_ary,
		 int ary_size, int alphabet_size, int realloc_size)
  : state_machine(alphabet_size, realloc_size),
    overlap_symbols(BASE_SHARED_SHMINFO, 10, 10), num_free_id(0), alloc_free_id(0),
    symbols(name_pool, idx_ary, ary_size, BASE_SHARED_SHMINFO)
{
	Init(name_pool, idx_ary, usage_ary, ary_size);
	initialized = TRUE;
}


EVD_SymbolLookup::
~EVD_SymbolLookup()
{
  free_ids.free();
  int num_overlaps = overlap_symbols.GetSize();
  for(int index = 0; index < num_overlaps; index++)
    {
      OverlapSymbols* overlaps = (OverlapSymbols *)&overlap_symbols[index];
      
      overlaps->free();
    }
  usage_cnt.free();
}


void EVD_SymbolLookup::
Initialize(const char *name_pool, const int *idx_ary, const int *usage_ary, int ary_size)
{
	if (!initialized) {
		symbols.Initialize(name_pool, idx_ary, ary_size, BASE_SHARED_SHMINFO);
		Init(name_pool, idx_ary, usage_ary, ary_size);
		initialized = TRUE;
	}
}


EVD_StateDataId EVD_SymbolLookup::
Insert(const char *value, int size)
{
	EVD_StateDataId state_id;
	if(value == NULL)
		return state_id;

	state_id = state_machine.Insert(value, size);
	if (!state_id.Valid())
		return state_id;

	initialized = TRUE;

	boolean match=FALSE;
	OverlapSymbols *overlaps = (OverlapSymbols *)&overlap_symbols[(int)state_id];
	int overlap_size = overlaps->GetSize();

	int *usages = NULL;
	int pool_id = 0;
	int ii = 0;
	for (ii = 0; ii < overlap_size; ii++) {
		usages = (*overlaps)[ii];
		if (strcmp(value, symbols.GetName(*usages)) == 0) {
			match = TRUE;
			pool_id = *usages;
			if ((*usage_cnt[pool_id]) == -1)
				(*usage_cnt[pool_id]) = 1;
			else
				(*usage_cnt[pool_id])++;
			break;
		} 
	}

	if (!match) {
		if (num_free_id < 1)
			pool_id = symbols.AddName(value, BASE_SHARED_SHMINFO);
		else {
			int *local_free_ids = free_ids.dref();
			pool_id = local_free_ids[num_free_id - 1];
			num_free_id--;
			symbols.Rename(pool_id, value, BASE_SHARED_SHMINFO);
		}
		usages = (*overlaps)[ii];
		*usages = pool_id; 
		(*usage_cnt[pool_id]) = 1;
	}

	return EVD_StateDataId(pool_id);
}

// return status is a bool which will be true if the symbol was completely removed.
bool EVD_SymbolLookup::
Delete(const char *value, int size)
{
	int 	state_id = 0;
	int	*usages = NULL;
	bool    symbolRemoved = false;

	if ((state_id = (int)state_machine.Find(value, size)) < 0)
		return symbolRemoved;

	state_machine.Delete(value, size);

	OverlapSymbols *overlaps = (OverlapSymbols *)&overlap_symbols[state_id];
	int overlap_size = overlaps->GetSize();
		
	for (int ii = 0; ii < overlap_size; ii++) {
		usages = (*overlaps)[ii];
		if (strcmp(value, symbols.GetName(*usages)) == 0) {
			(*usage_cnt[*usages])--;
			if ((*usage_cnt[*usages]) == 0) {
				symbols.DeleteName(*usages);
				num_free_id++;
				FreeIdsRealloc();
				int *local_free_ids = free_ids.dref();
				local_free_ids[num_free_id-1] = *usages;
				overlaps->Squeeze(ii);
				symbolRemoved = true;
			}
			return symbolRemoved;
		}
	}

	return symbolRemoved;
}


EVD_StateDataId EVD_SymbolLookup::
Find(const char *value, int size)
{
	EVD_StateDataId	state_id;
	int		*usages = NULL;

	state_id = state_machine.Find(value, size);
	if (!state_id.Valid())
		return state_id;

	OverlapSymbols overlaps = *(OverlapSymbols *)&overlap_symbols[(int)state_id];
	int overlap_size = overlaps.GetSize();
		
	for (int ii = 0; ii < overlap_size; ii++) {
		usages = overlaps[ii];
		if (strcmp(value, symbols.GetName(*usages)) == 0) 
			return EVD_StateDataId(*usages);
	}

	return EVD_StateDataId(INT_MIN);
}


const int *EVD_SymbolLookup::
GetUsageArray() const
{
	char *mem = (char*)usage_cnt.dref();
	return (int*)(mem+sizeof(OverlapSymHdr)); 
}


const char *EVD_SymbolLookup::
GetName(int idx) const
{
	int	num_idx = symbols.NumNames();

	if(( idx < 0 ) || (idx >= num_idx))
		return NULL;

	const int 	*indexes = symbols.GetIndexArray();

	if (indexes[idx] < 0)
		return NULL;

	const char	*names = symbols.GetNameArray();

	return &names[indexes[idx]];
}



#define IDS_REALLOC_STEP 8
void EVD_SymbolLookup::
FreeIdsRealloc()
{
	if (num_free_id >= alloc_free_id)
		alloc_free_id = ((num_free_id / IDS_REALLOC_STEP) + 1) * IDS_REALLOC_STEP;
	free_ids.realloc (alloc_free_id * sizeof (int), BASE_SHARED_SHMINFO);
}


void EVD_SymbolLookup::
DebugDump(FILE *file, int indent) const
{
	const int *idx_ary = NULL;
	const int *usage_ary = NULL;
	const char *name_ary = NULL;

	idx_ary = symbols.GetIndexArray();
	usage_ary = GetUsageArray();
	name_ary = symbols.GetNameArray();

	fprintf(file, "\n");
	for (int ii = 0; ii < symbols.NumNames(); ii++)
		if (idx_ary[ii] >= 0) {
			fprintf(file, "%ssymbol=%s, idx=%d, usage_cnt=%d.\n", EV_NS(Indent(indent)), EV_NS(&name_ary[idx_ary[ii]]), ii, usage_ary[ii]);
		} else {
			fprintf(file, "%sidx %d not used.\n", EV_NS(Indent(indent)), ii);
		}
}

