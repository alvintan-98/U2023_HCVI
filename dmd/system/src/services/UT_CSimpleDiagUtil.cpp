//************************************************************************
//
//   Revision Information:
//
//   $Revision: 1 $
//   $Date: $
//   $Author: raimund $
//
//************************************************************************
//
//   $Workfile: CSimpleDiagUtil.cpp $
//
//------------------------------------------------------------------------
//
//   Copyright(c) Credence-SZ Systems GmbH, 2004
//
//   Version:       1.0
//
//   Date:          May, 07, 2004
//
//   Author:        Raimund Baltin
//
//   Description:   Utilities for simple diag or advanced unit test.
//
//
//
//************************************************************************
#include "UT_CSimpleDiagUtil.h"
#include <string>
#include <sstream>
#include <iostream>
#include <map>
#include <fstream>
#include <algorithm>
#include <CSCStreamHandler.h>
#include <CSCHP34401AMeter.h>
#include <CSC34410AMeter.h>
#include <CSCEnv.h>
#include <cstdio>
#include <cstdlib>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/poll.h>
#include <unistd.h>
#include <fcntl.h>
//#include <TstExecConst.h>
#include "UtilImpl.h"

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>


using namespace std;


UTEnvironment* UTEnvironment::m_instance = 0;
CSCOutputImpl *UTEnvironment::m_msg = CSCOutputImpl::getInstance();


UTEnvironment* UTEnvironment::init(const int argc, const char* argv[])
{
   if(m_instance == 0)
   {
      m_instance  = new UTEnvironment(argc, argv);
      CSCOutputHandler *streamHandler = new CSCStreamHandler;
      UTEnvironment::m_msg->addHandler(streamHandler);
      // m_instance->initDMDEnv();
   }
   return m_instance;
}
  
 

   // access to singleton object
UTEnvironment* UTEnvironment::env()
{
   return m_instance; 
}
 

UTEnvironment::~UTEnvironment()
{
   delete m_logFile;
   delete m_vm;
   delete m_plotter;
   
   if(m_usbVm)
      delete m_usbVm;
	  
	 m_instance = 0;
}



csc::UINT32 UTEnvironment::test()
{
   return m_testID;
}

int UTEnvironment::channel()
{
   return m_channel;
}

void UTEnvironment::setChannel(int channel)
{
	m_channel = channel; 
	m_channels.push_back(m_channel);
}

