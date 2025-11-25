#ifndef TPA_CHANGEFLAG_HXX
#define TPA_CHANGEFLAG_HXX
#include <time.h>
#include <stdio.h>
#include <tr_typedefs.h>


/* Each TPA DPR will contain one TPA_ChangeFlag that records the time stuffed 	*/
/* in by the first Ev_exec to initiallize the entry. Note: not all entries are	*/
/* going to be the same as various parts are reinitiallized.			*/
/* Each TestProg on the TC (Ev_exec) will have a TPA_ChangeFlag that records	*/
/* the state of the change flags the last time the Ev_exec was up to date.	*/
/* The operations are simple:							*/
/*  tpa_server clears all entries to 0 on startup				*/
/*  Ev_exec processes the entires by checking the TPA's TPA_ChangeFlag.		*/
/*	if the TPA's flag is 0, then perform the required tasks and set TPA's 	*/
/* 		flag to current time(). For D100, set both TPA's to same time() */
/* 	if the TPA's flag is not 0 and is not Ev_exec's then perform the 	*/
/*		required tasks, and set the Ev_exec's flag to TPA's.		*/
/* 	if the TPA's flag is the same as Ev_exec's then no action is required.	*/
/*										*/
/* 										*/

#define TPA_CHANGESIZE 10

#ifdef __cplusplus

class TPA_ChangeFlag {
	public:
		enum TPA_ChangeType {
			Global = 0, 	/* if any changes occures then this is changed */
					/* cuts down on number of reads */
			Config,		/* if dynamic configuration need to be redone */
			Pattern,	/* if patterns needs reallocation and reload */
			Context,	/* if new tpa test context is required */
					/*    new context includes new stored state, */
					/*    focus cal, pin mapping and groups */
			StdCal1,	/* reload standard Cal tables for head 1 */
			StdCal2,	/* reload standard Cal tables for head 2 */
			Power,		/* potential power up happened */
			MaxType
		};

		TPA_ChangeFlag();
		~TPA_ChangeFlag();


#if PHASE_EXEC_LIB | PHASE_EXEC_TOOLS | PHASE_EV_LIB | PHASE_EV_TOOLS

			/* check the state of the change flags on the TPA */
			/* both TPA_ChangeFlag's may change depending on  */
			/* the state of the flags.			  */
			/* if flags were updated due to changes, then the */
			/* new flag value is returned. Otherwise, return 0*/

		unsigned32 Check( TPA_ChangeFlag *Flag[], TPA_ChangeType Type = Global, 
				void (*UpdateRoutine)(void)=NULL, void (*InitRoutine)(void)=NULL );

#endif /* PHASE_EXEC_LIB | PHASE_EXEC_TOOLS | PHASE_EV_LIB | PHASE_EV_TOOLS */

		unsigned32 Read( TPA_ChangeType Type) const;

		void Init();			/* clear all entires to 0 */

		void DebugDump(FILE *fout, int indent = 0);

		void Clear( TPA_ChangeType Type );	 /* clear off the entry to initial state */
	private:

		void Load(TPA_ChangeFlag From);	/* copy all entries over */
		void Write( TPA_ChangeType Type, unsigned32 value);

		unsigned32	Array[TPA_CHANGESIZE];	/* block of storage */
				/* this is fixed size so if more enumerations are */
				/* added the size will not change, leaving EV_TestProg */
				/* unchanged. */

};

#else /* __cplusplus */

typedef unsigned32 	TPA_ChangeFlag[TPA_CHANGESIZE];

#endif /* __cplusplus */

#endif /* TPA_CHANGEFLAG_HXX */
