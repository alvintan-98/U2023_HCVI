#ifndef TEST_PROG_STAGE3_HXX
#define TEST_PROG_STAGE3_HXX

#include <EV_Attr.hxx>
#include <TestProg.hxx>
#include <WFDescription.hxx>
#include <PrimitiveArrays.hxx>
#include <FlatArray.hxx>
#include <array_typedefs.hxx>

// class PatternManager;		// embedded into VirtualSegmentAllocator class in /vobs/src/rtus

#ifndef HSIO_MEMORYMANAGER_HXX
#include <HSIO_MemoryManager.hxx>
#endif

#ifndef VIRTUALSEGMENTALLOCATOR_HXX
#include <VirtualSegmentAllocator.hxx>
#endif


#define EV_MAX_NUM_BASE_PERIODS		4		/* twice more than we currently support */
class EV_TestProg_Stage3 : public BaseSharedObject {
private:
	BaseSharedObjectPtr WidManagerPtr;
	boolean TableCreated[EVP_END_EXECUTE_MODE];
	TranslationTablePtr DriveTablePtr[EVP_END_EXECUTE_MODE];
	TranslationTablePtr CompareTablePtr[EVP_END_EXECUTE_MODE];
	TranslationTablePtr CombinedTablePtr[EVP_END_EXECUTE_MODE];
	EV_WFDescriptor wfd;
	double BasePeriod[EV_MAX_NUM_BASE_PERIODS];
	boolean RevBCTGen;
	boolean TG4Fixed;
//	PatternManagerPtr PatternMgrPtr;
	int CTMUTransactionCount;
	boolean HardwareDecompression; // Flag to determine if hardware decompression can be used.
	double BaseTick[EV_MAX_NUM_BASE_PERIODS];
	double HalfBaseTick[EV_MAX_NUM_BASE_PERIODS];
	evM_LookupDataStorageArray FLMYLookups;
	PatSetupCachePtr PatSetupTimingCachePtr;
	EV_SyncRefPatBaseCachePtr SyncRefPatternBaseCachePtr;
	EV_HsioMemoryManagerPtr HsioMemoryManagerPtr;

public:
	EV_TestProg_Stage3 ();
	~EV_TestProg_Stage3 ();

	EV_WFDescriptor *GetResuableWfd ();
	void SetBasePeriod (double base_per, int which = 0);
	double GetBasePeriod (int which = 0);
	double GetBaseTick (int which = 0);
	double GetHalfBaseTick (int which = 0);
	int64 TimeToTicks (double value, int which = 0);
	double TicksToTime (int64 value, int which = 0);
	boolean IsTableCreated (EVP_ExecutionMode mode) const;
	void MarkTableCreated (EVP_ExecutionMode mode);
	TranslationTablePtr &GetDriveTranslationTablePtr (EVP_ExecutionMode mode);
	TranslationTable *GetDriveTranslationTable (EVP_ExecutionMode mode);
	TranslationTablePtr &GetCompareTranslationTablePtr (EVP_ExecutionMode mode);
	TranslationTable *GetCompareTranslationTable (EVP_ExecutionMode mode);
	TranslationTablePtr &GetCombinedTranslationTablePtr (EVP_ExecutionMode mode);
	TranslationTable *GetCombinedTranslationTable (EVP_ExecutionMode mode);
	void SetRevBCTGen(boolean flag);
	boolean GetRevBCTGen();
	void SetTG4Fixed(boolean flag);
	boolean GetTG4Fixed();
//	PatternManager *GlobalPatternManagerPtr ();
        void IncCTMUTransactionCount();

	int GetNumFLMYLookups() const;
	int AllocFLMYLookup();
	void ReleaseFLMYLookup(int id);
	evM_LookupDataStorage &GetFLMYLookup(int id);
	const evM_LookupDataStorage *GetFLMYLookup(int id) const;
	int CompressFLMYLookup(int id);

