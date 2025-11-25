#ifndef DLMID_HXX
#define DLMID_HXX
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        Module: DLMid.hxx - Header file for the Mid for Test Methods.

        Created: Don Organ  June 4, 1992 - basically broke out from the
		previous Mid.hxx.

	History:
	  6-25-93  vas  Added test_current_ppmu and test_voltage_ppmu
	 10-31-97  jfa  Added test_frequency
	  4-07-99  vas  Combined test_current_ppmu and test_voltage_ppmu into test_current_pmu and test_voltage_pmu
                          and added test_capacitance (SPR LTXsj21402)
	  5-19-99  vas  Restored TestCurrentPPMU and TestVoltagePPMU (SPR LTXsj21402)

 ***************************************************************************/

#include <stdio.h>
#ifndef WIN32
#include <Mid.hxx>
#else
#include <tr_typedefs.h>
#endif

// /usr/include/X11/X.h:214:23: note: expanded from macro 'GenericEvent'

#ifdef GenericEvent
#undef GenericEvent
#endif

 /* Declare these classes here for now - they should be removed when Ivy's stuff matches in ev_datalog.hxx (DVO 6/20/92) */
class EV_DlogBase;
class EV_ExecStartDlog;
class EV_ExecEndDlog;
class EV_SetupDlog;
class EV_TestDlog;
class EV_SummaryDlog;
class EV_WaferDlog;
class EV_CharacterizeDlog;
class EV_EndOfTestDlog;
class EV_ResetDlog;
class EV_ReleaseDlog;
class EV_VoltagePMUDlog;
class EV_VoltageAdcDlog;
class EV_LinearityDlog;
class EV_FrequencyDlog;
class EV_CurrentPMUDlog;
class EV_CurrentPSDlog;
class EV_CurPSPatDlog;
class EV_PatsDlog;
class EV_PinsDlog;
class EV_PSeqDlog;
class EV_PinsTypeDlog;
class EV_FloatDlog;
class EV_IntDlog;
class EV_RedundancyDlog;
class EV_CapacitanceDlog;
class EV_TextDlog;


/* The EV_DLogType enum is the replacement for the DLFunction enum defined in the evm_BaseDlogMethod
   class. The DLFunction enum remains just for compatibility reasons with existing DLMids. The Dlog
   events have grown past 32 events which was a designed in restriction. I wasn't able to fix it
   perfectly because of the generic MidInfo interface to all methods. But I was able to change that
   interface into a 64 bit integer, getting us 64 events for now. So I changed over the Dlog methods
   to a flat enum with a function to create the effective bit field (until we move to the 64 bit
   compiler, bit field enums only support 32 bits). That is implemented using the DLB method of the
   evm_BaseDlogMethod class. If you have to add another Dlog event:
	1) Add a new enum entry just before EV_DLNoType in the EV_DlogType enum. 
	2) Add a new virtual method in the evm_BaseDlogMethod class.
	3) Have the evm_BaseDlogMethod version of the method call the DefaultFmt entry.
	4) If the new method requires a new dlog class, add a casting operator to the
	   EV_DlogBase class.
	5) Add the new prototypes to the DLfunc_names array in DLMid.cxx before the last entry. Use
	   the evm_BaseDlogMethod::END_FUNCTIONS DLFunction setting for the old_func entry.
*/

