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
//   $Workfile: UT_CSCTracer.cpp $ 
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
//   Description:    Unit Test for the CSCTracer class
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
// demo2 deliver test
// 
//<unitTestName>UT_CSCTracer</unitTestName>
//<unitTestFiles>
//CSCTracer.h
//CSCTracer.cpp
//</unitTestFiles>
// 
//---


//
//include files
#include <algorithm>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <assert.h>
#include <time.h>
#include "CSCTracer.h"

#if defined(_WIN32)
#include <windows.h>
#else
#include <unistd.h>
#endif


//
//namespace usage
using namespace std;

//
//const, defines, etc.

#if defined(_MSC_VER)
#define USLEEP Sleep
#elif defined(__GNUC__)
#define USLEEP usleep
#endif

const unsigned long K_WAIT = 1 * CLOCKS_PER_SEC;

const char KSZDEBUGEN[]= "D:";
const char KSZDEBUGOFF[]= "d:";
const char KSZTRACEEN[]= "T:";
const char KSZTRACEOFF[]= "t:";
const char KSZINTERVALEN[]= "M:";
const char KSZINTERVALOFF[]= "m:";

const char KSZKWDEBUG[]= "Dbg1";
const char KSZKWF1[]= "f1";
const char KSZKWF2[]= "f2";
const char KSZKWINTERVAL[]= "T0";
const char KSZKWINTERVAL1[]= "T1";
const char KSZKWINTERVAL2[]= "T2";

const string KSZTRACER1= "Tracer1";
const string KSZTRACER2= "Tracer2";
const string K_ENABLEALL= "D:T:M:";
const string K_DISABLEALL= "d:t:m:";

const unsigned int KSTRSTREAMSIZE= 4096;

const CSCTracer::teClkSel kteClkSelDefault= CSCTracer::keClkSel_TSC;
const unsigned long long int knNormFactorDefault= 1;
const double knClkRateDefault= 1.0;
const unsigned long long int knNormFactor= 10;
const double knClkRate= 10.0;

const CSCTracer::teClkSel ClkSelReturn[] = {
      CSCTracer::keClkSel_Unknown,
      CSCTracer::keClkSel_TSC,   
      CSCTracer::keClkSel_RTC,
      CSCTracer::keClkSel_Invalid,
   };

const CSCTracer::teClkSel ClkSelSet[] = {
      CSCTracer::keClkSel_Unknown,
      CSCTracer::keClkSel_RTC,
      CSCTracer::keClkSel_TSC,   
      CSCTracer::keClkSel_TSC,
   };


///////////////////////////////////////////////////////////////////////////////
//Class teebufff
///////////////////////////////////////////////////////////////////////////////
class teebuf : public streambuf
{
public:
   teebuf(streambuf *s1, streambuf *s2) : buf1(s1), buf2(s2) {;}
   teebuf() {buf1=NULL;buf2=NULL;}
   virtual ~teebuf();

   int Create(streambuf *s1, streambuf *s2= NULL);

protected:
   int  xsputn( char const *s, int nLen );

   virtual int overflow( int c = EOF );
   virtual int underflow();


private:
   streambuf *buf1; //primary buffer
   streambuf *buf2; //secondary buffer


};//end of class teebuf

teebuf::~teebuf(){

   //do nothing
   //Tee buffer does not own streambuf objects
   
}

int teebuf::Create(streambuf *s1, streambuf *s2)
{

   if(!s1) return(0);

   buf1= s1;

   buf2= s2;

   return(1);
}


int teebuf::xsputn( char const *s, int nLen )
{
   int res1, res2;
   res1 = buf1->sputn( s, nLen );
   res2 = buf2->sputn( s, nLen );

   return( res1 );
}

int teebuf::overflow( int c )
{
   buf2->sputc( c );
   buf1->sputc( c );

   return(c);
}

int teebuf::underflow()
{

   //do nothing teebuf is for out streaming only

   return(0); //ostream only
}
///////////////////////////////////////////////////////////////////////////////
//end Class teebufff
///////////////////////////////////////////////////////////////////////////////


//
//File Wide declarations
ofstream g_fdLog;
ostream *g_pfdExe= static_cast<ofstream *>(&std::cout); // Execution Log device
ofstream *g_pfdData= static_cast<ofstream *>(&std::clog);	  // Data Log device
teebuf   g_tbuffer;  // put this here until I have a good idea for how to do this

#define EXELOG    (*g_pfdExe)
#define DATALOG   (*g_pfdData)


//
//function Prototypes
int ConfigureCommandOptions(int argc, char **argv, string &sDataLogFile);
void myExit( void );