UTEnvironment::UTEnvironment(const int argc, const char* argv[])
  : m_testID(1), m_channel(0), m_logFile(0), m_break(0), m_vm(0),
    m_usbVm(0), m_plotter(0), m_module(-1), m_slot(-1),  m_display(0),
    m_gbh(1.0), m_gbl(1.0), m_repeat(None)
{
   m_testerMode = (CSCTesterMode::getInstance())->getTesterMode();
   std::string s;
   std::string id;
   std::string argTest("--test=");
   std::string argChannel("--channel=");
   std::string argCMask("--cmask=");
   std::string argBreak("--break=");
   std::string argModule("--module=");
   std::string argSlot("--slot=");
   std::string argDisplay("--display=");
   std::string argChannels("--channels=");
   std::string argGbl("--gbl=");
   std::string argGbh("--gbh=");
   std::string argRepeat("--repeat=");
   std::string argBVar("--bvar-");  // bool variable
   std::string argIVar("--ivar-");  // integer variable
   std::string argRVar("--rvar-");  // floating point variable
   std::string argLF50("--lf50"); // set line frequency to 50 Hz
   std::string argLF60("--lf60"); // set line frequency to 60 Hz
   try {
      m_logName = argv[0];

      for(int argNr = 1;argNr < argc;argNr++)
      {
          id = argv[argNr];
          if( id.find(argTest, 0) != std::string::npos )
          {
            id.erase(0, argTest.size());
	    	istringstream is(id);
            is >> m_testID;
          }
		  else if( id.find(argCMask, 0) != std::string::npos )
		  {
		  	id.erase(0, argCMask.size());
			
			m_channel = 0;
			
			for(std::string::iterator it = id.begin(); it != id.end(); ++it)
			{
				const char bValue = (*it) - '0';
				if(bValue > 1)
				{
					std::cerr << "UTEnvironment: Error, invalid binary Value (cmask)" << std::endl;
					break;
				}
				
				m_channel += m_channel;
				m_channel |= bValue;
				
			}
			
			std::cout << "UTEnvironment: Get mask 0x" << std::hex << static_cast<unsigned long>(m_channel) << " = " << std::dec << static_cast<unsigned long>(m_channel) << " = %" << id.c_str() << std::endl;
			std::cout << "UTEnvironment: Using signal " << m_channel << std::endl;
			m_channels.push_back(m_channel);

		  }
          else if( id.find(argChannel, 0) != std::string::npos )
          {
            id.erase(0, argChannel.size());
			   istringstream is(id);
    	      is >> m_channel;
    	      m_channels.push_back(m_channel);
          }
          else if( id.find(argBreak, 0) != std::string::npos )
          {
            id.erase(0, argBreak.size());
            istringstream is(id);
            is >> m_break;
          }
          else if( id.find(argModule, 0) != std::string::npos )
          {
            id.erase(0, argModule.size());
            istringstream is(id);
            is >> m_module;
          }
          else if( id.find(argSlot, 0) != std::string::npos )
          {
            id.erase(0, argSlot.size());
            istringstream is(id);
            is >> m_slot;
          }
          else if( id.find(argDisplay, 0) != std::string::npos )
          {
            id.erase(0, argDisplay.size());
            istringstream is(id);
            is >> m_display;
          }
          else if( id.find(argChannels, 0) != std::string::npos )
          {
            m_channels.clear();
            id.erase(0, argChannels.size());
            //cout << "Channels list=" << id << endl;
            if(id == "all") {
               m_channel = 0;
               m_channels.clear();
            } else {
               istringstream is;
               string::size_type pos = id.find(',');
               string::size_type startPos = 0;
               int chanVal;
               while(pos != string::npos) {
                  //cout << "pos=" << pos << "  startPos=" << startPos;
                  is.clear();
                  is.str(id.substr(startPos, pos-startPos));
                  //cout << "  substr=" << is.str() << endl;
                  is >> chanVal;
                  //cout << "  chanVal=" << chanVal << endl;
                  m_channels.push_back(chanVal);
                  startPos = pos+1;
                  pos = id.find(',', startPos);
               }
               is.str(id.substr(startPos));
               is >> chanVal;
               m_channels.push_back(chanVal);
               sort(m_channels.begin(), m_channels.end());
               if(m_channels.size()) {
                  m_channel = *(m_channels.begin());
               }
            }
          }
          else if( id.find(argGbl, 0) != std::string::npos )
          {
            id.erase(0, argGbl.size());
            istringstream is(id);
            int gb;
            is >> gb;
            m_gbl = (static_cast<double>(gb))/100.0;
          }
          else if( id.find(argGbh, 0) != std::string::npos )
          {
            id.erase(0, argGbh.size());
            istringstream is(id);
            int gb;
            is >> gb;
            m_gbh = (static_cast<double>(gb))/100.0;
          }
          else if( id.find(argRepeat, 0) != std::string::npos )
          {
             id.erase(0, argRepeat.size());
             istringstream is(id);
             string rep;
             is >> rep;
             m_repeat = All;
             if(rep == "none") {
                m_repeat = None;
             } else if(rep == "pass") {
                m_repeat = Pass;
             } else if(rep == "fail") {
                m_repeat = Fail;
             } else if(rep == "all") {
                m_repeat = All;
             }
          }
          else if( id.find(argBVar, 0) != std::string::npos )
          {
             id.erase(0, argBVar.size());
             unsigned int nameLen = id.find('=', 0);
             if(nameLen != std::string::npos)
             {
                string varName = id.substr(0, nameLen);
                id.erase(0, nameLen+1);
                bool val = false;
                if(id == "true")
                {
                   val = true;
                }
                boolVars[varName] = val;
                //cout << "Found bool var definition: name=" << varName << "  value=" << id << "  " << boolVars[varName] << endl;
             }
             else {
                cout << "Error while parsing " << argBVar << " parameter!" << endl;
             }
          }
          else if( id.find(argIVar, 0) != std::string::npos )
          {
             id.erase(0, argIVar.size());
             unsigned int nameLen = id.find('=', 0);
             if(nameLen != std::string::npos)
             {
                string varName = id.substr(0, nameLen);
                id.erase(0, nameLen+1);
                int val = 0;
                istringstream is(id);
                is >> val;
                intVars[varName] = val;
                cout << "Found integer var definition: name=" << varName << "  value=" << id << "  " << intVars[varName] << endl;
             }
             else {
                cout << "Error while parsing " << argIVar << " parameter!" << endl;
             }
          }
          else if( id.find(argRVar, 0) != std::string::npos )
          {
             id.erase(0, argRVar.size());
             unsigned int nameLen = id.find('=', 0);
             if(nameLen != std::string::npos)
             {
                string varName = id.substr(0, nameLen);
                id.erase(0, nameLen+1);
                double val = 0;
                istringstream is(id);
                is >> val;
                doubleVars[varName] = val;
                cout << "Found integer var definition: name=" << varName << "  value=" << id << "  " << doubleVars[varName] << endl;
             }
             else {
                cout << "Error while parsing " << argRVar << " parameter!" << endl;
             }
          }
          else if(id.find(argLF50, 0) != std::string::npos)
          {
             CSCEnv *e = CSCEnv::getInstance();
             e->setEnv(string("LineFreq"), string("50"));
          }
          else if(id.find(argLF60, 0) != std::string::npos)
          {
             CSCEnv *e = CSCEnv::getInstance();
             e->setEnv(string("LineFreq"), string("60"));
          }
      }
      ostringstream ln;
      ln << m_logName << "_" << m_testID << "_" << m_channel;
      m_logName = ln.str();
      m_logName += ".log";
      m_goldenName = m_logName;
      m_goldenName += ".golden";
      m_logFile = new std::ofstream(m_logName.c_str());
   }
   catch(...)
   {
      cout << "Error while reading parameter list!" << endl;
   }

   cout << "LOGNAME=" << m_logName << endl;
   cout << "GOLDNAME=" << m_goldenName << endl;
}


