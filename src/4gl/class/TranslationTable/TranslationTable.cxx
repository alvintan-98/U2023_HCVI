

#ifndef TESTPROG_HXX
#include <TestProg.hxx>
#endif

// Entry states, corresponding to the entry state categories
// UTL_DriveTIEntries and UTL_CompareTIEntries).
// 20090122 Lmullen - Moved here from /vobs/src/include/WFDescription.hxx
   
static struct {
    UTL_StateType drive;
    UTL_StateType compare;
} EVt_EntryEnums[] = {
    {   UTL_XCARE,      UTL_NO_STATE },         /* UTL_DriveTS &        UTL_CompareTS */
    {   UTL_XCARE,      UTL_NO_STATE },         /* UTL_EnterUnknown &   UTL_EnterNone */
    {   UTL_DR_P,       UTL_CP_OPEN_L },        /* UTL_EnterPrevious &  UTL_EnterOpenLow */
    {   UTL_DR_L,       UTL_CP_OPEN_H },        /* UTL_EnterLow &       UTL_EnterOpenHigh */
    {   UTL_DR_H,       UTL_CP_OPEN_D },        /* UTL_EnterHigh &      UTL_EnterOpenData */
    {   UTL_DR_OFF,     UTL_CP_OPEN_F },        /* UTL_EnterOff &       UTL_EnterOpenFloat */
};

UTL_StateType TranslationTable::
EVt_GetEnterType (int etype,TTableType type)
{
    if ((etype >= EVT_TSMinorEntry) && (etype < EVT_TIEntryBiggestSize)) {
        return (type == TranslationTable::Compare) ? EVt_EntryEnums[etype].compare : EVt_EntryEnums[etype].drive;
    }
    return (type == TranslationTable::Compare) ? EVt_EntryEnums[0].compare : EVt_EntryEnums[0].drive;
}

/* ***************************************************************************** */

TranslationTable::
TranslationTable(TTableType type, EVP_ExecutionMode mode, int)
  : BaseSharedObject ()
{
}

/* ***************************************************************************** */

TranslationTable::
~TranslationTable()
{
}