enum EV_DlogType {
    EV_DLSetup,					/* EV_SetupDlog class */
    EV_DLExecStart,				/* EV_ExecStartDlog class */
    EV_DLExecEnd,				/* EV_ExecEndDlog class */
    EV_DLStartTest,				/* EV_TestDlog class */
    EV_DLEndTest,				/* EV_EndOfTestDlog class */
    EV_DLReset,					/* EV_ResetDlog class */
    EV_DLSummary,				/* EV_SummaryDlog class */
    EV_DLWafer,					/* EV_WaferDlog class */
    EV_DLCharacterize,				/* EV_CharacterizeDlog class */
    EV_DLRelease,				/* EV_ReleaseDlog class */
    EV_DLTestVoltagePMU,			/* EV_VoltagePMUDlog class */
    EV_DLTestVoltageADC,			/* EV_VoltageAdcDlog class */
    EV_DLTestCurrentPMU,			/* EV_CurrentPMUDlog class */
    EV_DLTestCurrentPS,				/* EV_CurrentPSDlog class */
    EV_DLTestCurrentPSPattern,			/* EV_CurPSPatDlog class */
    EV_DLTestPatterns,				/* EV_PatsDlog class */
    EV_DLTestPins,				/* EV_PinsDlog class */
    EV_DLTestPinsSeq,				/* EV_PSeqDlog class */
    EV_DLTestPinType,				/* EV_PinsTypeDlog class */
    EV_DLTestFloat,				/* EV_FloatDlog class */
    EV_DLTestInt,				/* EV_IntDlog class */
    EV_DLTestCapacitance,			/* EV_CapacitanceDlog class */
    EV_DLText,					/* EV_TextDlog class */
    EV_DLTestLinearity,				/* EV_LinearityDlog class */
    EV_DLTestFrequency,				/* EV_FrequencyDlog class */
    EV_DLProgramLoad,
    EV_DLProgramUnload,
    EV_DLProcessStart,
    EV_DLProcessEnd,
    EV_DLResetRecover,
    EV_DLTestRedundancy,			/* EV_RedundancyDlog class */
    EV_DLDefaultFormat,				/* EV_DlogBase class (one of the above) */
    EV_DLGenericEvent,				/* EV_DlogBase class (one of the above) */
    EV_DLNoType
};
#ifndef WIN32
const char *EV_DlogTypeName(EV_DlogType);

/*****************************************************************************************************
				evm_BaseDlogMethod
 *****************************************************************************************************/