void UTEnvironment::cleanup()
{
   delete m_instance;
   m_instance = 0;
}


#if 0
void UTEnvironment::initDMDEnv()
{
    string dmdEnvFile;
    char *dmd = getenv("DMD");
    dmdEnvFile = dmd;
    dmdEnvFile += "/" + DMDENV_FILE;
    ifstream file(dmdEnvFile.c_str());
    if ( file.is_open() ) {
        CSCEnvLexer lexer(file);
        CSCEnvParser parser(lexer);
        try {
            lexer.initialize();
            parser.initialize();
            parser.compilationUnit();
            file.close();
        }
        catch (CSCErrorException &ex) {
            file.close();
            THROW_FORMAT(ex);
        }
        catch (exception &ex) {
            file.close();
            CSCErrorParseException e("Parse error");
            e.setFormattedMessage(e.getFormat(), dmdEnvFile.c_str(), lexer.getLine(),
            lexer.getColumn(), ex.what());
            THROW_FORMAT(e);
        }
    }
}

#endif

CSCHP34401AMeter* UTEnvironment::vm()
{
   if((m_vm == 0) && (m_testerMode == csc::keOnline)) {
      m_vm = new CSCHP34401AMeter();
      char strRst[100] = "Unable to read Voltmeter ID!";
      int imax = 100;
      m_vm->getMeterID(strRst,imax);
      cout << strRst << endl;
   }
   return m_vm;
}

CSC34410AMeter* UTEnvironment::usbVm()
{
   if((m_usbVm == 0) && (m_testerMode == csc::keOnline)) 
   {
      bool hpMeterOk = true;
      
      m_usbVm = new CSC34410AMeter();
      
      if(hpMeterOk == false)
      {   
         cerr << "UTEnvironment::usbVm(): Cant open HpMeter!" << endl;
         delete m_usbVm;
         
         m_usbVm = NULL; 
      }
      else
      {
         char strRst[100] = "Unable to read Voltmeter ID!";
         m_usbVm->getMeterID(strRst);
         cout << strRst << endl;
      }
   }
   return m_usbVm;
}


