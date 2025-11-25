//+++
//****************************************************************************
//
//   Revision Information:
//
//   $Revision: $
//   $Date:    $
//   $Author: $
//
//****************************************************************************
//
//   $Workfile: CSCTracer.cpp $
//
//=============================================================================
//
//   Copyright(c) Credence Systems Inc., 2004
//
//   Version:        1.0
//
//   Date:           03/18/2004
//
//   Author:         S. Whalen
//
//   Description:    Based on the DebugClass by M.J. Fox
// Copyright (C) Maurice J. Fox 2000
// Permission is granted to use this code without restriction as
// long as this copyright notice appears in all source files.
//
//
//=============================================================================
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//
//
//=============================================================================
//---

//include files
#include "CSCTracer.h"
#include <algorithm>
#include <iomanip>
#include <iterator>
#include <assert.h>  //remove is used by class used by external customers

//namespace usage
using namespace std;

//statics, consts, defines, etc.
#if defined(_WIN32)
#include <windows.h>
#define IOSFLAGSDECL unsigned int
#else
#define IOSFLAGSDECL  std::ios_base::fmtflags
#endif  //defined(_MSC_VER) && defined(_WIN32)

#if defined(_MSC_VER)
//warning 4290 function is declared using exception specification,
//which Visual C++ accepts but does not implement
#pragma warning( disable : 4290 )
#define EXPANDED_FUNCTION_SIG __FUNCSIG__;
#elif defined(__GNUC__)
#define EXPANDED_FUNCTION_SIG __PRETTY_FUNCTION__;
#else
#define EXPANDED_FUNCTION_SIG __FUNCTION__;
#endif


///////////////////////////////////////////////////////////////////////////////
//  TscTime
//
//  Description:
//
//  Parameters:
//
//  Returns:
//
//  Commnets:
//
///////////////////////////////////////////////////////////////////////////////
CSCBENCHTTIMEFCNDECL TscTime(CSCTracer::utTime *Tb)
{
#if defined(_WIN32)
   QueryPerformanceCounter ( reinterpret_cast<LARGE_INTEGER*>(&(Tb->U64)));
   return;
#else
   CSC_GET_CPUCNT( Tb->U64 );
   return(0);
#endif //defined(_WIN32)

}




///////////////////////////////////////////////////////////////////////////////
//  TscFtime
//
//  Description:
//
//  Parameters:
//
//  Returns:
//
//  Commnets:
//
///////////////////////////////////////////////////////////////////////////////
CSCBENCHTTIMEFCNDECL TscFtime(CSCTracer::utTime *Tb)
{

   return 0;
}


///////////////////////////////////////////////////////////////////////////////
//  ostream &operator<<(ostream &, const CSCTracer::utTime &Tb )
//
//  Description:
//
//  Parameters:
//
//  Returns:
//
//  Commnets:
//
///////////////////////////////////////////////////////////////////////////////
ostream &operator<<(ostream &OS, const CSCTracer::utTime &Tb )
{
	//
	//init stream
	//
	// IOSFLAGSDECL iosFlags = OS.flags();
	// OS.flags( ios::internal|ios::hex|ios::showbase );
	// char cFill = OS.fill( '0' );

   // OS << setw((sizeof(Tb.U64) * 2)+2) << Tb.U64 << dec << flush;
   // OS << " ; " << (unsigned int)Tb.TB.time << ":" << Tb.TB.millitm
   //    << "[" << Tb.TB.timezone << ", "
   //    << hex << setw((sizeof(Tb.TB.dstflag))*2+2) << Tb.TB.dstflag
   //    << "]" << flush;

	// //restore stream
	// OS.fill( cFill );
	// OS.flags( iosFlags );


   return(OS);
}//end of stream out

