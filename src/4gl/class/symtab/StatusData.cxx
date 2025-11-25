
#include <StatusData.hxx>

/* ***************************************************************************** */
/* EVO_StatusData */

EVO_StatusData::
~EVO_StatusData ()
{
}

/* ***************************************************************************** */
/* EVO_WFTableStatusData */

EVO_WFTableStatusData::
EVO_WFTableStatusData () : 
   Handle(0), NewData(-1), 
   OldData(-1), NewSymbol(0), OldSymbol(0),
   EVO_StatusData (EVO_StatusData::WFTableStatusData)	
{ 
}

EVO_WFTableStatusData::
~EVO_WFTableStatusData ()
{
}


/* ***************************************************************************** */
/* PatternLVStatusData */

PatternLVStatusData::
PatternLVStatusData():
  lv_status(EVP_Synced), 
  EVO_StatusData (EVO_StatusData::LVPatternStatusData)
{
}

PatternLVStatusData::
~PatternLVStatusData ()
{
}

/* ***************************************************************************** */
/* EVP_PatGroupStatusData */

EVP_PatGroupStatusData::
~EVP_PatGroupStatusData ()
{
}

/* ***************************************************************************** */
/* EVO_ThreadStatusData */
EVO_ThreadStatusData::
EVO_ThreadStatusData () 
  : EVO_StatusData (EVO_StatusData::ThreadStatusData), 
    thread_evt (EVP_ThreadVirgin), 
    thread_status (0) 
{ 
}

EVO_ThreadStatusData::
~EVO_ThreadStatusData ()
{
}

/* ***************************************************************************** */
/* EVO_PSeqStatusData */

EVO_PSeqStatusData::EVO_PSeqStatusData () 
	:wf_table(NULL), EVO_StatusData (EVO_StatusData::PatSeqStatusData)
{
}

EVO_PSeqStatusData::EVO_PSeqStatusData (const EVO_WFTable *wf_tbl) :
	wf_table(wf_tbl),EVO_StatusData (EVO_StatusData::PatSeqStatusData)      
{ 
}

EVO_PSeqStatusData::
~EVO_PSeqStatusData ()
{
}

/* ***************************************************************************** */
/* ExprStatusData */

ExprStatusData::
~ExprStatusData ()
{
}

/* ***************************************************************************** */
/* TIPatternStatusData */

TIPatternStatusData::
~TIPatternStatusData ()
{
}

/* ***************************************************************************** */

EVO_ObjPathChangeData::EVO_ObjPathChangeData(const char *old_path,
                                             const char *new_path)
      : EVO_StatusData(EVO_StatusData::CachePathStatusChange),
        OldPath(old_path),
        NewPath(new_path)
{
}

/* ***************************************************************************** */

SignalHeaderStatusData::
SignalHeaderStatusData(): EVO_StatusData(EVO_StatusData::SignalHeaderStatusData), sh_status(EVP_SHSynced) {}

SignalHeaderStatusData::
~SignalHeaderStatusData() {}

AliasMapStatusData::AliasMapStatusData(): EVO_StatusData(EVO_StatusData::AliasMapStatusData) {}
AliasMapStatusData::~AliasMapStatusData() {}

TimeSetStatusData::
TimeSetStatusData () :
    EVO_StatusData (EVO_StatusData::TimeSetStatusData),
    ts_event (EVP_TSSynced),
    generic_data1 (0),
    generic_data2 (0)
{ }

TimeSetStatusData::
~TimeSetStatusData ()
{ }

void TimeSetStatusData::
SetTimeSetEvent (EVP_TimeSetEvent event)
{
    ts_event = event;
}

void TimeSetStatusData::
SetGenericData1 (int data)
{
    generic_data1 = data;
}

void TimeSetStatusData::
SetGenericData2 (int data)
{
    generic_data2 = data;
}

EVP_TimeSetEvent TimeSetStatusData::
GetTimeSetEvent () const
{
    return (ts_event);
}