UTPlotter* UTEnvironment::plotter()
{
   if(m_plotter == 0) {
      m_plotter = new UTPlotter();
   }
   return m_plotter;
}


UTTestBase::UTTestBase(csc::UINT32 k, const std::string desc) :
   m_key(k), m_description(desc)
{
   UTController::registerTest(this);
}





UTTestBase::~UTTestBase()
{
   UTController::unregisterTest(this);
}


// ************************************************************
// make breakpoint for debuging,  print message and wait for any keyboard input
// ************************************************************
void UTTestBase::breakpoint(const string& message,  int stoplevel)
{
   char cin;

   if (BREAK >= stoplevel)  {
     cout <<  endl ;
     cout <<  "Stop at Breakpoint:  "<< message <<  endl ;
      cout << "Press RETURN to continue  or q+RETURN to finish breakmode"  <<  endl ;
//       while(std::getc(stdin) != ' ');
       cin = std::getc(stdin) ;
 	if   (cin=='q')  {
     		UTEnvironment::env()->setBrk(0);		// reset break status
       		cout << "Breakmode off  -Continuing until end!	"  <<  endl ;
		}
	else	{
	      cout << "Continuing!"  <<  endl ;
	}	
      }
}


void UTTestBase::waitms(double waitTime)
{
	double w;

// 	waitTime = waitTime * 1000;
//     	usleep(waitTime);

 	w = waitTime / 1000.0;
	CSCUtilImpl::DMD_wait(w);
}

void UTTestBase::wait(double waitTime)			// wait in s
{
 	CSCUtilImpl::DMD_wait(waitTime);
}


void UTTestBase::dispChannel(int channel, const string& str)
{
       dispString("=====================================================================");
	LOGFILE << ".   //   Actual Test Channel: " << channel << "  "   <<  str  << endl;
}

void UTTestBase::dispString(const string& str)
{
 	LOGFILE << ".   //  " <<  str  << endl;
}


bool UTTestBase::loopMsmnt(bool passed)
{
   if(REPEAT) {
      cout <<  "Stop after measurement:" <<  endl ;
      cout <<  "Press RETURN to continue with next mesurement." << endl;
      cout <<  "Press r+RETURN to repeat last mesurement." << endl;
      cout <<  "Press a+RETURN to abort test run." << endl;
      char in = std::getc(stdin);
      if(in == 'r') {
         return true;
      } else if(in == 'a') {
         throw AbortTestException(m_key, m_description);
      }
   } 
   return false;
}


void UTTestBase::log(const std::stringstream& s, LogLevel l)
{
   LOGFILE << s.str();
}


void UTTestBase::log(const std::string& str, LogLevel l)
{
   LOGFILE << str;
}


void UTTestBase::trace(const std::stringstream& s, TraceLevel l)
{
   std::cout << s.str();
}


void UTTestBase::trace(const std::string& s, TraceLevel l)
{
   std::cout << s;
}





UTController* UTController::m_instance = 0;


void UTController::registerTest(UTTestBase* t)
{
   if(t != 0)
   {
      if(m_instance == 0)
      {
         m_instance = new UTController;
      }
      if(m_instance->m_tests.find(t->key()) == m_instance->m_tests.end())
      {
         m_instance->m_tests[t->key()] = t;
      }
   }
}

void UTController::unregisterTest(UTTestBase* t)
{
	if(m_instance)
	{
	   std::map<csc::UINT32, UTTestBase*>::iterator pos;
	   pos = m_instance->m_tests.find(t->key());
	   if(pos != m_instance->m_tests.end())
	   {
    	  m_instance->m_tests.erase(pos);
	   }

	   if(m_instance->m_tests.size() == 0)
	   {
    	  delete m_instance;
		  m_instance = 0;
	   }
   }
}