static void f1(void);
static void f2(void);
int main( int argc, char * argv[] ) {
   float fFloat = 1;
   int   nInt = -1;
   unsigned int k=0;

   unsigned int nErrCount= 0;
   unsigned int nECLast= 0;
   double dblTime1=0;
   string msg;
   string strSpecify;
   string sDataLogFile;

   char cBuffer[KSTRSTREAMSIZE]= {0};
   char cChkBuffer[KSTRSTREAMSIZE]= {0};
   memset(cBuffer, 0, KSTRSTREAMSIZE);
   memset(cChkBuffer, 0, KSTRSTREAMSIZE);
   stringstream oss;
   stringstream oss2;
   stringstream oss3;

   oss.flags(ios::internal|ios::dec|ios::showbase);
   oss.fill('0');

   //assign exit routine
   atexit( myExit );

   //Configure Command Options
   ConfigureCommandOptions(argc, argv, sDataLogFile);

   //Static Functions
   //** verify initial state **
   EXELOG << "verify initial state: " << flush;
   if ( CSCTracer::isDebugEn()){ //Debug disabled
      msg += "CSCTracer::isDebugEn(); ";
      nErrCount++;
   }//endif
   if ( CSCTracer::isTraceEn()){ //Trace disabled
      msg += "CSCTracer::isTraceEn(); ";
      nErrCount++;
   }//endif
   if ( !CSCTracer::isTimingEn()){ //Interval Timing Enabled
      msg += "CSCTracer::isTimingEn(); ";
      nErrCount++;
   }//endif
   if ( CSCTracer::GetClockSel() != kteClkSelDefault){ //Debug disabled
      msg += "CSCTracer::GetClockSel(); ";
      nErrCount++;
   }//endif
   if ( CSCTracer::GetNormalFactor() != knNormFactorDefault){ //default normalizaiton
      msg += "CSCTracer::GetNormalFactor(); ";
      nErrCount++;
   }//endif
   if ( CSCTracer::GetTscClkRate() != knClkRateDefault){ //Default TSC Clock Rate
      msg += "CSCTracer::GetTscClkRate(); ";
      nErrCount++;
   }//endif

   //section pass/fail message
   if (nErrCount == nECLast){
      EXELOG << "Pass" << endl;
   }else{
      EXELOG << "Fail" << endl 
         << "\t" << msg << endl;
      msg.clear();
      nECLast = nErrCount;
   }//endif

 
   // 
   //** construction **
   EXELOG << "Simple Construction: " << flush;
   CSCTracer Tracer1(KSZTRACER1.c_str());
   if (Tracer1.GetInstanceName() != KSZTRACER1){
      msg += "CSCTracer Tracer1(KSZTRACER1.c_str()); ";
      nErrCount++;
   }//endif

   { //create a local scope
      CSCTracer *pTracer2= new CSCTracer(KSZTRACER2.c_str(), false);
      if (!pTracer2) {
         assert(pTracer2);
      }else{
         if (pTracer2->GetInstanceName() != KSZTRACER2){
            msg += "pTracer2= new CSCTracer(KSZTRACER2.c_str(), false); ";
            nErrCount++;
         }//endif

         delete pTracer2;
         pTracer2= NULL;
      }//endif

   }

   //section pass/fail message
   if (nErrCount == nECLast){
      EXELOG << "Pass" << endl;
   }else{
      EXELOG << "Fail" << endl 
         << "\t" << msg << endl;
      msg.clear();
      nECLast = nErrCount;
   }//endif

   //
   //** Other non-Time/Trace/Debug **
   //* OStream stuff *
   EXELOG << "OStream Attributes: " << flush;
   CSCTracer::SetOStream(&oss2);
   if (CSCTracer::GetOStream() != &oss2){
      msg += "CSCTracer::SetOStream(&oss2); ";
      nErrCount++;
   }//endif

   CSCTracer::Sync(); //nothing really to test here...but we call all functions anyway...

   //section pass/fail message
   if (nErrCount == nECLast){
      EXELOG << "Pass" << endl;
   }else{
      EXELOG << "Fail" << endl 
         << "\t" << msg << endl;
      msg.clear();
      nECLast = nErrCount;
   }//endif

   //
   //* Normalization *
   EXELOG << "Normalization: " << flush;
   CSCTracer::Normalize(knNormFactor);
   if (CSCTracer::GetNormalFactor() != knNormFactor){
      msg += "CSCTracer::GetNormalFactor(); ";
      nErrCount++;
   }//endif

   CSCTracer::TscClkRate(knClkRate);
   if (CSCTracer::GetTscClkRate() != (knClkRate * 1e06)){//TscRate set in MHz
      msg += "CSCTracer::GetTscClkRate(); ";
      nErrCount++;
   }//endif

   CSCTracer::Normalize(0);
   if (CSCTracer::GetNormalFactor() != knNormFactorDefault){
      msg += "CSCTracer::Normalize(0); ";
      nErrCount++;
   }//endif

   CSCTracer::TscClkRate(0);
   if (CSCTracer::GetTscClkRate() != knClkRateDefault){
      msg += "CSCTracer::TscClkRate(0); ";
      nErrCount++;
   }//endif


   //section pass/fail message
   if (nErrCount == nECLast){
      EXELOG << "Pass" << endl;
   }else{
      EXELOG << "Fail" << endl 
         << "\t" << msg << endl;
      msg.clear();
      nECLast = nErrCount;
   }//endif

   //
   //** Set/GetClock stuff **
   EXELOG << "Timer Clock Source Selection: " << flush;
   CSCTracer::teClkSel RetClkSel= CSCTracer::keClkSel_Unknown;
   for (k=CSCTracer::keClkSelFirst; k <= CSCTracer::keClkSelLast; k++ ){
      RetClkSel = CSCTracer::SetClockSel(CSCTracer::teClkSel(k));
      //test return value
      if (RetClkSel != ClkSelReturn[k]){
         sprintf(cChkBuffer, "CSCTracer::SetClockSel(%i); ", k);
         msg += cChkBuffer;
         nErrCount++;
      }//endif

      //test current value
      if (CSCTracer::GetClockSel() != ClkSelSet[k]){
         sprintf(cChkBuffer, "CSCTracer::GetClockSel(%i); ", k);
         msg += cChkBuffer;
         nErrCount++;
      }//endif
   }//end loop

   //section pass/fail message
   if (nErrCount == nECLast){
      EXELOG << "Pass" << endl;
   }else{
      EXELOG << "Fail" << endl 
         << "\t" << msg << endl;
      msg.clear();
      nECLast = nErrCount;
   }//endif

   //
   //** specify operation **
   //* debug message output enable *
   EXELOG << "specify operation: " << endl;
   EXELOG << "\tspecify debug: " << flush;
   CSCTracer::specify(KSZDEBUGEN); //enable debug messages
   if ( !CSCTracer::isDebugEn()){ //Debug now enabled
      msg += "CSCTracer::isDebugEn(); ";
      nErrCount++;
   }//endif
   CSCTracer::specify(KSZDEBUGOFF); //disable debug messages
   if ( CSCTracer::isDebugEn()){ //Debug now disabled
      msg += "CSCTracer::isDebugEn(); ";
      nErrCount++;
   }//endif

   strSpecify = KSZDEBUGEN; //enable messages
   strSpecify += KSZKWDEBUG; //enable a debug keword
   CSCTracer::specify(strSpecify.c_str()); //disable debug messages
   if ( !CSCTracer::isDebugEn()){ //Debug now enabled
      msg += "CSCTracer::isDebugEn(); ";
      nErrCount++;
   }//endif

   strSpecify = KSZKWDEBUG; // debug keword
   if ( !CSCTracer::FindDebugKey(strSpecify)){ //Find Keyword
      msg += "CSCTracer::FindDebugKey(strSpecify); ";
      nErrCount++;
   }//endif

   //section pass/fail message
   if (nErrCount == nECLast){
      EXELOG << "Pass" << endl;
   }else{
      EXELOG << "Fail" << endl 
         << "\t" << msg << endl;
      msg.clear();
      nECLast = nErrCount;
   }//endif


   //* function trace enable * //
   EXELOG << "\tspecify function trace: " << flush;
   CSCTracer::specify(KSZTRACEEN); //enable function trace
   if ( !CSCTracer::isTraceEn()){ //trace now enabled
      msg += "CSCTracer::isTraceEn(); ";
      nErrCount++;
   }//endif
   CSCTracer::specify(KSZTRACEOFF); //disable function trace
   if ( CSCTracer::isTraceEn()){ //function trace now disabled
      msg += "CSCTracer::isTraceEn(); ";
      nErrCount++;
   }//endif

   strSpecify = KSZTRACEEN; //enable function trace
   strSpecify += KSZKWF1; //set trace keyword
   CSCTracer::specify(strSpecify.c_str()); //specify trace enabled
   if ( !CSCTracer::isTraceEn()){ //function trace now enabled
      msg += "CSCTracer::isTraceEn(); ";
      nErrCount++;
   }//endif

   strSpecify = KSZKWF1; // specified function keyword
   if ( !CSCTracer::FindTraceKey(strSpecify)){ //Find Keyword
      msg += "CSCTracer::FindTraceKey(strSpecify); ";
      nErrCount++;
   }//endif

   strSpecify = KSZKWF2; // non-spedified function keyword
   if ( CSCTracer::FindTraceKey(strSpecify)){ //Find Keyword
      msg += "CSCTracer::FindTraceKey(strSpecify);//KSZKWF2 ";
      nErrCount++;
   }//endif

   //section pass/fail message
   if (nErrCount == nECLast){
      EXELOG << "Pass" << endl;
   }else{
      EXELOG << "Fail" << endl 
         << "\t" << msg << endl;
      msg.clear();
      nECLast = nErrCount;
   }//endif


   //
   //* interval timing enable *
   EXELOG << "\tspecify interval timing: " << flush;
   CSCTracer::specify(KSZINTERVALEN); //enable interval timing
   if ( !CSCTracer::isTimingEn()){ //timing now enabled
      msg += "CSCTracer::isTimingEn(); ";
      nErrCount++;
   }//endif
   CSCTracer::specify(KSZINTERVALOFF); //disable interval timing
   if ( CSCTracer::isTimingEn()){ //interval timing now disabled
      msg += "CSCTracer::isTimingEn(); ";
      nErrCount++;
   }//endif

   strSpecify = KSZINTERVALEN; //enable interval timing
   strSpecify += KSZKWINTERVAL; //set timing keword
   CSCTracer::specify(strSpecify.c_str()); //specify interval timing enabled
   if ( !CSCTracer::isTimingEn()){ //timing now enabled
      msg += "CSCTracer::isTimingEn(); ";
      nErrCount++;
   }//endif

   strSpecify = KSZKWINTERVAL; // specified function keword
   if ( !CSCTracer::FindTimingKey(strSpecify)){ //Find Keyword
      msg += "CSCTracer::FindTimingKey(strSpecify); ";
      nErrCount++;
   }//endif


   //section pass/fail message
   if (nErrCount == nECLast){
      EXELOG << "Pass" << endl;
   }else{
      EXELOG << "Fail" << endl 
         << "\t" << msg << endl;
      msg.clear();
      nECLast = nErrCount;
   }//endif

   //
   //* specify all disabled * 
   EXELOG << "\tspecify all disabled: " << flush;
   CSCTracer::specify(K_DISABLEALL.c_str()); //specify all

   //all specified keywords should now be gone
   strSpecify = KSZKWINTERVAL; // specified timing keyword
   if ( CSCTracer::FindTimingKey(strSpecify)){ //Find Keyword
      msg += "CSCTracer::FindTimingKey(strSpecify); ";
      nErrCount++;
   }//endif

   strSpecify = KSZKWF1; // specified function keword
   if ( CSCTracer::FindTraceKey(strSpecify)){ //Find Keyword
      msg += "CSCTracer::FindTraceKey(strSpecify); ";
      nErrCount++;
   }//endif

   strSpecify = KSZKWDEBUG; // debug keword
   if ( CSCTracer::FindDebugKey(strSpecify)){ //Find Keyword
      msg += "CSCTracer::FindDebugKey(strSpecify); ";
      nErrCount++;
   }//endif


   //section pass/fail message
   if (nErrCount == nECLast){
      EXELOG << "Pass" << endl;
   }else{
      EXELOG << "Fail" << endl 
         << "\t" << msg << endl;
      msg.clear();
      nECLast = nErrCount;
   }//endif

   //
   //* specify all enabled *
   EXELOG << "\tspecify all enabled: " << flush;
   CSCTracer::specify(K_ENABLEALL.c_str()); //specify all

   if ( !CSCTracer::isTimingEn()){ //timing now enabled
      msg += "CSCTracer::isTimingEn(); ";
      nErrCount++;
   }//endif

   if ( !CSCTracer::isTraceEn()){ //function trace now enabled
      msg += "CSCTracer::isTraceEn(); ";
      nErrCount++;
   }//endif

   if ( !CSCTracer::isDebugEn()){ //Debug now enabled
      msg += "CSCTracer::isDebugEn(); ";
      nErrCount++;
   }//endif


   //section pass/fail message
   if (nErrCount == nECLast){
      EXELOG << "Pass" << endl;
   }else{
      EXELOG << "Fail" << endl 
         << "\t" << msg << endl;
      msg.clear();
      nECLast = nErrCount;
   }//endif


   //
   //* Streaming operators **
   //stream set to oss
   EXELOG << "Streaming operators: " << flush;
   CSCTracer::specify(K_DISABLEALL.c_str()); //disable traceing
   CSCTracer Tracer2(KSZTRACER2.c_str());
   sprintf(cChkBuffer, "%s%s%s%s%s%s%s", 
      KSZDEBUGEN, KSZKWDEBUG, 
      KSZTRACEEN, KSZKWF1, KSZTRACEEN, KSZKWF2, 
      KSZINTERVALEN);
   CSCTracer::specify(cChkBuffer); //apply keywords
   CSCTracer::TimeStart(KSZKWINTERVAL);  //create timer(s)
   CSCTracer::TimeStart(KSZKWINTERVAL1);  //create timer(s)
   CSCTracer::TimeStart(KSZKWINTERVAL2);  //create timer(s)  

   DATALOG << Tracer1 << endl;   //log tracer1 state
   oss2 << Tracer1 << endl;       //insert tracer1 state
   CSCTracer::specify(K_DISABLEALL.c_str()); //remove keywords
   DATALOG << Tracer2 << endl;   //log tracer2 state
   oss2 >> Tracer2;   
   DATALOG << Tracer2 << endl;   
   nInt = oss2.gcount();
   oss2.sync();

   //check static feature enable flags
   if ( !CSCTracer::isTimingEn()){ //timing now enabled
      msg += "CSCTracer::isTimingEn(); ";
      nErrCount++;
   }//endif

   if ( !CSCTracer::isTraceEn()){ //function trace now enabled
      msg += "CSCTracer::isTraceEn(); ";
      nErrCount++;
   }//endif

   if ( !CSCTracer::isDebugEn()){ //Debug now enabled
      msg += "CSCTracer::isDebugEn(); ";
      nErrCount++;
   }//endif

   //check for static vector keyword
   strSpecify = KSZKWDEBUG; // debug keword
   if ( !CSCTracer::FindDebugKey(strSpecify)){ //Find Keyword
      msg += "CSCTracer::FindTraceKey(";
      msg += strSpecify;
      msg += "); ";
      nErrCount++;
   }//endif

   strSpecify = KSZKWF1; // specified function keword
   if ( !CSCTracer::FindTraceKey(strSpecify)){ //Find Keyword
      msg += "CSCTracer::FindTraceKey(";
      msg += strSpecify;
      msg += "); ";
      nErrCount++;
   }//endif

   strSpecify = KSZKWF2; // specified function keword
   if ( !CSCTracer::FindTraceKey(strSpecify)){ //Find Keyword
      msg += "CSCTracer::FindTraceKey(";
      msg += strSpecify;
      msg += "); ";
      nErrCount++;
   }//endif






   //section pass/fail message
   if (nErrCount == nECLast){
      EXELOG << "Pass" << endl;
   }else{
      EXELOG << "Fail" << endl 
         << "\t" << msg << endl;
      msg.clear();
      nECLast = nErrCount;
   }//endif

   //* specify all disabled & clear keywords * //
   CSCTracer::specify(K_DISABLEALL.c_str()); //specify all

   //* specify all enabled * //
   CSCTracer::specify(K_ENABLEALL.c_str()); //specify all

   //
   //* Debug message routines * //
   EXELOG << "Debug message routines: " << flush;
   //empty stream
   CSCTracer::SetOStream(&oss3);//use of single stringstream is unstable
//   oss.str().clear(); //this does nothing
//   oss.seekp( 0, ios_base::beg );
//   oss.seekg( 0, ios_base::beg );

   Tracer1.Dbg(KSZTRACER1, KSZKWDEBUG); //Dbg(const std::string &, const char *);
   Tracer1.Dbg(KSZTRACER1, nInt);//   void Dbg(const std::string &, int);
   Tracer1.Dbg(KSZTRACER1, fFloat);//   void Dbg(const std::string &, float);
   Tracer1.Dbg(KSZTRACER1, KSZKWDEBUG, nInt);//   void Dbg(const std::string &, const char *, int);
   Tracer1.Dbg(KSZTRACER1, KSZKWDEBUG, KSZTRACER2);//   void Dbg(const std::string &, const char *, const std::string &);
   Tracer1.Dbx(KSZTRACER1, KSZKWDEBUG, KSTRSTREAMSIZE);//   void Dbx(const std::string &, const char *, unsigned long);

   char cDbgMsgStr[]= "    %s: %s\n" \
         "    %s: %i\n" \
         "    %s: %1.0f\n" \
         "    %s: %s%i\n" \
         "    %s: %s%s\n" \
         "    %s: %s%#x\n";
   sprintf(cChkBuffer, cDbgMsgStr, KSZTRACER1.c_str(),KSZKWDEBUG,
                                   KSZTRACER1.c_str(), nInt,
                                   KSZTRACER1.c_str(), fFloat,
                                   KSZTRACER1.c_str(), KSZKWDEBUG, nInt,
                                   KSZTRACER1.c_str(), KSZKWDEBUG, KSZTRACER2.c_str(),
                                   KSZTRACER1.c_str(), KSZKWDEBUG, KSTRSTREAMSIZE);
   if ( strncmp(oss3.str().c_str(), cChkBuffer, strlen(cChkBuffer)) ){ //compare
      msg += "should be:\n";
      msg += cChkBuffer;
      msg += "\nis:\n";
      msg += oss.str().c_str();
      nErrCount++;
   }//endif

   //section pass/fail message
   if (nErrCount == nECLast){
      EXELOG << "Pass" << endl;
   }else{
      EXELOG << "Fail" << endl 
         << "\t" << msg << endl;
      msg.clear();
      nECLast = nErrCount;
   }//endif


   //
   //** TimeStart/End ** //
   //* named timers * //
   EXELOG << "TimeStart/End: " << flush;
   EXELOG << "named timers(TSC): " << endl;
   EXELOG << "\tnamed timers(TSC) w/ no messages: " << flush;
   CSCTracer::SetOStream(&oss);//use of single stringstream is unstable
   CSCTracer::SetClockSel(CSCTracer::keClkSel_TSC);//insure TSC selected

   //static void TimeStart(const std::string & TimerName, const char *szMsg= NULL);
   //static double TimeEnd(const std::string &TimerName, const char * szMsg= NULL);
   //static double TimeEnd(const std::string &TimerName, const char *szMsg, bool bVerbose);
   //with no messages.
   int nOutPos1 = oss.tellp();
   int nOutPos2 = 0;
   CSCTracer::TimeStart(KSZTRACER1);
   nOutPos2= oss.tellp();
   if(nOutPos1 != nOutPos2){
      msg += "CSCTracer::TimeStart(KSZTRACER1);//has message; ";
      nErrCount++;
   }//endif

   dblTime1= CSCTracer::TimeEnd(KSZTRACER1);
   if(dblTime1 == 0){
      msg += "CSCTracer::TimeEnd(KSZTRACER1);//did not start; ";
      nErrCount++;
   }//endif

   sprintf(cChkBuffer, "%s:", KSZTRACER1.c_str());
   oss >> skipws >> cBuffer;
   oss >> dblTime1;
   if(strcmp( cBuffer, cChkBuffer )){
      msg += "CSCTracer::TimeEnd(KSZTRACER1);//bad Timer string; ";
      nErrCount++;
   }//endif

   if(dblTime1 == 0){
      msg += "CSCTracer::TimeEnd(KSZTRACER1);//bad timer value; ";
      nErrCount++;
   }//endif

   dblTime1= CSCTracer::TimeEnd(KSZTRACER1, KSZKWINTERVAL, false);
   if(dblTime1 == 0){
      msg += "CSCTracer::TimeEnd(KSZTRACER1, KSZKWINTERVAL, false);//did not start; ";
      nErrCount++;
   }//endif

   sprintf(cChkBuffer, "%s:", KSZTRACER1.c_str());
   dblTime1= 0;
//   memset(cBuffer, NULL, KSTRSTREAMSIZE);
   memset(cBuffer, 0, KSTRSTREAMSIZE);
   oss >> skipws >> cBuffer;
   oss >> dblTime1;
   if(strcmp( cBuffer, cChkBuffer )){
      msg += "CSCTracer::TimeEnd(KSZTRACER1, KSZKWINTERVAL, false);//bad Timer string; ";
      nErrCount++;
   }//endif

   if(dblTime1 == 0){
      msg += "CSCTracer::TimeEnd(KSZTRACER1, KSZKWINTERVAL, false);//bad timer value; ";
      nErrCount++;
   }//endif


   //section pass/fail message
   if (nErrCount == nECLast){
      EXELOG << "Pass" << endl;
   }else{
      EXELOG << "Fail" << endl 
         << "\t" << msg << endl;
      msg.clear();
      nECLast = nErrCount;
   }//endif


   //static void TimeStart(const std::string & TimerName, const char *szMsg= NULL);
   //static double TimeEnd(const std::string &TimerName, const char * szMsg= NULL);
   //static double TimeEnd(const std::string &TimerName, const char *szMsg, bool bVerbose);
   //with messages.
   //messages are in 3 parts: TimerName Message RawStampValue
   EXELOG << "\tnamed timers(TSC) w/ messages: " << flush;

   CSCTracer::TimeStart(KSZTRACER1, KSZKWINTERVAL);
   oss >> skipws >> cBuffer;
   oss.sync();
   sprintf(cChkBuffer, "%s:", KSZTRACER1.c_str());
   if(strcmp( cBuffer, cChkBuffer )){
      msg += "CSCTracer::TimeStart(KSZTRACER1, KSZKWINTERVAL);//bad timer name; ";
      nErrCount++;
   }//endif

   oss >> skipws >> cBuffer;
   oss.sync();
   if(strcmp( cBuffer, KSZKWINTERVAL )){
      msg += "CSCTracer::TimeStart(KSZTRACER1, KSZKWINTERVAL);//bad message string; ";
      nErrCount++;
   }//endif

   dblTime1= 0;
   oss >> dblTime1;
   oss.sync();
   if(dblTime1 == 0){
      msg += "CSCTracer::TimeStart(KSZTRACER1, KSZKWINTERVAL);//bad timer value; ";
      nErrCount++;
   }//endif

   CSCTracer::TimeEnd(KSZTRACER1, KSZKWINTERVAL);
   oss >> skipws >> cBuffer;
   oss.sync();
   sprintf(cChkBuffer, "%s:", KSZTRACER1.c_str());
   if(strcmp( cBuffer, cChkBuffer )){
      msg += "CSCTracer::TimeEnd(KSZTRACER1, KSZKWINTERVAL);//bad timer name; ";
      nErrCount++;
   }//endif

   oss >> skipws >> cBuffer;
   oss.sync();
   if(strcmp( cBuffer, KSZKWINTERVAL )){
      msg += "CSCTracer::TimeEnd(KSZTRACER1, KSZKWINTERVAL);//bad message string; ";
      nErrCount++;
   }//endif

   dblTime1= 0;
   oss >> dblTime1;
   oss.sync();
   if(dblTime1 == 0){
      msg += "CSCTracer::TimeEnd(KSZTRACER1, KSZKWINTERVAL);//bad timer value; ";
      nErrCount++;
   }//endif

   CSCTracer::TimeEnd(KSZTRACER1, KSZKWINTERVAL, true);
   oss >> skipws >> cBuffer;
   oss.sync();
   sprintf(cChkBuffer, "%s:", KSZTRACER1.c_str());
   if(strcmp( cBuffer, cChkBuffer )){
      msg += "CSCTracer::TimeEnd(KSZTRACER1, KSZKWINTERVAL, true);//bad timer name; ";
      nErrCount++;
   }//endif

   oss >> skipws >> cBuffer;
   oss.sync();
   if(strcmp( cBuffer, KSZKWINTERVAL )){
      msg += "CSCTracer::TimeEnd(KSZTRACER1, KSZKWINTERVAL, true);//bad message string; ";
      nErrCount++;
   }//endif

   dblTime1= 0;
   oss >> dblTime1;
   oss.sync();
   if(dblTime1 == 0){
      msg += "CSCTracer::TimeEnd(KSZTRACER1, KSZKWINTERVAL, true);//bad timer value; ";
      nErrCount++;
   }//endif


   //section pass/fail message
   if (nErrCount == nECLast){
      EXELOG << "Pass" << endl;
   }else{
      EXELOG << "Fail" << endl 
         << "\t" << msg << endl;
      msg.clear();
      nECLast = nErrCount;
   }//endif

   //static void TimeStart(const char * szTimerName, const char *szMsg= NULL);
   //static double TimeEnd(const char *, const char *szMsg= NULL, bool bVerbose= true);
   //with & without messages.
   //messages are in 3 parts: TimerName Message RawStampValue
   EXELOG << "\tnamed timers(TSC) w/ (char*) messages: " << flush;

   //static void TimeStart(const char * szTimerName, const char *szMsg= NULL);
   nOutPos1 = oss.tellp();
   CSCTracer::TimeStart(KSZTRACER2.c_str());
   nOutPos2= oss.tellp();
   if(nOutPos1 != nOutPos2){
      msg += "CSCTracer::TimeStart(KSZTRACER2.c_str());//has message; ";
      nErrCount++;
   }//endif

   nOutPos1 = oss.tellp();
   CSCTracer::TimeStart(KSZTRACER2.c_str(), KSZKWINTERVAL);
   nOutPos2= oss.tellp();
   if(nOutPos1 == nOutPos2){
      msg += "CSCTracer::TimeStart(KSZTRACER2.c_str(), KSZKWINTERVAL);//has no message; ";
      nErrCount++;
   }//endif

   oss >> skipws >> cBuffer;
   oss.sync();
   sprintf(cChkBuffer, "%s:", KSZTRACER2.c_str());
   if(strcmp( cBuffer, cChkBuffer )){
      msg += "CSCTracer::TimeStart(KSZTRACER2.c_str(), KSZKWINTERVAL);//bad timer name; ";
      nErrCount++;
   }//endif

   oss >> skipws >> cBuffer;
   oss.sync();
   if(strcmp( cBuffer, KSZKWINTERVAL )){
      msg += "CSCTracer::TimeStart(KSZTRACER2.c_str(), KSZKWINTERVAL);//bad message string; ";
      nErrCount++;
   }//endif

   oss >> dblTime1;
   oss.sync();
   if(dblTime1 == 0){
      msg += "CSCTracer::TimeStart(KSZTRACER2.c_str(), KSZKWINTERVAL);//bad timer value; ";
      nErrCount++;
   }//endif

   //static double TimeEnd(const char *, const char *szMsg= NULL, bool bVerbose= true);
   nOutPos1 = oss.tellp();
   CSCTracer::TimeEnd(KSZTRACER2.c_str(), KSZKWINTERVAL);
   nOutPos2= oss.tellp();
   if(nOutPos1 == nOutPos2){
      msg += "CSCTracer::TimeStart(KSZTRACER2.c_str(), KSZKWINTERVAL);//has no message; ";
      nErrCount++;
   }//endif

   oss >> skipws >> cBuffer;
   oss.sync();
   sprintf(cChkBuffer, "%s:", KSZTRACER2.c_str());
   if(strcmp( cBuffer, cChkBuffer )){
      msg += "CSCTracer::TimeStart(KSZTRACER2.c_str(), KSZKWINTERVAL);//bad timer name; ";
      nErrCount++;
   }//endif

   oss >> skipws >> cBuffer;
   oss.sync();
   if(strcmp( cBuffer, KSZKWINTERVAL )){
      msg += "CSCTracer::TimeStart(KSZTRACER2.c_str(), KSZKWINTERVAL);//bad message string; ";
      nErrCount++;
   }//endif

   oss >> dblTime1;
   oss.sync();
   if(dblTime1 == 0){
      msg += "CSCTracer::TimeStart(KSZTRACER2.c_str(), KSZKWINTERVAL);//bad timer value; ";
      nErrCount++;
   }//endif


//   CSCTracer::TimeEnd(KSZTRACER2.c_str(), KSZKWINTERVAL, false);
   dblTime1= CSCTracer::TimeEnd(KSZTRACER2.c_str(), KSZKWINTERVAL, false);
   if(dblTime1 == 0){
      msg += "CSCTracer::TimeEnd(KSZTRACER2.c_str(), KSZKWINTERVAL, false);//did not start; ";
      nErrCount++;
   }//endif

   sprintf(cChkBuffer, "%s:", KSZTRACER2.c_str());
   dblTime1= 0;
//   memset(cBuffer, NULL, KSTRSTREAMSIZE);
   memset(cBuffer, 0, KSTRSTREAMSIZE);
   oss >> skipws >> cBuffer;
   oss >> dblTime1;
   if(strcmp( cBuffer, cChkBuffer )){
      msg += "CSCTracer::TimeEnd(KSZTRACER2.c_str(), KSZKWINTERVAL, false);//bad Timer string; ";
      nErrCount++;
   }//endif

   if(dblTime1 == 0){
      msg += "CSCTracer::TimeEnd(KSZTRACER2.c_str(), KSZKWINTERVAL, false);//bad timer value; ";
      nErrCount++;
   }//endif


   //section pass/fail message
   if (nErrCount == nECLast){
      EXELOG << "Pass" << endl;
   }else{
      EXELOG << "Fail" << endl 
         << "\t" << msg << endl;
      msg.clear();
      nECLast = nErrCount;
   }//endif


   //
   //** TimeStart/End ** //
   //* ordinal timers * //
   //* TimeStart w/ no messages: * //
   //CSCTracer::TimeStart(unsigned int nTimer, const char *szMsg= NULL ) throw(std::range_error);
   CSCTracer::SetClockSel(CSCTracer::keClkSel_TSC);
   EXELOG << "TimeStart/End: " << flush;
   EXELOG << "ordinal timers(TSC): " << endl;
   EXELOG << "\tTimeStart w/ no messages: " << flush;

   nOutPos1 = oss.tellp();
   for(k=0; k < CSCTracer::kOrdSize; k++){
      sprintf(cChkBuffer, "CSCTracer::TimeStart(%i);// has message; ", k);
      CSCTracer::TimeStart(k);
      nOutPos2= oss.tellp();
      if(nOutPos1 != nOutPos2){
         msg += cChkBuffer;
         nErrCount++;
         break;
      }//endif
   }//endloop

   //catch range exception
   try{
      CSCTracer::TimeStart(CSCTracer::kOrdSize);
      msg += "CSCTracer::TimeStart(CSCTracer::kOrdSize);//no exception thrown; ";
      nErrCount++;
   }catch(std::exception &e){
      DATALOG << "Caught: " << e.what( ) << endl;
      DATALOG << "Type: " << typeid( e ).name( ) << endl;
      if( typeid(e) != typeid(std::range_error) ){
         msg += e.what( );
         msg += typeid( e ).name( );
         nErrCount++;
      }//endif
   }//end try


   //section pass/fail message
   if (nErrCount == nECLast){
      EXELOG << "Pass" << endl;
   }else{
      EXELOG << "Fail" << endl 
         << "\t" << msg << endl;
      msg.clear();
      nECLast = nErrCount;
   }//endif


   //
   //* TimeStart w/ messages: * //
   //CSCTracer::TimeStart(unsigned int nTimer, const char *szMsg= NULL ) throw(std::range_error);
   //CSCTracer::TimeStartOrd(unsigned int nTimer, const char *szMsg= NULL ) {TimeStart(nTimer, szMsg);}
   EXELOG << "\tTimeStart w/ messages: " << flush;

   for(k=0; k < CSCTracer::kOrdSize; k++){
      sprintf(cChkBuffer, "CSCTracer::TimeStart(%i, %s);// has bad message; ", k, KSZKWINTERVAL);
      nOutPos1 = oss.tellp();
      CSCTracer::TimeStart(k, KSZKWINTERVAL);
      nOutPos2= oss.tellp();
      if(nOutPos1 == nOutPos2){
         msg += cChkBuffer;
         nErrCount++;
         break;
      }//endif
   }//endloop

   for(k=0; k < CSCTracer::kOrdSize; k++){
      sprintf(cChkBuffer, "CSCTracer::TimeStartOrd(%i, %s);// has bad message; ", k, KSZKWINTERVAL);
      nOutPos1 = oss.tellp();
      CSCTracer::TimeStartOrd(k, KSZKWINTERVAL);
      nOutPos2= oss.tellp();
      if(nOutPos1 == nOutPos2){
         msg += cChkBuffer;
         nErrCount++;
         break;
      }//endif
   }//endloop


   //section pass/fail message
   if (nErrCount == nECLast){
      EXELOG << "Pass" << endl;
   }else{
      EXELOG << "Fail" << endl 
         << "\t" << msg << endl;
      msg.clear();
      nECLast = nErrCount;
   }//endif

   //
   //* TimeEnd w/out messages: * //
   //static double TimeEnd(unsigned int nOrd, const char *szMsg= NULL, utTime *pTB= NULL) throw(std::range_error);
   //static double TimeEnd(unsigned int nOrd, bool bVerbose );
   //static double TimeEndOrd(unsigned int nTimer, const char *szMsg= NULL ) {TimeEnd(nTimer, szMsg);}
   EXELOG << "\tTimeEnd w/out messages: " << flush;

   //align stream get position
   nOutPos1 = oss.tellp();
   oss.seekg(nOutPos1, ios_base::beg);
   char *pASafeOffsetInChkBuffer= cChkBuffer + (KSTRSTREAMSIZE/2);

   //static double TimeEnd(unsigned int nOrd, const char *szMsg= NULL, utTime *pTB= NULL) throw(std::range_error);
   for(k=0; k < CSCTracer::kOrdSize; k++){
      sprintf(cChkBuffer, "CSCTracer::TimeEnd(%i);// ", k);
      nOutPos1 = oss.tellp();
      dblTime1= CSCTracer::TimeEnd(k);
      nOutPos2= oss.tellp();
      if(nOutPos1 == nOutPos2){
         msg += cChkBuffer;
         msg += " has no data; ";
         nErrCount++;
         break;
      }//endif

      if(dblTime1 == 0){
         msg += cChkBuffer;
         msg += "did not start; ";
         nErrCount++;
      }//endif

      sprintf(pASafeOffsetInChkBuffer, "%i:", k);
      oss >> skipws >> cBuffer;
      oss >> dblTime1;
      if(strcmp( cBuffer, pASafeOffsetInChkBuffer )){
         msg += cChkBuffer;
         msg += "bad Timer string; ";
         nErrCount++;
      }//endif

      if(dblTime1 == 0){
         msg += cChkBuffer;
         msg += "bad timer value; ";
         nErrCount++;
      }//endif

   }//endloop

   //catch range exception
   try{
      CSCTracer::TimeEnd(CSCTracer::kOrdSize);
      msg += "CSCTracer::TimeEnd(CSCTracer::kOrdSize);//no exception thrown; ";
      nErrCount++;
   }catch(std::exception &e){
      DATALOG << "Caught: " << e.what( ) << endl;
      DATALOG << "Type: " << typeid( e ).name( ) << endl;
      if( typeid(e) != typeid(std::range_error) ){
         msg += e.what( );
         msg += typeid( e ).name( );
         nErrCount++;
      }//endif
   }//end try

   //static double TimeEnd(unsigned int nOrd, bool bVerbose );
   for(k=0; k < CSCTracer::kOrdSize; k++){
      sprintf(cChkBuffer, "CSCTracer::TimeEnd(%i, false);// ", k);
      nOutPos1 = oss.tellp();
      dblTime1= CSCTracer::TimeEnd(k, false);
      nOutPos2= oss.tellp();
      if(nOutPos1 == nOutPos2){
         msg += cChkBuffer;
         msg += "has no data; ";
         nErrCount++;
         break;
      }//endif

   }//endloop

   //static void TimeEndOrd(unsigned int nTimer, const char *szMsg= NULL ) {TimeEnd(nTimer, szMsg);}
   for(k=0; k < CSCTracer::kOrdSize; k++){
      sprintf(cChkBuffer, "CSCTracer::TimeEndOrd(%i);// ", k);
      nOutPos1 = oss.tellp();
      dblTime1= CSCTracer::TimeEndOrd(k);
      nOutPos2= oss.tellp();
      if(nOutPos1 == nOutPos2){
         msg += cChkBuffer;
         msg += "has no data; ";
         nErrCount++;
         break;
      }//endif

   }//endloop

   //section pass/fail message
   if (nErrCount == nECLast){
      EXELOG << "Pass" << endl;
   }else{
      EXELOG << "Fail" << endl 
         << "\t" << msg << endl;
      msg.clear();
      nECLast = nErrCount;
   }//endif

   //
   //* TimeEnd with messages: * //
   //static double TimeEnd(unsigned int nOrd, const char *szMsg= NULL, utTime *pTB= NULL) throw(std::range_error);
   //static double TimeEnd(unsigned int nOrd, bool bVerbose );
   //static double TimeEndOrd(unsigned int nTimer, const char *szMsg= NULL ) {TimeEnd(nTimer, szMsg);}
   //since we've already looped through all timers...we need only verify output here on one for each overload
   EXELOG << "\tTimeEnd with messages: " << flush;

   //align stream get position
   nOutPos1 = oss.tellp();
   oss.seekg(nOutPos1, ios_base::beg);

   //static double TimeEnd(unsigned int nOrd, const char *szMsg= NULL, utTime *pTB= NULL) throw(std::range_error);
   nOutPos1 = oss.tellp();
   CSCTracer::TimeEnd((unsigned int)0, KSZKWINTERVAL);
   nOutPos2= oss.tellp();
   if(nOutPos1 == nOutPos2){
      msg += "CSCTracer::TimeEnd(0, KSZKWINTERVAL);//has no data; ";
      nErrCount++;
   }//endif

   oss >> skipws >> cBuffer;
   oss.sync();
   sprintf(cChkBuffer, "%i:", (unsigned int)0);
   if(strcmp( cBuffer, cChkBuffer )){
      msg += "CSCTracer::TimeEnd(0, KSZKWINTERVAL);//bad timer name; ";
      nErrCount++;
   }//endif

   oss >> skipws >> cBuffer;
   oss.sync();
   if(strcmp( cBuffer, KSZKWINTERVAL )){
      msg += "CSCTracer::TimeEnd(0, KSZKWINTERVAL);//bad message string; ";
      nErrCount++;
   }//endif

   oss >> dblTime1;
   oss.sync();
   if(dblTime1 == 0){
      msg += "CSCTracer::TimeEnd(0, KSZKWINTERVAL);//bad timer value; ";
      nErrCount++;
   }//endif

   //static double TimeEndOrd(unsigned int nTimer, const char *szMsg= NULL ) {TimeEnd(nTimer, szMsg);}
   k = CSCTracer::kOrdSize/2; // mid range
   nOutPos1 = oss.tellp();
   CSCTracer::TimeEndOrd(k, KSZKWINTERVAL);
   nOutPos2= oss.tellp();
   if(nOutPos1 == nOutPos2){
      msg += "CSCTracer::TimeEndOrd(k, KSZKWINTERVAL);//has no data; ";
      nErrCount++;
   }//endif

   oss >> skipws >> cBuffer;
   oss.sync();
   sprintf(cChkBuffer, "%i:", k);
   if(strcmp( cBuffer, cChkBuffer )){
      msg += "CSCTracer::TimeEndOrd(k, KSZKWINTERVAL);//bad timer name; ";
      nErrCount++;
   }//endif

   oss >> skipws >> cBuffer;
   oss.sync();
   if(strcmp( cBuffer, KSZKWINTERVAL )){
      msg += "CSCTracer::TimeEndOrd(k, KSZKWINTERVAL);//bad message string; ";
      nErrCount++;
   }//endif

   oss >> dblTime1;
   oss.sync();
   if(dblTime1 == 0){
      msg += "CSCTracer::TimeEndOrd(k, KSZKWINTERVAL);//bad timer value; ";
      nErrCount++;
   }//endif


   //static double TimeEnd(unsigned int nOrd, bool bVerbose );
   k = (CSCTracer::kOrdSize ? CSCTracer::kOrdSize-1:CSCTracer::kOrdSize); // end of range
   nOutPos1 = oss.tellp();
   CSCTracer::TimeEnd(k, true);
   nOutPos2= oss.tellp();
   if(nOutPos1 == nOutPos2){
      msg += "CSCTracer::TimeEnd(k, true);//has no data; ";
      nErrCount++;
   }//endif

   oss >> skipws >> cBuffer;
   oss.sync();
   sprintf(cChkBuffer, "%i:", k);
   if(strcmp( cBuffer, cChkBuffer )){
      msg += "CSCTracer::TimeEnd(k, true);//bad timer name; ";
      nErrCount++;
   }//endif


   sprintf(cChkBuffer, "array");
   oss >> skipws >> cBuffer;
   oss.sync();
   if(strcmp( cBuffer, cChkBuffer )){
      msg += "CSCTracer::TimeEnd(k, true);//bad message string; ";
      nErrCount++;
   }//endif
   sprintf(cChkBuffer, "member:");
   oss >> skipws >> cBuffer;
   oss.sync();
   if(strcmp( cBuffer, cChkBuffer )){
      msg += "CSCTracer::TimeEnd(k, true);//bad message string; ";
      nErrCount++;
   }//endif
   sprintf(cChkBuffer, "%i", k);
   oss >> skipws >> cBuffer;
   oss.sync();
   if(strcmp( cBuffer, cChkBuffer )){
      msg += "CSCTracer::TimeEnd(k, true);//bad message string; ";
      nErrCount++;
   }//endif

   oss >> dblTime1;
   oss.sync();
   if(dblTime1 == 0){
      msg += "CSCTracer::TimeEnd(k, true);//bad timer value; ";
      nErrCount++;
   }//endif

   //section pass/fail message
   if (nErrCount == nECLast){
      EXELOG << "Pass" << endl;
   }else{
      EXELOG << "Fail" << endl 
         << "\t" << msg << endl;
      msg.clear();
      nECLast = nErrCount;
   }//endif


   //* Trace and Function Timing * //
   EXELOG << "Trace and Function Timing: " << flush;
   CSCTracer::SetClockSel(CSCTracer::keClkSel_RTC);//switch to ftime

   CSCTracer::SetOStream(g_pfdData);
   f1();
   EXELOG << "..." << endl;


	//goodbye
   EXELOG << "\nExit Status= " << (nErrCount? "FAIL":"PASS") 
      << "; error count= " << nErrCount << endl;
   EXELOG << "\nend of file " << __FILE__ 
	    << "\nHave a nice day!" << char(01) << endl;   

    //Clean up
   CSCTracer::SetOStream(NULL);
   CSCTracer::Clear();
   g_fdLog.close();
   if (g_pfdData){
      g_pfdData->close();
      delete g_pfdData;
      g_pfdData= NULL;
   }//endif
   if (g_pfdExe){
      delete g_pfdExe;
      g_pfdExe= NULL;
   }//endif

   cout << (nErrCount? "FAIL":"PASS") << endl;

   return(nErrCount);
}

