/*************************************************************************\
*
*
*
*
*
\*************************************************************************/

#include "RFMacrosFunctions.h"
#include "utl_PinML.h"

using namespace UTL;
using namespace std;
using namespace DCV;

//-------------------------
// For Logging and Tracing
//-------------------------
namespace RFMacros
{

   bool traceOn = true;
   int traceFileLineNum = 0;
   int traceFileSuffix = 0;
   string traceFilePath;
   ofstream* diagTraceStream;

   bool logOn = true;
   int logFileLineNum = 0;
   int logFileSuffix = 0;
   string logFilePath;
   ofstream* diagLogStream;

   int plotNum = 0;

   // Function create trace/log directory and file
   //--------------------------------------------------------------------------------------------------------
   void CreateTraceLogFilePath(const string &filepath)
   {
      if(filepath.front() == '/' && filepath.find("/") != string::npos) {
         size_t found = filepath.find_last_of("/");
         string directory = filepath.substr(0, found);
         if(access(directory.c_str(), R_OK | W_OK | X_OK) == -1) {
            if(mkdir(directory.c_str(), 0777) == 0) chmod(directory.c_str(), 0777);
         }
         else remove(filepath.c_str());
      }   
   }
   
   // Function update file pointer when file line number reaches limit
   //--------------------------------------------------------------------------------------------------------
   void UpdateFilePointer(ofstream* &filePointer, int &lineNum, string &filepath, int &suffix, bool &on)
   {
      if( lineNum >= TRACE_LOG_FILE_MAX_LINE_NUM ) {
         if( filePointer != NULL ) delete filePointer;
         UpdateTraceLogFileName(filepath, suffix); // get the updated file name
         remove(filepath.c_str()); // remove file if exists
         filePointer = new ofstream(filepath, ofstream::out | ofstream::app); 
         if( filePointer == NULL ) on = false; 
         lineNum = 0; // reset the log file line counter
      }
   }

   // Function update trace file line number counter
   //--------------------------------------------------------------------------------------------------------
   void UpdateTraceFileLineCounter()
   {
      ++traceFileLineNum;
      /*
      This component can't be calling a plugin.
      The RFS library is a plugin (librfsupport.so).
      This code needs to be refactored.
      - Todor
      if( RFS::GetTraceFileLineCounter() != 0 ) {
         traceFileLineNum += RFS::GetTraceFileLineCounter(); 
         RFS::ResetTraceFileLineCounter();
      }
      */
   }

   // Function update trace/log file name when trace/log file line reach limitation
   //--------------------------------------------------------------------------------------------------------
   void UpdateTraceLogFileName(string &name, int &suffix)
   {
      if( name.find(".txt") != string::npos) {
         int tmpSuffix = suffix;
         name = name.substr(0, name.size()-4);
         while( tmpSuffix > 0) {
            name = name.substr(0, name.size()-1);
            tmpSuffix = tmpSuffix / 10;
         }
         ++suffix;     
         name += to_string(suffix); 
         name += ".txt";
      }
   }

   // Function update diagTraceStream in DIAG_TRACE_STREAM macro
   //--------------------------------------------------------------------------------------------------------
   void DiagTraceStreamUpdate()
   {
      if( traceOn) {
         /*
         This component can't be calling a plugin.
         The RFS library is a plugin (librfsupport.so).
         This code needs to be refactored.
         - Todor
         UPDATE_TRACE_FILE_POINTER;
         */
         UpdateTraceFileLineCounter();
      }
   }
   
   // Function add task name to file name due to input task enum index
   //--------------------------------------------------------------------------------------------------------
   void TraceLogFileName(const int &index, string &filename)
   {
      switch( index )
      {
         case 0: 
            filename += "Cal";
            break;
         case 1: 
            filename += "Check";
            break;
         case 2: 
            filename += "Verify";
            break;
         default:
            break;
      }
   }

   // Function format message
   //--------------------------------------------------------------------------------------------------------
   string TraceLogFormatted(const char* format, ...)
   {
      // format message
      va_list args;
      va_start(args, format);
      char str[1000];
      vsprintf(str, format, args);
      va_end(args);
      
      return string(str);
   }
   
   // Function send data log info to dataviewer and save plot if task fail
   //--------------------------------------------------------------------------------------------------------
   void DataLogAndSaveFile(bool taskPassed, int testINumber, const PinM &pinm, double value, double expected, double loLimit, double hiLimit, DLOG_SCALE_ENUM displayScaling, DLOG_UNIT_ENUM baseUnit, const char* comment, int numDigits, STDF_RATIO_ENUM stdfRatio)
   {
      IF_TESTER 
      {
         StringS s = StringS(comment);
         IntS testID = testINumber;

         ReadTimeAndFreqDomainAndWrite(!taskPassed, pinm, testID, s);
      }
   }