void UTController::runTest()
{
   // get test number and channel number from environment

   if(m_instance == 0) {
      //cout << "No tests available!" << endl;
      throw domain_error("No tests available!");
      return;
   }


   std::map<csc::UINT32, UTTestBase*>::iterator pos;
   pos = m_instance->m_tests.find(UTEnvironment::env()->test());

   // execute the selected test
   if(pos != m_instance->m_tests.end()) {
      try {
         (*pos).second->run(UTEnvironment::env()->channels());
      } catch (AbortTestException* e) {
         std::cout << "Test Nr " << e->key() << " - "<< e->description() << " aborted by user!"<< endl;
      }
   } else {
      cout << "Selected test \"" << UTEnvironment::env()->test() << "\" not found!" << endl << endl;
      // printout list of available tests
      cout << "Available tests are:" << endl;
      for(pos = m_instance->m_tests.begin();pos != m_instance->m_tests.end();++pos) {
         cout << (*pos).second->key() << " " << (*pos).second->description() << endl;
      }
      cout << endl;
      throw domain_error("Test not found!");
   }


   UTEnvironment::env()->logfile()->close();
   //    compare log file with golden file

 
	ostringstream bf;
	
	struct stat statBuffer;
	
	bool logFileExists		= (! stat(UTEnvironment::env()->logName().c_str(),&statBuffer))?true:false; 	// exists file ?
	bool goldenFileExists	= (! stat(UTEnvironment::env()->goldenName().c_str(),&statBuffer))?true:false;	// exists file ?
		
	if(logFileExists == true && goldenFileExists == true)
	{
		bf << "sed -e 's|//.*$||' " << UTEnvironment::env()->logName() << " > " << UTEnvironment::env()->logName() << ".tmp";
		system(bf.str().c_str());
		bf.str("");
	
		bf << "sed -e 's|//.*$||' " << UTEnvironment::env()->goldenName() << " > " << UTEnvironment::env()->goldenName() << ".tmp";
		system(bf.str().c_str());
		bf.str("");
	
		bf << "diff -b " << UTEnvironment::env()->logName() << ".tmp " << UTEnvironment::env()->goldenName() << ".tmp";
		int retVal = system(bf.str().c_str());
		retVal = WEXITSTATUS(retVal);
		bf.str("");
	
		unlink(string(UTEnvironment::env()->logName() + ".tmp").c_str());		// delete temp files
		unlink(string(UTEnvironment::env()->goldenName() + ".tmp").c_str());    // delete temp files
	
		if (retVal != 0)
		{
			cout << "diff returned " << retVal << endl;
			throw domain_error("Output differs from the golden file!");
		}
	}
}



UTPlotter::UTPlotter() : m_args(0)
{
}

UTPlotter::~UTPlotter()
{
   delete [] m_args;
}

void UTPlotter::display(const UTGraphData& data, const std::string& caption,
                   const std::string& x, const std::string& y,
                   bool logX, bool logY)
{
   pid_t id;
   //int count;
   int fildes[2];

   pipe(fildes);

   if ((id = fork()) == 0) {
   /* we are in the child */
      dup2(fildes[0], 0); /* put read end of pipe into stdin index */
      close(fildes[1]); /* close "write" end of pipe */
      if(execv("/usr/bin/graph", setupGraph("X", caption, x, y, logX, logY,
                                            false, 0.0, 0.0))) {
         cout << "Unable to execute graph tool." << endl;
         exit(1);
      }
   } else {
      if(id < 0) {
         char szError[1024];
         cout << "Unable to create graph process" <<  endl;
         cout << strerror_r(errno, szError, 1024) << endl;
         return;
      }
      /* we are in the parent */
      /* close "read" end of pipe */
      close(fildes[0]);
      /* send some data to sort */
      stringstream dataStream;
      for(unsigned int i = 0;i < data.size();++i) {
         dataStream << data[i];
      }
     // cout << "Graph Data:" << endl;
     // cout << dataStream.str();
      write(fildes[1], dataStream.str().c_str(), dataStream.str().size() );
      /* close write end to tell sort we are done */
      close(fildes[1]);
      id = wait(NULL); /* wait for child */
   }
   return;
}