	void DebugDump (FILE *fout, int indent, const char *section) const;
	void DebugDump (FILE *fout = stdout, int indent = 0) const
	{
	    DebugDump(fout, indent, NULL);
	}
	EV_SyncRefPatBaseCache *GetSyncRefPatBaseCachePtr () const;
}; // class EV_TestProg_Stage3

inline evM_LookupDataStorage &EV_TestProg_Stage3::GetFLMYLookup(int id)
{
    return *(FLMYLookups[id].dref());
}

inline EV_WFDescriptor *EV_TestProg_Stage3::GetResuableWfd ()
{
	return &wfd;
}

inline double EV_TestProg_Stage3::GetBasePeriod (int which)
{
    return ((which > 0) && (which < EV_MAX_NUM_BASE_PERIODS)) ? BasePeriod[which] : BasePeriod[0];
}
inline double EV_TestProg_Stage3::GetBaseTick (int which)
{
    return ((which > 0) && (which < EV_MAX_NUM_BASE_PERIODS)) ? BaseTick[which] : BaseTick[0];
}
inline double EV_TestProg_Stage3::GetHalfBaseTick (int which)
{
    return ((which > 0) && (which < EV_MAX_NUM_BASE_PERIODS)) ? HalfBaseTick[which] : HalfBaseTick[0];
}
inline boolean EV_TestProg_Stage3::IsTableCreated (EVP_ExecutionMode mode) const
{
	return (boolean) TableCreated[mode];
}
inline void EV_TestProg_Stage3::MarkTableCreated (EVP_ExecutionMode mode)
{
	TableCreated[mode] = TRUE;
}
inline TranslationTablePtr &EV_TestProg_Stage3::GetDriveTranslationTablePtr (EVP_ExecutionMode mode)
{
	return DriveTablePtr[mode];
}
inline TranslationTable *EV_TestProg_Stage3::GetDriveTranslationTable (EVP_ExecutionMode mode)
{
	return (TableCreated[mode]) ? (TranslationTable *)DriveTablePtr[mode].dref () : NULL; 
}
inline TranslationTablePtr &EV_TestProg_Stage3::GetCompareTranslationTablePtr (EVP_ExecutionMode mode)
{
	return CompareTablePtr[mode];
}
inline TranslationTable *EV_TestProg_Stage3::GetCompareTranslationTable (EVP_ExecutionMode mode)
{
	return (TableCreated[mode]) ? (TranslationTable *)CompareTablePtr[mode].dref () : NULL; 
}
inline TranslationTablePtr &EV_TestProg_Stage3::GetCombinedTranslationTablePtr (EVP_ExecutionMode mode)
{
	return CombinedTablePtr[mode];
}
inline TranslationTable *EV_TestProg_Stage3::GetCombinedTranslationTable (EVP_ExecutionMode mode)
{
	return (TableCreated[mode]) ? (TranslationTable *)CombinedTablePtr[mode].dref () : NULL; 
}
inline void EV_TestProg_Stage3::SetRevBCTGen(boolean flag)
{
	RevBCTGen = flag;
}
inline boolean EV_TestProg_Stage3::GetRevBCTGen()
{
	return RevBCTGen;
}
inline void EV_TestProg_Stage3::SetTG4Fixed(boolean flag)
{
	TG4Fixed = flag;
}
inline boolean EV_TestProg_Stage3::GetTG4Fixed()
{
	return TG4Fixed;
}

inline TranslationTable *
CombinedTransTable (EVP_ExecutionMode mode)
{
	return EV_CURTP -> Stage3 () -> GetCombinedTranslationTable (mode);
}

// extern PatternManager *GlobalPatternManagerPtr ();
extern double ev_VirtualBasePeriod (double primary_per, EVP_ExecutionMode exec_mode = EVP_ExecuteNormal);
extern EV_HsioMemoryManager *GetHsioMemoryManagerPtr ();
#endif