static void f1() {
    CSCTracer D("f1");
    f2();
}

static void f2() {
    CSCTracer D("f2",true);
    USLEEP(K_WAIT);
}

///////////////////////////////////////////////////////////////////////////////
//  ConfigureCommandOptions()
//
//  Description: 
//
//  Parameters:  opts - program options structure reference
// 
//
//  Returns:     
//
//  Comments:  
// 
//
///////////////////////////////////////////////////////////////////////////////
int ConfigureCommandOptions(int argc, char **argv, string &sDataLogFile)
{

// GNUC
//__BASE_FILE__ 
//This macro expands to the name of the main input file, in the form of a C string constant. This is the source file that was specified on the command line of the preprocessor or C compiler. 



#if defined(_WIN32)
   //declarations
   char cMaxDrive[_MAX_DRIVE];
   char cMaxDir[_MAX_DIR];
   char cMaxFName[_MAX_FNAME];
   char cMaxExt[_MAX_EXT];
   char cDataLogFile[_MAX_PATH]= {NULL};
   char cExeLogFile[_MAX_PATH]= {NULL};

   //split file name into path components
   _splitpath( __FILE__, cMaxDrive, cMaxDir, cMaxFName, cMaxExt );

   //make file names
   _makepath(cDataLogFile,NULL,NULL,cMaxFName,"dat");
   _makepath(cExeLogFile,NULL,NULL,cMaxFName,"log");
#else
   char cDataLogFile[]= "UT_CSCTracer.dat";
   char cExeLogFile[]= "UT_CSCTracer.log";
//   cout << "\n __BASE_FILE__= " << __BASE_FILE__ << endl;
#endif


   //Open execution log file
   g_fdLog.open(cExeLogFile);
   if(g_fdLog.fail()){
      cout << "unable to open Execution Log file(" << cExeLogFile << ")" << endl;
      assert(0);
   }//endif

   //create global teebuffer
   g_tbuffer.Create(g_fdLog.rdbuf(), cout.rdbuf());

   //allocate execution log stream
   g_pfdExe= new ostream(&g_tbuffer);
   assert(g_pfdExe);

   //Open Execution Log file
   g_pfdData= new ofstream(cDataLogFile);
   assert(g_pfdData);

   if(g_pfdData->fail()){
      cout << "unable to open Data Log file(" << cDataLogFile << ")" << endl;
      assert(0);
   }//endif

   //assign datalog file name
   sDataLogFile = cDataLogFile;

   return( 1 );
}//end Function


void myExit( void ){
   CSCTracer::Clear();
   return;
}