#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
class evm_BaseDlogMethod : public evm_BaseMethod
#else
class evm_BaseDlogMethod
#endif
{
	public:
		typedef unsigned64 DLEntryFlags;
		enum DLFunction {
			/* As of R14.2.0, these are no longer the way you add events. Look at the
			   comment on the EV_DlogType above. Do not change or delete this enum. */
			NONE                          = 0x00000000,
			PROGRAM_LOAD		      = 0x00000001,
			PROGRAM_UNLOAD		      = 0x00000002,
			PROCESS_START		      = 0x00000004,
			PROCESS_END		      = 0x00000008,
			RESET_RECOVER		      = 0x00000010,
			SETUP_EVENT		      = 0x00000020,
			START_OF_TEST_EVENT	      = 0x00000040,
			END_OF_TEST_EVENT	      = 0x00000080,
			RESET_EVENT		      = 0x00000100,
			RELEASE_EVENT		      = 0x00000200,
			TEST_VOLTAGE_PMU_EVENT	      = 0x00000400,
			TEST_VOLTAGE_ADC_EVENT	      = 0x00000800,
			TEST_CURRENT_PMU_EVENT	      = 0x00001000,
			TEST_CURRENT_PS_EVENT	      = 0x00002000,
			TEST_CURRENT_PS_PATTERN_EVENT = 0x00004000,
			TEST_PATTERNS_EVENT	      = 0x00008000,
			TEST_PINS_EVENT		      = 0x00010000,
			TEST_PINS_SEQ_EVENT	      = 0x00020000,
			TEST_PINS_TYPE_EVENT	      = 0x00040000,
			TEST_FLOAT_EVENT	      = 0x00080000,
			TEST_INT_EVENT		      = 0x00100000,
			TEST_CAPACITANCE_EVENT	      = 0x00200000,
			TEXT_EVENT		      = 0x00400000,
			SUMMARY_EVENT		      = 0x00800000,
                        EXEC_START_EVENT	      = 0x01000000,
                        EXEC_END_EVENT		      = 0x02000000,
			WAFER_EVENT                   = 0x04000000,
			CHARACTERIZE_EVENT            = 0x08000000,
			TEST_LINEARITY_EVENT	      = 0x10000000,
			TEST_REDUNDANCY_EVENT	      = 0x20000000,
			TEST_FREQUENCY_EVENT	      = 0x40000000,
			END_FUNCTIONS                 = 0x80000000
		};
                struct function_names_struct {
		    evm_BaseDlogMethod::DLFunction old_func;
		    evm_BaseDlogMethod::DLEntryFlags function;
		    const char *name;
		    const char *function_name;
		    const char *prototype_name;
		    const char *func_definition;
		    EV_DlogType dltype;
		} ;

    static function_names_struct *function_names;

		static	const char*	Name(DLEntryFlags);		/* Gives name of the enumeration. Error if more than one flag is set. */
		static	const char*	FunctionName(DLEntryFlags);	/* Gives name of the user-definable function. Error if more than one flag is set. */
		static	const char*	PrototypeName(DLEntryFlags, const char*, const char*, const char*);/* Gives C++ prototype. Error if more than one flag is set. */
		static	const char*	FunctionDefinition(DLEntryFlags, const char*, const char*);/*Similar to PrototypeName(), but create actual definition
									used in the .cxx file */
		static	int		NumOfFlags();		/* How many of the bit flags exist. */
		static	int		NumOfFlagsSet(DLEntryFlags);/* How many of the bit flags are set. */
		static	DLEntryFlags	GetFlag(int which) {/* Returns the indicated single flag. 0 returns 1st, etc. */
		    return (((which >= 0) && (which < NumOfFlags ())) ?
				function_names[which].function :
				DLEntryFlags (0));
		};                                     /* GetFlag() */

		static DLEntryFlags GetFlag(DLFunction func);
		static DLEntryFlags DLB(EV_DlogType dltype) 	{ return ((evm_BaseDlogMethod::DLEntryFlags)1 << dltype); }

									/* max legal which if NumOfFlagsSet() -1. 0 is returned on error. */
		static	int		Which(DLEntryFlags);	/* Which bit flag is this Function? Return -1 if more than one flag is set. */
		static	boolean		IsFlagSet(DLEntryFlags, int which);
		static	void		SetFlag(DLEntryFlags&, int which);

#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
		evm_BaseDlogMethod();
      virtual ~evm_BaseDlogMethod( void );

		/* Any of the following virtual functions may be defined in the derived class's TestMethod. These
			correspond to the flags in enum Function. In all cases, the FILE* argument is where the
			routine should write the output to. The boolean immediate indicates whether the routine
			is being called immediately on the datalog event (TRUE), or has been buffered (FALSE),
			such that the tester state has changed since the data was collected.  The void*ptr is
			reserved for future expansion. */

                virtual void    ExecStart(EV_ExecStartDlog&, FILE*, boolean immed, void *ptr=NULL);
                virtual void    ExecEnd(EV_ExecEndDlog&, FILE*, boolean immed, void *ptr=NULL);
		virtual	void	Setup(EV_SetupDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual	void	StartOfTest(EV_TestDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual	void	Summary(EV_SummaryDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual void    Wafer(EV_WaferDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual void    Characterize(EV_CharacterizeDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual	void	EndOfTest(EV_EndOfTestDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual	void	Reset(EV_ResetDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual	void	Release(EV_ReleaseDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual	void	TestVoltagePMU(EV_VoltagePMUDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual	void	TestVoltageADC(EV_VoltageAdcDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual	void	TestLinearity(EV_LinearityDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual	void	TestFrequency(EV_FrequencyDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual	void	TestCurrentPMU(EV_CurrentPMUDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual	void	TestCurrentPS(EV_CurrentPSDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual	void	TestCurrentPSPattern(EV_CurPSPatDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual	void	TestPatterns(EV_PatsDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual	void	TestPins(EV_PinsDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual	void	TestPinsSeq(EV_PSeqDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual	void	TestPinsType(EV_PinsTypeDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual	void	TestFloat(EV_FloatDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual	void	TestInt(EV_IntDlog&, FILE*, boolean immed, void*ptr=NULL);
                virtual void    TestCurrentPPMU(EV_CurrentPMUDlog&, FILE*, boolean immed, void*ptr=NULL);
                virtual void    TestVoltagePPMU(EV_VoltagePMUDlog&, FILE*, boolean immed, void*ptr=NULL);
 		virtual	void	TestCapacitance(EV_CapacitanceDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual	void	Text(EV_TextDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual	void	TestRedundancy(EV_RedundancyDlog&, FILE*, boolean immed, void*ptr=NULL);
		virtual void 	DefaultFmt(EV_DlogType,EV_DlogBase &,FILE *,boolean,void*ptr=NULL);
		virtual void 	GenericEvent(EV_DlogType,EV_DlogBase &,FILE *,boolean);

		/* The following virtual functions must be defined by Method Tool (reside in the Mid) */
		virtual	void		DebugDump(FILE *fout=stderr,int indent=0);

	private:

#endif
}; /* class evm_BaseDlogMethod */

inline evm_BaseDlogMethod::DLEntryFlags evDLBit(EV_DlogType dltype)
	{ return evm_BaseDlogMethod::DLB(dltype); }

/*****************************************************************************************************
				evmDLMidData
 *****************************************************************************************************/


#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM
class evm_DLMidData : public evm_BaseMidData
{
  public:
    evm_DLMidData(	const char*	name,
			int		rev,
			const char*	file,
			const char*	date,
			const char*	descr,
			evm_BaseDlogMethod::DLFunction,
			const char*	filter,
			method_siteType ms_type,
			const char*     build_info );

    evm_DLMidData(	const char*	name,
			int		rev,
			const char*	file,
			const char*	date,
			const char*	descr,
			evm_BaseDlogMethod::DLEntryFlags,
			const char*	filter,
			method_siteType ms_type,
			const char*     build_info );

    evm_DLMidData(	const char*	the_name,
			int		the_rev,
			const char*	the_file,
			const char*	the_date,
			const char*	the_descr,
			EV_Enum*	the_elist,
			int		the_elist_size,
			EV_MidParam*	the_plist,
			int		the_plist_size,
			evm_BaseDlogMethod::DLFunction the_function,
			const char*	the_filter,
			method_siteType the_ms_type,
			const char*     the_build_info );

    evm_DLMidData(	const char*	the_name,
			int		the_rev,
			const char*	the_file,
			const char*	the_date,
			const char*	the_descr,
			EV_Enum*	the_elist,
			int		the_elist_size,
			EV_MidParam*	the_plist,
			int		the_plist_size,
			evm_BaseDlogMethod::DLEntryFlags the_function,
			const char*	the_filter,
			method_siteType the_ms_type,
			const char*     the_build_info );

    evm_BaseDlogMethod::DLEntryFlags GetFunctionFlags()	{ return FunctionFlags; };
    int	NumOfFlagsSet()			{ return evm_BaseDlogMethod::NumOfFlagsSet(FunctionFlags); };
    evm_BaseDlogMethod::DLEntryFlags GetFunctionFlag(int which) { return evm_BaseDlogMethod::GetFlag(which); };
    int	Which()				{ return evm_BaseDlogMethod::Which(FunctionFlags); };

    virtual void DebugDump(FILE *fout=stderr, int indent=0);
    virtual boolean InstallIntoSharedMemory();
    virtual boolean VerifySharedMemory();
    virtual ev_type	GetType()			{ return EV_MID_DLOG_FORMAT; };

  private:
    evm_BaseDlogMethod::DLEntryFlags	FunctionFlags;
};
#endif

#endif

#endif