///////////////////////////////////////////////////////////////////////////////
//  operator >> (istream &OS, CSCTracer::utTime &Tb)
//
//  Description:
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
istream &operator>>(istream &IS, CSCTracer::utTime &Tb){

   // //init stream; skip white spaces
   // IOSFLAGSDECL iosFlags = IS.flags(ios::skipws);

   // //clear Tb
   // memset(&Tb,0,sizeof(Tb));

   // //extract class attributes
   // IS >> Tb.U64;
   // IS.sync();

   // //extract time_b
   // IS.ignore(80,';');  //find & extract delimiter
   // IS >> Tb.TB.time;
   // IS.ignore(80,':');  //find & extract delimiter
   // IS >> Tb.TB.millitm;
   // IS.ignore(80,'[');  //find & extract delimiter
   // IS >> Tb.TB.timezone;
   // IS.ignore(80,',');  //find & extract delimiter
   // IS >> Tb.TB.dstflag;
   // IS.ignore(80,']');  //find & extract delimiter

   // //restore stream
   // IS.sync();
   // IS.flags(iosFlags);

   return(IS);
}//end of stream extractor


///////////////////////////////////////////////////////////////////////////////
//  ostream &operator<<(ostream &OS, const CSCTracer::PST &P )
//
//  Description:
//
//  Parameters:
//
//  Returns:
//
//  Commnets:
//
///////////////////////////////////////////////////////////////////////////////
ostream &operator<<(ostream &OS, const CSCTracer::PST &P )
{
   //assume binary image of union will be OK...sorry, not readily readable
   OS << "pair_string_size " << (unsigned int)P.first.size() << " " << flush;
   if(P.first.size()) { OS << P.first <<  " " << P.second << flush; }

   return(OS);
}//end of stream out

///////////////////////////////////////////////////////////////////////////////
//  istream &operator>>(istream &IS, CSCTracer::PST &P){
//
//  Description:
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
istream &operator>>(istream &IS, CSCTracer::PST &P){

   //init stream; skip white spaces
   IOSFLAGSDECL iosFlags = IS.flags(ios::skipws);

   //declarations
   unsigned int nStrLen=0;

   //extract tag {pair_string_size}
   IS >> P.first;
   IS.sync();
   P.first.clear();

   //extract string length
   IS >> nStrLen;
   IS.sync();
   IS.ignore();

   //create string
   char *pStr= new char[nStrLen + 1]; //add space for NULL
   assert(pStr);
   memset(pStr, 0, nStrLen + 1);
   //read string
   IS.read(pStr,nStrLen);
   //assign
   P.first= pStr;
   IS.sync();
   IS >> P.second;


   //restore stream
   if(pStr) delete []pStr;
   IS.sync();
   IS.flags(iosFlags);

   return(IS);
}//end of stream extractor


///////////////////////////////////////////////////////////////////////////////
// Static member assignments
///////////////////////////////////////////////////////////////////////////////
int CSCTracer::m_nLevel = 0;
bool CSCTracer::m_bDebuggingEn = false;
bool CSCTracer::m_bTracingEn = false;
bool CSCTracer::m_bTimingEn = true;
unsigned long long int CSCTracer::m_nClkTicks = 1;
double   CSCTracer::m_dblClkRate = 1.0;
CSCTracer::utTime CSCTracer::m_ordArray[ kOrdSize ];

const char kcSeparator = ':';

vector<string> CSCTracer::m_Keywords;
vector<string> CSCTracer::m_Functions;
vector<string> CSCTracer::m_Timekeys;
vector<CSCTracer::PST> CSCTracer::m_Timers;
std::ostream *CSCTracer::m_pOS= &std::cout;

CSCTracer::teClkSel  CSCTracer::m_ClkSel= CSCTracer::keClkSel_TSC;
CSCTracer::CSCBenchTimeFcnPtr  CSCTracer::m_pfcnGetTime= &TscTime;



///////////////////////////////////////////////////////////////////////////////
//  FindS
//
//  Description: Unary Operator for Find String in a Pair
//
//  Parameters:
//
//  Returns:
//
//  Commnets:
//
///////////////////////////////////////////////////////////////////////////////
class CSCTracer::FindS{
public:

