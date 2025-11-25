#include <iostream>
#include <iomanip>
#include <fstream>

#include <vector>
#include <list>
#include <sstream>
#include <map>
#include <algorithm>
#include <math.h>
#include <boost/filesystem.hpp>
#include <boost/utility/string_view.hpp>
#include <STDFv4Reader.h>
#include <boost/algorithm/string/predicate.hpp>

using namespace std;
namespace stdf = LTXC::STDFv4;

namespace{
  float GUARD_BAND= 1.0;
  bool LimitDlog(false);
  int maxLogPerSlotToDlog(0);
  bool isSkipTestID(false);
  bool isSkipTestName(false);
}

struct DCV_data
{
  unsigned long test_num;
  int site_num;
  int pin_num;
  string test_txt;
  float lo_limit;
  float hi_limit;
  float result;

  void print()
  {
    cout      << "   " 
	      << " ID " << setw(10) << test_num
	      << " | S " << setw(2) << site_num
	      << " | P " << setw(3) << pin_num
	      << " | LL " << setw(14) << lo_limit
	      << " | MS " << setw(14) << result
	      << " | HL " << setw(14) << hi_limit
	      << " | " << test_txt.c_str()
	      << endl;

  }

  void printTitle()
  {
    cout     << "   " 
	     << " ID " << setw(14) 
	     << " | S " << setw(6) 
	     << " | P " << setw(6) 
	     << " | LL " << setw(16) 
	     << " | LLG " << setw(16) 
	     << " | MS " << setw(16) 
	     << " | HLG " << setw(16) 
	     << " | HL " << setw(16) 
	     << " | Test Name"
	     << endl;

  }


  void print(float lowLimitGuard, float highLimitGuard, bool isPass )
  {
    string strPassFail =  (isPass)?   "   " :  "-F-";

    cout      << strPassFail
	      << setw(12) << test_num
	      << setw(6) << site_num
	      << setw(6) << pin_num
	      << setw(14) << lo_limit
	      << setw(14) << lowLimitGuard
	      << setw(14) << result
	      << setw(14) << highLimitGuard
	      << setw(16) << hi_limit
	      <<"       "<< test_txt.c_str()
	      << endl;

  }
};

bool checkSkipTestID( unsigned long testId,  vector<unsigned long> &testIDsToSkip)
{
  vector<unsigned long>::iterator b = testIDsToSkip.begin(), e = testIDsToSkip.end();
 while( b != e )
    {
      //std::cout<<" (*b) = "<<(*b) <<std::endl;
      if ((*b) == testId)
	 return true;
      ++b;
    }
 return false;
}

bool checkSkipTestName( string testName,  vector<string> &testNamesToSkip)
{
  vector<string>::iterator b = testNamesToSkip.begin(), e = testNamesToSkip.end();
 while( b != e )
    {
      //std::cout<<" (*b) = "<<(*b) <<std::endl;
      if ((*b).length() > 4) // make it more than 4 char
	if (testName.find(*b) != std::string::npos)
	  return true;
      ++b;
    }
 return false;
}

#if 0
bool checkSlot( int  slot,  vector<int> &slotVec)
{
  vector<int>::iterator b = slotVec.begin(), e = slotVec.end();
 while( b != e )
    {
      std::cout<<" (*b) = "<<(*b) <<std::endl;
      if ((*b) == slot)
	 return true;
      ++b;
    }
 return false;
}
#endif

// There are 2 ways to calculate the guardband:
// 1) Lo_LimitGuard = orig_Lo_limit + (abs(orig_Lo_Limit) * (1-Guard)))
// 2) Lo_LimitGuard = origlimit + (abs(orig_Hi_Limit - orig_Lo_Limit) * (1-Guard))
// The SW will pick the number that is closer to the original limits.
// Similar concept for the High limits.

