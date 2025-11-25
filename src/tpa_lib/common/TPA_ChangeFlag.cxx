#include <TPA_ChangeFlag.hxx>
#include <primitives.h>

#if defined(PHASE_EXEC_LIB) ||  defined(PHASE_EV_LIB) 
#include <time.h>
#include <sys/timeb.h>
#include <rtm.hxx>
#endif /* PHASE_EXEC_LIB | PHASE_EXEC_TOOLS | PHASE_EV_LIB | PHASE_EV_TOOLS */


TPA_ChangeFlag::
TPA_ChangeFlag()
{
	TR_DEBUG0(SUR_MAIN, BIT_29, FALSE, "TPA_ChangeFlag::TPA_ChangeFlag()");
	Init();
}

TPA_ChangeFlag::
~TPA_ChangeFlag()
{
	TR_DEBUG0(SUR_MAIN, BIT_29, FALSE, "TPA_ChangeFlag::~TPA_ChangeFlag()");
	Init();
}

void TPA_ChangeFlag::
Write( TPA_ChangeType Type, unsigned32 value)
{
	TR_DEBUG2(SUR_MAIN, BIT_29, FALSE, 
		"TPA_ChangeFlag::Write(Type = %d , value = 0x%08x)", Type, value);
	if (Type < MaxType) {
		Array[(int) Type] = value;
	}
}

void TPA_ChangeFlag::
Init()
{
	TR_DEBUG1(SUR_MAIN, BIT_29, FALSE, "TPA_ChangeFlag::Init() Size = %d", TPA_CHANGESIZE);
	for(int cnt = 0; cnt < TPA_CHANGESIZE; cnt++) {
		Array[cnt] = 0;
	}
}

unsigned32 TPA_ChangeFlag::
Read( TPA_ChangeType Type ) const
{
	TR_DEBUG2(SUR_MAIN, BIT_29, FALSE, 
		"TPA_ChangeFlag::Read(Type = %d)  value = 0x%08x", Type,  
		( Type < MaxType ? Array[(int) Type] : Array[0]));
	return( ( Type < MaxType ? Array[(int) Type] : Array[0]) );
}


#if defined(PHASE_EXEC_LIB) ||  defined(PHASE_EV_LIB) 
unsigned32 TPA_ChangeFlag::
Check( TPA_ChangeFlag *Flag[], TPA_ChangeType Type, void (*UpdateRoutine)(void), void (*InitRoutine)(void) )
{

	/* make sure we have semaphore first */
	TR_DEBUG0(SUR_MAIN, BIT_29, FALSE, "TPA_ChangeFlag::Check()");
        tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);

	unsigned32 flag = (Flag[0] != NULL ? Flag[0]->Read(Type) : 0);
	TR_DEBUG2(SUR_MAIN, BIT_29, FALSE, "TPA_ChangeFlag::Check(%d) Flag is 0x%08X", Type,flag);
	TR_DEBUG2(SUR_MAIN, BIT_29, FALSE, "    %08X %08X", (Flag[0] != NULL ? Flag[0]->Read(Type) : 9999),
			(Flag[1] != NULL ? Flag[1]->Read(Type) : 9999));
	EV_BREAK(SUR_MAIN, BIT_29,  DebugDump(stderr,1));

	TR_DEBUG2(SUR_MAIN, BIT_29, FALSE, "    my flag is 0x%08X checking against 0x%08X", Read(Type), flag);
	if ( flag != 0 ) { /* if a value is already there, */
		/* check to make sure we have the same time stamp */
		if ( flag != Read(Type) ) { /* our flags don't match */
			/* update my flags and return the new flag */
			if (Type != Global) { /* update only if we are not checking the global flag */
				Write(Type, flag);
				Write(Global, flag);
				if (UpdateRoutine != NULL) UpdateRoutine();	/* call the routine that performs the updates */
										/* if this flag have changed */
			}
		} else { /* no changes are required, zero out the return value */
			flag = 0;
		}
	} else { /* we are the first to get here */
		flag = 1;
		if (Type != Global) {
			Write(Global, flag); /* update global flags to inform other processes that something have changed*/
			Write(Type, flag);
			if (Flag[0] != NULL) { 
				Flag[0]->Write(Global, flag); 
				Flag[0]->Write(Type, flag);
			}
			if (InitRoutine != NULL) InitRoutine();	/* call the routine that does initiallization if this flag is */
		}
							/* not set at all */
	}

	EV_BREAK(SUR_MAIN, BIT_29,  DebugDump(stderr,1));

	return(flag);

}
#endif /* PHASE_EXEC_LIB | PHASE_EXEC_TOOLS | PHASE_EV_LIB | PHASE_EV_TOOLS */

void TPA_ChangeFlag::
DebugDump(FILE *fout, int indent)
{
#if defined(PHASE_EXEC_LIB) ||  defined(PHASE_EV_LIB) 
	fprintf(fout, "%sGlobal = 0x%08X Config = 0x%08X Pattern = 0x%08X Context = 0x%08X\n", 
			EV_NS(ev_Indent (indent)),
			Read(Global), Read(Config), Read(Pattern), Read(Context));
#else
	fprintf(fout, "%sGlobal = 0x%08X Config = 0x%08X Pattern = 0x%08X Context = 0x%08X\n", 
			EV_NS(" "),
			Read(Global), Read(Config), Read(Pattern), Read(Context));
#endif /* PHASE_EXEC_LIB | PHASE_EXEC_TOOLS | PHASE_EV_LIB | PHASE_EV_TOOLS */
}