   static void SetS(const string &S);

   static void ClearS();

   bool operator()(std::pair<std::string, CSCTracer::utTime> P){return m_S == P.first;}

private:
   static string m_S;
};

string CSCTracer::FindS::m_S;

void CSCTracer::FindS::SetS(const string &S)
{
   m_S = S;
   return;
}

void CSCTracer::FindS::ClearS()
{
   m_S.clear();
   return;
}




///////////////////////////////////////////////////////////////////////////////
//  operator >> (istream &OS, CSCTracer &P)
//
//  Description:
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
ostream &operator<< ( ostream &OS, const CSCTracer &P )
{
	//
	//init stream
	//
	ios::fmtflags iosFlags = OS.flags();
	OS.flags( ios::internal|ios::dec|ios::showbase );
	char cFill = OS.fill( '0' );

   // object state data;
   OS << "m_strFunctionName " << (unsigned int)P.m_strFunctionName.size()
      << " " << (P.m_strFunctionName.empty()? " ":P.m_strFunctionName.c_str()) << endl;

	OS << "m_bTiming " << ( P.m_bTiming ? 1:0 )
	   << "  m_bRawTime " << ( P.m_bRawTime ? 1:0 )
      << "  m_bGoingIn " << ( P.m_bGoingIn ? 1:0 )
      << "  m_tStart " << P.m_tStart << endl;

	//Static elements
	OS << "m_nLevel " << P.m_nLevel
	   << "  m_bDebuggingEn " << ( P.m_bDebuggingEn ? 1:0 )
      << "  m_bTracingEn " << ( P.m_bTracingEn ? 1:0 )
      << "  m_bTimingEn " << ( P.m_bTimingEn ? 1:0 )
      << endl;
	OS << "m_dblClkRate " << P.m_dblClkRate
	   << " m_nClkTicks " << hex << setw((sizeof(unsigned long long int)*2)+2)<< P.m_nClkTicks
      << endl;
	OS << "m_ClkSel " << P.m_ClkSel
      << (TscTime == P.m_pfcnGetTime ? " TscTime":" ftime")
      << endl;

   //keyword vectors
   std::ostream_iterator<std::string> out(OS, "\n");
   OS << "m_Keywords.size " << dec << (unsigned int)P.m_Keywords.size() << endl;
   if(P.m_Keywords.size()){ copy(P.m_Keywords.begin(), P.m_Keywords.end(), out); }

   OS << "m_Functions.size " << dec << (unsigned int)P.m_Functions.size() << endl;
   if(P.m_Functions.size()){ copy(P.m_Functions.begin(), P.m_Functions.end(), out); }

   OS << "m_Timekeys.size " << dec << (unsigned int)P.m_Timekeys.size() << endl;
   if(P.m_Timekeys.size()){ copy(P.m_Timekeys.begin(), P.m_Timekeys.end(), out); }

   //Timer(s)
   //Named Timers
   OS << "m_Timers.size " << dec << (unsigned int)P.m_Timers.size() << endl;
   if(P.m_Timers.size()){ copy(P.m_Timers.begin(), P.m_Timers.end(), ostream_iterator<CSCTracer::PST> (OS, "\n")); }

   //Ordinay Timers
   //this would be a large amount of data to dump &, for now, timer data is not persisted
   //so insert the ordinal array size and skip the value display
   OS << "m_ordArray.size " << dec << P.kOrdSize << endl;

	//restore stream
	OS.fill( cFill );
	OS.flags( iosFlags );

	return( OS );
}//end of stream inserter