void CheckGuard( vector<DCV_data> &tests, vector<unsigned long> &testIDsToSkip, vector<string> &testNamesToSkip)
{
  cout << "Number of tests read: " << tests.size() << endl;
  
  vector<DCV_data>::iterator b = tests.begin(), e = tests.end();
  bool printOnce (true);
  float diffHiLo (0.0);
  float lowLimitGuard (0.0);
  float highLimitGuard (0.0);
  std::map<int, int>  printCntrMap;
  vector <int> siteNumVec; // slot. To keep track of printCntr per slot.

  while( b != e )
    {
      bool isPass(true);  

      isPass &= ((*b).result <= (*b).hi_limit);
      isPass &= ((*b).result >= (*b).lo_limit);
     
      diffHiLo = ((*b).hi_limit - (*b).lo_limit)/2;
      lowLimitGuard = (*b).lo_limit + (fabs(diffHiLo) * (1-GUARD_BAND)) ;
      highLimitGuard = (*b).hi_limit - (fabs(diffHiLo) * (1-GUARD_BAND));

      if (lowLimitGuard > ((*b).lo_limit + (fabs((*b).lo_limit) * (1-GUARD_BAND))) )
	lowLimitGuard = ((*b).lo_limit + (fabs((*b).lo_limit) * (1-GUARD_BAND)));
      
      if (highLimitGuard < ((*b).hi_limit - (fabs( (*b).hi_limit) * (1-GUARD_BAND))) )
	highLimitGuard= ((*b).hi_limit - (fabs( (*b).hi_limit) * (1-GUARD_BAND)));
      
      if ( (*b).result <lowLimitGuard   ||
	   ((*b).result > highLimitGuard ) )
	{		
	  if (isSkipTestID)
	    if (checkSkipTestID((*b).test_num,testIDsToSkip)){
	      ++b;
	      continue;
	    }
						  
	  if (isSkipTestName)
	    if (checkSkipTestName((*b).test_txt, testNamesToSkip)){
	      ++b;
	      continue;
	    }

	  if (printOnce) 
	    (*b).printTitle();
	  printOnce=false;

	  if(printCntrMap.find((*b).site_num) == printCntrMap.end())// initialize once
	    printCntrMap[(*b).site_num] = 0;

	  if(LimitDlog) // Don't print beyond the max log per file if the env is set.
	    {


	      if (maxLogPerSlotToDlog <= printCntrMap[(*b).site_num]){
		++printCntrMap[(*b).site_num];
		++b;
#if 0
      if (!checkSlot( (*b).site_num,  siteNumVec) ){ // reset the princntr if the slot changes. 
	siteNumVec.push_back( (*b).site_num );
	printCntr=0;
      }

#endif
		continue;

	      }
	    }
	  (*b).print(lowLimitGuard, highLimitGuard, isPass);
	  ++printCntrMap[(*b).site_num];
	}
      //(*b).print();
      ++b;
    }

 
  cout << endl << endl;
}

void  readTestIDsToSkip( vector<unsigned long> &testIDsToSkip)
{
  const char *TestIDs_ToSkipFile = getenv("STDFCheckerGuard_FILE_TestIDsToSkip");   
  if (TestIDs_ToSkipFile){
       std::cout << " env STDFCheckerGuard_FILE_TestIDsToSkip is set to: " <<  TestIDs_ToSkipFile << std::endl; 
    std::ifstream TestIDsToSkipFile(TestIDs_ToSkipFile);
    if (!TestIDsToSkipFile){
       std::cout << "Could not find/open " << TestIDs_ToSkipFile  << std::endl; 
       return;
    }

    std::string line;
    std::string temp;
    // bool doItOnce(true);
    while(getline(TestIDsToSkipFile, line)) {
        std::stringstream tempStream(line);
        getline(tempStream, temp);
        unsigned testID = stod(temp);
	/*
	if (doItOnce)
	  std::cout << " Skipping testID= " << testID ; 
	else
	  std::cout << ", " << testID;
	  doItOnce = false; 
	*/

       testIDsToSkip.push_back( testID );
    }
    isSkipTestID=true;
  }
   std::cout<< "." << std::endl; 

}