   // Function return true if input is character array
   //--------------------------------------------------------------------------------------------------------
   bool DiagTraceInputType(const string &type)
   {
      if (type.empty()) return false;
      if (type.front() == 'A' && type.back() == 'c') return true;
      else return false;
   }

   // Function get chan number from pin for data log digitizer
   //--------------------------------------------------------------------------------------------------------
   int LogGetChanFromPinM( const PinM &pinm )
   {
       int chan = 0;

       // determine channel
       const utl_IPinML &ipins = UTL_GetInternalPinML( pinm );
       utl_IPinMLIter ipinsIter = ipins.Begin();
       if( !ipinsIter.End() )
       {
           chan = (*ipinsIter).GetBoardChannel();
       }
       
       return( chan );
   }

   // function read time and freq domain and write to files when task fails
   //--------------------------------------------------------------------------------------------------------------------
   void ReadTimeAndFreqDomainAndWrite( bool enable, const PinML& msrPorts, IntS& testID, StringS& conditionsString )
   {

       if( enable==true && plotNum < MAX_FILE_SAVE_NUM)
       {                          
           // measure time domain
           UnsignedS numPorts = msrPorts.GetNumPins();
           FloatM2D time_domain; 
           RF.ReadTimeDomain (msrPorts, RF_DATA_RAW, time_domain, UTL_VOID);

           FloatS2D plot_time_domain(2, time_domain.GetSize(), 0.0);
           for( int i = 0; i < time_domain.GetSize(); i++)
           {
               plot_time_domain[0][i] = i;
           }
           plot_time_domain[1] =  time_domain[SITE_1][0];

           // write time domain file
           PinM msrPort1 = msrPorts[0];
           IntS Port1Num=IntS(LogGetChanFromPinM(msrPort1));

           // replace ' ', '(', ')' characters in conditionsString and generate plot file title
           string title_s = std::string(conditionsString);
           replace(title_s.begin(), title_s.end(), ' ', '_');
           replace(title_s.begin(), title_s.end(), ')', '_');
           replace(title_s.begin(), title_s.end(), '(', '_');
           const char* title_c = title_s.c_str();

           // set plot titles
           StringS1D titles(2);
           titles[0] = "index";
           titles[1] = "time domain";

           WriteSVArray(plot_time_domain, titles, StringS(LOG_TRACE_DIR) + "TimeDomain_TID" + testID.GetText() + "_P" +  Port1Num.GetText() + "_" + title_c + "_" + getenv("LTX_TESTER")  + ".txt");
           plotNum++;
           
           if(numPorts>1) // if there are multiple ports there will only be two
           { 
               PinM msrPort2 = msrPorts[1];
               IntS Port2Num=IntS(LogGetChanFromPinM(msrPort2));

               plot_time_domain[1] =  time_domain[SITE_1][1];

               WriteSVArray(plot_time_domain, titles, StringS(LOG_TRACE_DIR) + "TimeDomain_TID" + testID.GetText() + "_P" +  Port2Num.GetText() + "_" + title_c + "_" + getenv("LTX_TESTER")  + ".txt");
               plotNum++;
           }

           // measure frequency domain
           FloatM2D frequency_domain;
           RF.ReadFrequencyDomain (msrPorts, RF_LOG_DBM, RF_DATA_RAW, frequency_domain, UTL_VOID);

           FloatS2D plot_freq_domain(2, frequency_domain.GetSize(), 0.0);
           for( int i = 0; i < frequency_domain.GetSize(); i++)
           {
               plot_freq_domain[0][i] = i;
           }
           plot_freq_domain[1] =  frequency_domain[SITE_1][0];

           titles[1] = "frequency domain";
       
           // write frequency domain file
           WriteSVArray(plot_freq_domain, titles, StringS(LOG_TRACE_DIR) + "FreqDomain_TID" + testID.GetText() + "_P" +  Port1Num.GetText() + "_" + title_c + "_" + getenv("LTX_TESTER")  + ".txt");
           plotNum++;
           
           if(numPorts>1) // if there are multiple ports there will only be two
           { 
               PinM msrPort2 = msrPorts[1];
               IntS Port2Num=IntS(LogGetChanFromPinM(msrPort2));

               plot_freq_domain[1] =  frequency_domain[SITE_1][1];

               WriteSVArray(plot_freq_domain, titles, StringS(LOG_TRACE_DIR) + "FreqDomain_TID" + testID.GetText() + "_P" +  Port2Num.GetText() + "_" + title_c + "_" + getenv("LTX_TESTER")  + ".txt");
               plotNum++;
           }
       }
       return;
   } // end ReadTimeAndFreqDomainAndWrite()

}