///////////////////////////////////////////////////////////////////////////////
//  operator >> (istream &OS, CSCTracer &P)
//
//  Description:
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
istream &operator>>( istream &IS, CSCTracer &P )
{
	//
	// init stream
	//
	ios::fmtflags iosFlags = IS.flags();
	IS.flags( ios::skipws );

   //declarations
   std::string myTmpString;
   int nVal;
   CSCTracer::utTime myTime;
   CSCTracer::PST myPST;
	int numVectors = 0;
	int i = 0;

	//
	// object state data
   IS >> myTmpString; //function name tag
   IS >> myTmpString; //string size
   getline(IS, myTmpString, '\n');//function name does not persist
   IS.sync();
   IS >> myTmpString >> nVal; // extract m_bTiming
	P.m_bTiming = ( nVal ? true : false );
   IS.sync();
   IS >> myTmpString >> nVal; // extract m_bRawTime
	P.m_bRawTime = ( nVal ? true : false );
   IS.sync();
   IS >> myTmpString >> nVal; // extract m_bGoingIn
	P.m_bRawTime = ( nVal ? true : false );
   IS >> myTmpString >> myTime; // extract m_tStart, timer values do not persist
   IS.sync();

   //
	//Static elements
	IS >> myTmpString >> nVal; //m_nLevel does not persist,
   IS.sync();
   IS >> myTmpString >> nVal; // extract m_bDebuggingEn
   IS.sync();
	P.m_bDebuggingEn = ( nVal ? true : false );
   IS >> myTmpString >> nVal; // extract m_bTracingEn
   IS.sync();
	P.m_bTracingEn = ( nVal ? true : false );
   IS >> myTmpString >> nVal; // extract m_bTimingEn
   IS.sync();
	P.m_bTimingEn = ( nVal ? true : false );

   IS >> myTmpString >> P.m_dblClkRate; // extract m_dblClkRate
   IS.sync();
   IS >> myTmpString >> P.m_nClkTicks; // extract m_nClkTicks
   IS.sync();
   IS >> myTmpString >> nVal >> myTmpString; // extract m_ClkSel
   IS.sync();
	P.SetClockSel(( CSCTracer::teClkSel )nVal ); //apply clock source selection

	//
	// keyword vectors
   // m_Keywords
	P.m_Keywords.clear();  // first clear m_Keywords
	IS >> myTmpString >> numVectors;
   IS.ignore(); //strip EOL
   IS.sync();
	for( i=0 ; i<numVectors ; i++ ){
      myTmpString.clear();
      getline(IS, myTmpString, '\n');
      IS.sync();
		P.m_Keywords.push_back( myTmpString );
	}//endloop

   // m_Functions
	P.m_Functions.clear();  // first clear m_Functions
	IS >> myTmpString >> numVectors;
   IS.ignore(); //strip EOL
   IS.sync();
	for( i=0 ; i<numVectors ; i++ ){
      myTmpString.clear();
      getline(IS, myTmpString, '\n');
      IS.sync();
		P.m_Functions.push_back( myTmpString );
	}//endloop

   // m_Timekeys
	P.m_Timekeys.clear();  // first clear m_Functions
	IS >> myTmpString >> numVectors;
   IS.ignore(); //strip EOL
   IS.sync();
	for( i=0 ; i<numVectors ; i++ ){
      myTmpString.clear();
      getline(IS, myTmpString, '\n');
      IS.sync();
		P.m_Timekeys.push_back( myTmpString );
	}//endloop

   // m_Timers
	P.m_Timers.clear();  // first clear m_Timers
	IS >> myTmpString >> numVectors;
   IS.ignore(); //strip EOL
   IS.sync();
	for( i=0 ; i<numVectors ; i++ ){
      IS >> myPST;
      IS.ignore();
      IS.sync();
      memset(&(myPST.second), 0 , sizeof(myPST.second));//timer values do not persist
		P.m_Timers.push_back( myPST );
	}//endloop

	//
	// ordinal timers
	IS >> myTmpString >> numVectors;
   IS.ignore();

	//
	// restore stream
	//
   IS.sync();
   IS.flags( iosFlags );

	return( IS );
} // end of stream extractor