void UTPlotter::save(const std::string& filename, const UTGraphData& data,
                const std::string& caption,
                const std::string& x, const std::string& y,
                bool logX, bool logY)
{
      pid_t id;
   //int count;
   int fildes[2];
   int fildesout[2];

   pipe(fildes);
   pipe(fildesout);
   std::string fname = filename;
   fname += ".svg";

   if ((id = fork()) == 0) {
   /* we are in the child */
      dup2(fildes[0], 0); /* put read end of pipe into stdin index */
      close(fildes[1]);
      dup2(fildesout[1], 1); /* put write end of pipe into stdout */
      close(fildesout[0]);
      if(execv("/usr/bin/graph", setupGraph("svg", caption, x, y, logX, logY,
                                            false, 0.0, 0.0))) {
         cout << "Unable to execute graph tool." << endl;
         exit(1);
      }
   } else {
      if(id < 0) {
         char szError[1024];
         cout << "Unable to create graph process" <<  endl;
         cout << strerror_r(errno, szError, 1024) << endl;
         return;
      }
      /* we are in the parent */
      /* send some data to sort */
      stringstream dataStream;
      for(unsigned int i = 0;i < data.size();++i) {
         dataStream << data[i];
      }
     // cout << "Graph Data:" << endl;
     // cout << dataStream.str();
      write(fildes[1], dataStream.str().c_str(), dataStream.str().size() );
      /* close write end to tell graph we are done */
      close(fildes[1]);
      FILE* out = fopen(fname.c_str(), "w");
      unsigned char buffer[2048];
      if(out) {
         int readSize = 0;
         do {
            readSize = read(fildesout[0], buffer, 2048);
            if(readSize > 0) {
               fwrite(buffer, sizeof(unsigned char), readSize, out);
            }
         }while(readSize == 2048);
         close(fildesout[0]);
         fclose(out);
      }
      id = wait(NULL);
   }
   return;
}

void UTPlotter::display(DspWaveform *dspWave)  // only rect with double data
{
	if(!dspWave)
	{
		 cout << "UTPlotter::display: Error, get NULL Pointer as Wave!" << endl;
		 return;
	}
	
	if(dspWave->getType() != DspWaveform::wftRRect)
	{
		 cout << "UTPlotter::display: Error, only wftRRect supported" << endl;
		 return;
	}
	
	long dspLength  		= dspWave->getElementCount();	// element count
	double *dspData 		= dspWave->getDoubleDataPtr();	// double data
		
	std::string dspName 	= dspWave->getName();			// name	
	std::string xUnitName	= dspWave->getXUnits();			// x unit name
	std::string yUnitName	= dspWave->getYUnits();			// y unit name

	if(dspLength && dspData)
	{
		vector<double> plotterData;									// data
		plotterData.resize(dspLength);						        // resize
		memcpy(&plotterData[0],dspData,sizeof(double) * dspLength);	// copy
			
		display(plotterData,  dspName.c_str()?dspName.c_str():"NO NAME" , xUnitName.c_str()?xUnitName.c_str():"x" , yUnitName.c_str()?yUnitName.c_str():"y");	// display
	}
	else
	{
		 cout << "UTPlotter::display: Error, no Data and/or Zero-Length Wave!" << endl;
	}
}

void UTPlotter::display(const UTValues& data, const std::string& caption,
                   const std::string& x, const std::string& y,
                   bool logX, bool logY)
{
   pid_t id;
   //int count;
   int fildes[2];

   pipe(fildes);

   if ((id = fork()) == 0) {
   /* we are in the child */
      dup2(fildes[0], 0); /* put read end of pipe into stdin index */
      close(fildes[1]); /* close "write" end of pipe */
      if(execv("/usr/bin/graph", setupGraph("X", caption, x, y, logX, logY,
                                            true, 0.0, 1.0))) {
         cout << "Unable to execute graph tool." << endl;
         exit(1);
      }
   } else {
      if(id < 0) {
         char szError[1024];
         cout << "Unable to create graph process" <<  endl;
         cout << strerror_r(errno, szError, 1024) << endl;
         return;
      }
      /* we are in the parent */
      /* close "read" end of pipe */
      close(fildes[0]);
      /* send some data to sort */
      stringstream dataStream;
      for(unsigned int i = 0;i < data.size();++i) {
         dataStream << data[i] << endl;
      }
     // cout << "Graph Data:" << endl;
     // cout << dataStream.str();
      write(fildes[1], dataStream.str().c_str(), dataStream.str().size() );
      /* close write end to tell sort we are done */
      close(fildes[1]);
      id = wait(NULL); /* wait for child */
   }
   return;
}