void  readTestNamesToSkip( vector<string> &testNamesToSkip)
{
  const char *TestNames_ToSkipFile = getenv("STDFCheckerGuard_FILE_TestNamesToSkip");   
  if (TestNames_ToSkipFile){
       std::cout << " env STDFCheckerGuard_FILE_TestNamesToSkip is set to: " <<  TestNames_ToSkipFile << std::endl; 
    std::ifstream TestNamesToSkipFile(TestNames_ToSkipFile);
    if (!TestNamesToSkipFile){
       std::cout << "Could not find/open " << TestNames_ToSkipFile  << std::endl; 
       return;
    }

    std::string line;
    std::string temp;
    //  bool doItOnce(true);
    while(getline(TestNamesToSkipFile, line)) {
        std::stringstream tempStream(line);
        getline(tempStream, temp);
	// unsigned testName = stod(temp);
	/*
	if (doItOnce)
	  std::cout << " Skipping testNames= '" << temp<< "'" ;
	else
	  std::cout << ", '" << temp<< "'" ;
	doItOnce = false;
	*/
       testNamesToSkip.push_back( temp );
    }
    isSkipTestName=true;
  }
   std::cout<< "." << std::endl; 

}

bool  readSTDF( string fileName, vector<DCV_data> &tests)
{
  try
    {
       stdf::Reader reader(fileName);

      while ( !reader.eof() )
        {
	  auto rec = reader.NextRecord();

	  switch(rec->Type())
            {
	    case stdf::Record::PIR:
	      {
		auto valPIR = rec->Get<stdf::PIR_struct>();
		// std::cout <<" PIR Rec"<<endl;
	      }
	      break;
	    case stdf::Record::MPR:
	      {
		auto val = rec->Get<stdf::MPR_struct>();
		// std::cout <<" MPR Rec Hi="<< val.HI_LIMIT << '\n';
		for(int i=0; i<val.RTN_ICNT; i++)
		  {
		    DCV_data test;
		    test.test_num = val.TEST_NUM;
		    test.site_num = val.SITE_NUM;
		    test.pin_num = val.RTN_INDX[i];
		    test.test_txt = val.TEST_TXT;
		    test.lo_limit = val.LO_LIMIT;
		    test.hi_limit = val.HI_LIMIT;
		    test.result = val.RTN_RSLT[i];
		    //	test.print();
		    tests.push_back( test );
		  }

	      }
	      break;
	    default:
	      {
		
	      }
	      
            }
        }
    }
  catch(std::exception & ex) {
    std::cout << ex.what() << "\n";
    return false;
  }
  return true;

}

void printHelp()
{
  cout << endl;
  cout << "Version: 0.93" << endl;
  cout << endl;
  cout << "Run STDFCheckerGuard from the command line. Takes 2 parameters (the first one is mandatory):"  << endl;
  cout << "   1. the STDF file name (.std or .std_open) or the full directory path name where all the (.std or .std_open) files are." << endl;
  cout << "   2. GuardBand value (default is 1.0)" << endl;
  cout << "Here is an example to examin one file with guardband of 90%:" << endl;
  cout << "   >STDFCheckerGuard /user/dcv_char/ca-sqa-dmdx1-d4/20230714_U1909-SQA20230712/vis16_cal_Slot11_SN1038016_2023-07-17_10.51.32.std 0.9" << endl;
  cout << "or examining a directory full of .std files  with guardband of 90%:" << endl;
  cout << "   >STDFCheckerGuard /opt/ltx_nic/checker_dlog/ 0.9" << endl;
  cout << endl;
  cout << "The STDFCheckerGuard will look at all the records and if there is any measurement that is outside of the new guardBand limit, it will display it. " << endl;
  cout << "The display will show the testID, Slot, Pin, Original Limits(LL/HL), Limits GuardBanded(LLG/HLG), Measurement(MS) and TestName . " << endl;
  cout << "The display will also show '-F-' at the begining of the log if it fails the Original limits. Here is an example:" << endl;
  cout << "      ID           | S   | P     | LL         | LLG       | MS            | HLG            | HL          | Test Name" << endl;
  cout << "      17000492    46   110          -1.8         -1.62       6.08627         6.085             6.5       GX1 Calibration/PreDrive High Cal (HV)/Measurement of seg 61:point 1" << endl;
  cout << "-F-     207001    18    46          0.42         0.428  -0.000317788         0.572            0.58       PMVI Verify/Fullload test point load, chan 24-47/Current measurement" << endl;
  cout << endl;
  cout << "To skip test Names, set the following env var to point to a file that contains the list of testNames to skip:   " << endl;
  cout << "   >setenv STDFCheckerGuard_FILE_TestNamesToSkip /user/dcvtools/STDFCheckerGuard/TestNamesToSkip.txt" << endl;
  cout << "To skip test IDs, set the following env var to point to a file that contains the list of testId's to skip:   " << endl;
  cout << "   >setenv STDFCheckerGuard_FILE_TestIDsToSkip /user/dcvtools/STDFCheckerGuard/TestIDsToSkip.txt" << endl;
  cout << "To limit the number of datalogs to print per std file, set the following env var:   " << endl;
  cout << "   >setenv STDFCheckerGuard_MAX_LOG_PER_SLOT 20" << endl;
  cout << endl;

}