///////////////////////////////////////////////////////////////////////////////
//  CSCTracer(const char * f)
//
//  Description:
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
CSCTracer::CSCTracer(const char * f):m_strFunctionName(f), m_bTiming(false), m_bRawTime(false),
m_bGoingIn(false) {
   memset(&m_ordArray,0,sizeof(m_ordArray));
   memset(&m_tStart,0,sizeof(m_tStart));
   m_nLevel++;
   if(tracing(m_strFunctionName))
      Enter();
	return;
}

///////////////////////////////////////////////////////////////////////////////
//  CSCTracer()
//
//  Description: Destructor
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
CSCTracer::~CSCTracer() {
   if(tracing(m_strFunctionName)){
      Exit();
   }//endif
   m_nLevel--;
   m_strFunctionName.clear();
   return;
}


///////////////////////////////////////////////////////////////////////////////
//  TscClkRate()
//
//  Description: Destructor
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
void CSCTracer::TscClkRate( const double  dblMHz )
{
   m_dblClkRate =(dblMHz != 0.0 ? (dblMHz * 1.0e06):1.0);

	return;
}


///////////////////////////////////////////////////////////////////////////////
//  tracing()
//
//  Description:
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
bool
CSCTracer::tracing(const string & f) {
    if(!m_bTracingEn) return false;

    return (m_Functions.empty() ||
    find(m_Functions.begin(),m_Functions.end(),f) != m_Functions.end());
}

///////////////////////////////////////////////////////////////////////////////
//  debugging()
//
//  Description:
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
bool CSCTracer::debugging(const string & k)
{
    if(!m_bDebuggingEn) return false;

    return (m_Keywords.empty() ||
    find(m_Keywords.begin(),m_Keywords.end(),k) != m_Keywords.end());
}

///////////////////////////////////////////////////////////////////////////////
//  IntTiming()
//
//  Description:
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
bool CSCTracer::IntTiming(const string & t)
{
    if(!m_bTimingEn) return false;

    return(m_Timekeys.empty() ||
    find(m_Timekeys.begin(),m_Timekeys.end(),t) != m_Timekeys.end());
}

///////////////////////////////////////////////////////////////////////////////
//  insertTime()
//
//  Description:
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
std::ostream & CSCTracer::insertTime( utTime& Tb )
{

   // //if TSC, Tb has been used to store a uint64
   // if( keClkSel_TSC == m_ClkSel ) {
   //    ( *m_pOS ) << "  " << Tb.U64 << flush;
   // }//endif

   // //cast removes compiler warning for implicit "conversion of time_t to long"
   // if( keClkSel_RTC == m_ClkSel ){
   //    ( *m_pOS ) << "  " << ( unsigned long long int )Tb.TB.time << flush;
   //    ( *m_pOS ) << "." << Tb.TB.millitm << flush;
   // }//endif
   return( *m_pOS );
}

///////////////////////////////////////////////////////////////////////////////
//  insertTime()
//
//  Description:
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
double CSCTracer::insertTimeEnd( utTime Finish, utTime Start)
{
   // //declarations
   double dblRet= 0;

   // //calc diff time
   // switch (m_ClkSel){
   //    case keClkSel_TSC:   //Time Stamp Conter in clock ticks
   //       dblRet= double( Finish.U64 - Start.U64)/m_dblClkRate;
   //       break;

   //    case keClkSel_RTC:   //System Real Time Clock
   //       Finish.TB.time -= Start.TB.time; //TB must be greater than Start
   //       if( Finish.TB.millitm < Start.TB.millitm ){
   //          Finish.TB.time--; //dec seconds
   //          Finish.TB.millitm += 1000; //add carry
   //       }//endif
   //       Finish.TB.millitm -= Start.TB.millitm;
   //       dblRet = ( double )Finish.TB.time + (( double )Finish.TB.millitm )/1000;
   //       break;

   //    default:
   //       break;

   //  }//end switch

   //  ( *m_pOS ) << "  " << dblRet << flush;

   return(dblRet);
}