void UTPlotter::save(const std::string& filename, const UTValues& data,
                const std::string& caption,
                const std::string& x, const std::string& y,
                bool logX, bool logY)
{
      pid_t id;
   //int count;
   int fildes[2];
   int fildesout[2];

   pipe(fildes);
   pipe(fildesout);
   std::string fname = filename;
   fname += ".svg";

   if ((id = fork()) == 0) {
   /* we are in the child */
      dup2(fildes[0], 0); /* put read end of pipe into stdin index */
      close(fildes[1]);
      dup2(fildesout[1], 1); /* put write end of pipe into stdout */
      close(fildesout[0]);
      if(execv("/usr/bin/graph", setupGraph("svg", caption, x, y, logX, logY,
                                            true, 0.0, 1.0))) {
         cout << "Unable to execute graph tool." << endl;
         exit(1);
      }
   } else {
      if(id < 0) {
         char szError[1024];
         cout << "Unable to create graph process" <<  endl;
         cout << strerror_r(errno, szError, 1024) << endl;
         return;
      }
      /* we are in the parent */
      /* send some data to sort */
      stringstream dataStream;
      for(unsigned int i = 0;i < data.size();++i) {
         dataStream << data[i] << endl;
      }
     // cout << "Graph Data:" << endl;
     // cout << dataStream.str();
      write(fildes[1], dataStream.str().c_str(), dataStream.str().size() );
      /* close write end to tell graph we are done */
      close(fildes[1]);
      FILE* out = fopen(fname.c_str(), "w");
      unsigned char buffer[2048];
      if(out) {
         int readSize = 0;
         do {
            readSize = read(fildesout[0], buffer, 2048);
            if(readSize > 0) {
               fwrite(buffer, sizeof(unsigned char), readSize, out);
            }
         }while(readSize == 2048);
         close(fildesout[0]);
         fclose(out);
      }
      id = wait(NULL);
   }
   return;
}


char* const* UTPlotter::setupGraph(const std::string& device,
                        const std::string& caption,
                        const std::string& x,
                        const std::string& y,
                        bool logX, bool logY,
                        bool autoIncrement,
                        double start,
                        double increment)
{
   static vector<string> args;
   args.clear();
   args.push_back("graph");
   args.push_back("-T");
   if(device.size() > 0) {
      args.push_back(device);
   } else {
      args.push_back("X");
   }
   if(caption.size() > 0) {
      args.push_back("-L");
      args.push_back(caption);
   }
   if(x.size() > 0) {
      args.push_back("-X");
      args.push_back(x);
   }
   if(x.size() > 0) {
      args.push_back("-Y");
      args.push_back(y);
   }
   if(logX) {
      args.push_back("-l");
      args.push_back("x");
   }
   if(logY) {
      args.push_back("-l");
      args.push_back("y");
   }
   if(autoIncrement) {
      args.push_back("-a");
      stringstream tmpStr;
      tmpStr << increment;
      args.push_back(tmpStr.str());
      tmpStr.str("");
      tmpStr << start;
      args.push_back(tmpStr.str());
   }
   // now convert to string array
   delete [] m_args;
   m_args = new char*[args.size()+1];
   for(unsigned int i = 0;i < args.size();++i) {
      m_args[i] = const_cast<char*>(args[i].c_str());
   }
   m_args[args.size()] = 0;
   return m_args;
}


std::ostream& operator<<(std::ostream& os,const UTPoint& p)
{
   p.print(os);
   return os;
}