int main(int argc, char* argv[])
{
  
  if (argc > 1)
    {
      if (argc > 2)
	{
	  GUARD_BAND=atof( argv[2]);
	  cout << " GUARD_BAND = " <<GUARD_BAND<<endl;
	}
      
      std::ostringstream o;
      o<<  argv[1];
      std::string passingArgStr = o.str();

      LimitDlog=false;
      maxLogPerSlotToDlog=0;
      const char *maxLogPerSlotToDlog_Ch = getenv("STDFCheckerGuard_MAX_LOG_PER_SLOT");   
      if ( maxLogPerSlotToDlog_Ch){
	LimitDlog = true;
	maxLogPerSlotToDlog= atoi(maxLogPerSlotToDlog_Ch);
	cout << " maxLogPerSlotToDlog = "<<maxLogPerSlotToDlog<<endl;
      }
	
      cout<< " param1= "  << passingArgStr <<endl;
      if (! boost::filesystem::exists(passingArgStr) ){
	printHelp();
	return 0;
      }
      isSkipTestID=false;
      vector<unsigned long> testIDsToSkip;
      readTestIDsToSkip( testIDsToSkip); // get the testID's to skip from a text file if the env var is set.

      isSkipTestName=false;
      vector<string> testNamesToSkip;
      readTestNamesToSkip(testNamesToSkip ); // get the testNames's to skip from a text file if the env var is set.
      
      if (boost::algorithm::ends_with(passingArgStr, ".std") || boost::algorithm::ends_with(passingArgStr, ".std_open") )
	{
	  cout<< "\n loading one Stdf file = "  <<passingArgStr  <<endl;
	  vector<DCV_data> tests;
	  
	  bool RdPass = readSTDF( passingArgStr, tests);
	  if (RdPass)
	    CheckGuard( tests, testIDsToSkip, testNamesToSkip );
	}
      else
	{
    
	  cout<< " loading directory= "  << passingArgStr <<endl;
	  boost::filesystem::path dirpath { passingArgStr };
	  
	  std::vector<boost::filesystem::directory_entry> entries;
	  for( const auto& e : boost::filesystem::directory_iterator(dirpath) )
	    {
	      entries.push_back(e);
	    }
	  
	  int fileCount(1);
	  for (const auto& e : entries) 
	    {
	  
	      std::ostringstream oSt;
	      oSt<< passingArgStr <<"/"  << e.path().filename();
	      std::string strFile = oSt.str();
	      strFile.erase(remove(strFile.begin(), strFile.end(), '\"'), strFile.end()); //remove " from string
	  
	      if (boost::algorithm::ends_with(strFile, ".std")){
		vector<DCV_data> tests;
		std::cout << "\n loading Stdf File "<<fileCount<<": " <<  strFile<< endl;
		bool RdPass = readSTDF( strFile, tests);
		if (RdPass)
		  CheckGuard( tests, testIDsToSkip, testNamesToSkip);
	  
		++fileCount;
	      }//if (boost::alg
	    }//for (const auto& e
	}// else loading the directory
    }//if (argc > 1)
  else
    {
      printHelp();
    }
  return 1;
}
	  
	  