///////////////////////////////////////////////////////////////////////////////
//  Enter()
//
//  Description: Enter method handles both function trace and fcn timing
//
//  Parameters:
//
//  Returns:
//
//  Comments:
//
///////////////////////////////////////////////////////////////////////////////
void CSCTracer::Enter()
{

   //collect time stamp
   (m_pfcnGetTime)( &m_tStart ); //Collect time stamp

   //display function name/entry message
   CSCTracer::indent();
   (*m_pOS) << "=> " << m_strFunctionName ;

   //If function timing
   if(!m_bTiming){
//      (m_pfcnGetTime)( &m_tStart ); //Collect time stamp
      insertTime(m_tStart); //stamp entry
   }//endif

   //append end of line
   (*m_pOS) << endl;

   return;
}

///////////////////////////////////////////////////////////////////////////////
//  Exit()
//
//  Description: Exit method handles both function trace and fcn timing
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
void CSCTracer::Exit()
{
   //Collect time stamp
   utTime Tb= {0};
   if(m_bTiming)(m_pfcnGetTime)( &Tb );

   //display function name/exit message
   CSCTracer::indent();

   //print entry message
   if(m_pOS){
      (*m_pOS) << "<= " << m_strFunctionName;

      //stamp exit
      if(m_bTiming){
         insertTimeEnd(Tb,m_tStart);
      }//endif

      //append end of line
      (*m_pOS) << endl;
   }//endif

   return;
}

///////////////////////////////////////////////////////////////////////////////
//  indent()
//
//  Description:
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
void CSCTracer::indent()
{
   if(!m_pOS) return;  //check for valid stream

   //determine size of indent for level
   std::string strIndent( 2* (m_nLevel < static_cast<int>(kTraceLimit) ? m_nLevel : kTraceLimit), ' ');

   //print entry message
   (*m_pOS) << strIndent << flush;

   return;
}

///////////////////////////////////////////////////////////////////////////////
//  Dbg()
//
//  Description:
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
void CSCTracer::Dbg(const string & k, const char * s)
{
   if(!m_pOS || !debugging(k)) return; //early exit

   //indent message
   indent();

   //print entry message
   (*m_pOS) << k << ": " << s << "\n";

   return;
}

///////////////////////////////////////////////////////////////////////////////
//  Dbg()
//
//  Description:
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
void CSCTracer::Dbg(const string & k, const int i)
{
   if(!m_pOS || !debugging(k)) return; //early exit

   //indent message
   indent();

   //print entry message
   (*m_pOS) << k << ": " << i << "\n";

}

///////////////////////////////////////////////////////////////////////////////
//  Dbg()
//
//  Description:
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
void CSCTracer::Dbg(const string & k, const float f)
{
   if(!m_pOS || !debugging(k)) return; //early exit

   //indent message
   indent();

   //print entry message
   (*m_pOS) << k << ": " << f << "\n";

}

///////////////////////////////////////////////////////////////////////////////
//  Dbg()
//
//  Description:
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
void CSCTracer::Dbg(const string & k, const char * s, int i)
{
   if(!m_pOS || !debugging(k)) return; //early exit

   //indent message
   indent();

   //print entry message
   (*m_pOS) << k << ": " << s << i << "\n";

   return;
}

///////////////////////////////////////////////////////////////////////////////
//  Dbg()
//
//  Description:
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
void CSCTracer::Dbg(const string & k, const char * s, const string &i)
{
   if(!m_pOS || !debugging(k)) return; //early exit

   //indent message
   indent();

   //print entry message
   (*m_pOS) << k << ": " << s << i << "\n";

   return;
}


///////////////////////////////////////////////////////////////////////////////
//  TimeStart()
//
//  Description:
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
void CSCTracer::TimeStart(const char *t, const char *s)
{
   string T(t);
   TimeStart(T,s);
   return;
}

///////////////////////////////////////////////////////////////////////////////
//  TimeStart()
//
//  Description: Start Named Timer
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
void CSCTracer::TimeStart(const string &t, const char *s)
{
    if(!IntTiming(t)) return;

   //find timer
   FindS::SetS(t);//set helper string
//   std::vector<std::pair<std::string, utTime> >::iterator Itr;
   std::vector<PST>::iterator Itr;
   Itr = find_if(m_Timers.begin(), m_Timers.end(), FindS());
   FindS::ClearS();//clear helper string, attend GNU STL string leak
   //if timer does not exist, add to end
   if(Itr == m_Timers.end()){
      utTime Tb= {0};
//      m_Timers.push_back(make_pair(t,Tb));
      m_Timers.push_back(PST(t,Tb));
      Itr = m_Timers.end(); //adjust iterator
      Itr--;
   }//endif

   //Collect time stamp
   (m_pfcnGetTime)( &(Itr)->second );

   //display message is desired
   if( m_pOS && s) {
       indent();
      (*m_pOS) << t << ": " << s << "  " << flush;
      insertTime((Itr)->second);
      (*m_pOS) << endl;
    }//endif

    return;
}

///////////////////////////////////////////////////////////////////////////////
//  TimeEnd()
//
//  Description:
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
double CSCTracer::TimeEnd(const char *t, const char *s, bool bVerbose)
{
	string T(t);
   return( TimeEnd(T, (bVerbose ? s:NULL)) );
}

///////////////////////////////////////////////////////////////////////////////
//  TimeEnd()
//
//  Description:
//
//  Parameters:
//
//  Returns:
//
//  Comments:  Raw timing mode is not used in the CSCTracer implementation of
//             Maurice J. Fox's Debug Class
//
///////////////////////////////////////////////////////////////////////////////
double CSCTracer::TimeEnd(const string &t, const char *s)
{
   //collect time stamp
   static double returnTime = 0;
   static utTime Tb= { 0 };
  	( m_pfcnGetTime )( &Tb );//code review sighting to get time before early exit evaluation

   //exit if not interval timing
   if( !IntTiming( t )) {
		return( 0.0 );
	}//endif

   //display message
   if( m_pOS){
      indent();
      ( *m_pOS ) << t << ": " << (s?s:" ") << "  " << flush;
   }//endif

   //find timer
   FindS::SetS( t ); //set helper string
//   std::vector<std::pair<std::string, utTime> >::iterator Itr;
   std::vector<PST>::iterator Itr;
   Itr = find_if( m_Timers.begin(), m_Timers.end(), FindS());
   FindS::ClearS();//clear helper string, attend GNU STL string leak

   //If found, diff time
   if( Itr != m_Timers.end())	{
      returnTime= insertTimeEnd(Tb, Itr->second);
		( *m_pOS ) << endl;
   }//endif

   return( returnTime );
}


///////////////////////////////////////////////////////////////////////////////
//  SetClockSel(CSCTracer::teClkSel ClkSel)
//
//  Description:
//
//  Parameters:
//
//  Returns:
///////////////////////////////////////////////////////////////////////////////
CSCTracer::teClkSel CSCTracer::SetClockSel(CSCTracer::teClkSel ClkSel)
{
   //declarations
   CSCTracer::teClkSel tmpClk= m_ClkSel; //capture current object state

   //current only valid for RTC and TSC
   //switch clock source selection
   switch(ClkSel){
      case keClkSel_RTC:
         m_pfcnGetTime= TscFtime; //update GetTime function ptr
         m_ClkSel= ClkSel; //update object state
         break;
      case keClkSel_TSC:
         m_pfcnGetTime= TscTime; //update GetTime function ptr
         m_ClkSel= ClkSel; //update object state
         break;
      default:
         tmpClk =keClkSel_Invalid;
   }//end switch

   return(tmpClk);
}

#if defined(_MSC_VER)
//re-enable warning
#pragma warning( default : 4290 )
#endif //if defined(_MSC_VER)
