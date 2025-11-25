//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestDelay.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 
// 2007-10-02 ksp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <unit_test/LtxSutMacros.h>
#include "dev/UTLDelayManager.h"
#include "dev/UTLResourceManager.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"
//#include "dev/UTLStoredStatesManager.h"

using namespace UTL;
using namespace LTXC;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINITIONS/DECLARATIONS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace 
{
    UTL_DELAY_MANAGER* UTLDelayManager = NULL;
    UTL_RESOURCE_MANAGER* UTLResourceManager = NULL;
}
#define TEST_DELAY  0.3
#define TEST_DELAY2  0.6
#define DELAY_EPSILON 0.01
#define DELAY2_EPSILON 0.1
#define RESOURCE_ID 1

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Setup
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool Setup(void)
{
    // unison managers
    UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTLResourceManager = UTL_RESOURCE_MANAGER::instance();
    //this is called on program load in Ghost.cxx but doesnt seem to get called when running UT's
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;
    myDM.EnableAnonymousSystemDelays();  //moved this to UTSetupEnvision inside EnvSetup for all UT's
    return true;
}

TEST(Basic)
{
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;
	Cosmos::CpuTickTime testStart;
    myDM.Wait(TEST_DELAY);
    double measuredDelay(Cosmos::CpuTickTime().time(testStart));
	std::cout<<"  Basic : "<<Cosmos::SecondsValue(measuredDelay)
			 <<" "<<Cosmos::SecondsValue(TEST_DELAY)<<std::endl;
    CHECK( measuredDelay > (TEST_DELAY - DELAY_EPSILON) ); 	
         
}

TEST(BasicQueueEverything)
{
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;

    // Queue everything and wait.
	Cosmos::CpuTickTime testStart;
    myDM.QueueSystemDelay (TEST_DELAY);    
    myDM.QueueSystemDelay ("Ken", TEST_DELAY);
    myDM.WaitForSystem();
    myDM.WaitForUser();        
    double measuredDelay(Cosmos::CpuTickTime().time(testStart));
	std::cout<<"  Queue : "<<Cosmos::SecondsValue(measuredDelay)
			 <<" "<<Cosmos::SecondsValue(TEST_DELAY)<<std::endl;
    CHECK( measuredDelay > (TEST_DELAY - DELAY_EPSILON) );    
}

TEST(BasicRule4)
{
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;

    // Queue everything and clean up, rule 4.
	Cosmos::CpuTickTime testStart;
    myDM.QueueSystemDelay (TEST_DELAY);    
    myDM.QueueSystemDelay ("Ken", TEST_DELAY);
    myDM.Wait (TEST_DELAY);
    double measuredDelay(Cosmos::CpuTickTime().time(testStart));
	std::cout<<"  Rule4 : "<<Cosmos::SecondsValue(measuredDelay)
			 <<" "<<Cosmos::SecondsValue(TEST_DELAY2)<<std::endl;
	//should be *2 since we have to clear all delays when we do a wait
	//bit the Anonymous and Ken delay do not add in the system it takes the bigger one
    CHECK(measuredDelay > (TEST_DELAY2 - DELAY_EPSILON) );     
}

       
TEST(NamedUser)
{
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;

    // Simple user.
	Cosmos::CpuTickTime testStart;
    myDM.QueueUserDelay ("Ken1", TEST_DELAY);
    myDM.WaitForUser ("Ken1");
    double measuredDelay(Cosmos::CpuTickTime().time(testStart));
	std::cout<<"  NamedUser : "<<Cosmos::SecondsValue(measuredDelay)
			 <<" "<<Cosmos::SecondsValue(TEST_DELAY)<<std::endl;
    CHECK(measuredDelay > (TEST_DELAY - DELAY_EPSILON) );       
}

TEST(NamedSystem)
{
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;

    // Simple system.
	Cosmos::CpuTickTime testStart;
    myDM.QueueSystemDelay ("Ken1", TEST_DELAY);
    myDM.WaitForSystem ("Ken1");
    double measuredDelay(Cosmos::CpuTickTime().time(testStart));
	std::cout<<"  NamedSys : "<<Cosmos::SecondsValue(measuredDelay)
			 <<" "<<Cosmos::SecondsValue(TEST_DELAY)<<std::endl;
	CHECK(measuredDelay > (TEST_DELAY - DELAY_EPSILON) ); 
}

TEST(NamedConcurrentUser)
{
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;

    // Concurrency user.
	Cosmos::CpuTickTime testStart;
    myDM.QueueUserDelay ("Ken1", TEST_DELAY);
    myDM.QueueUserDelay ("Ken2", TEST_DELAY);
    myDM.WaitForUser ("Ken1");
    myDM.WaitForUser ("Ken2");
    double measuredDelay(Cosmos::CpuTickTime().time(testStart));
	std::cout<<"  NamedConcUser : "<<Cosmos::SecondsValue(measuredDelay)
			 <<" "<<Cosmos::SecondsValue(TEST_DELAY)<<std::endl;
	CHECK(measuredDelay > (TEST_DELAY - DELAY_EPSILON) ); 	
}

TEST(NamedConcurrent)
{
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;

    // Concurrancy system.
	Cosmos::CpuTickTime testStart;
    myDM.QueueSystemDelay ("Ken1", TEST_DELAY);
    myDM.QueueSystemDelay ("Ken2", TEST_DELAY);
    myDM.WaitForSystem ("Ken1");
    myDM.WaitForSystem ("Ken2");
    double measuredDelay(Cosmos::CpuTickTime().time(testStart));
	std::cout<<"  NamedConc : "<<Cosmos::SecondsValue(measuredDelay)
			 <<" "<<Cosmos::SecondsValue(TEST_DELAY)<<std::endl;
	CHECK(measuredDelay > (TEST_DELAY - DELAY_EPSILON) );
}

TEST(NamedConcurrentAndSerial)
{
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;

    // Concurrancy and serial both.
	//system and user delays add up but two systems and two users do not
	Cosmos::CpuTickTime testStart;
    myDM.QueueSystemDelay ("Ken1", TEST_DELAY);
    myDM.QueueSystemDelay ("Ken2", TEST_DELAY);
    myDM.QueueUserDelay ("Ken1", TEST_DELAY);
    myDM.QueueUserDelay ("Ken2", TEST_DELAY);
    myDM.WaitForSystem ("Ken1");
    myDM.WaitForSystem ("Ken2");
    myDM.WaitForUser ("Ken1");
    myDM.WaitForUser ("Ken2");
    double measuredDelay(Cosmos::CpuTickTime().time(testStart));
	std::cout<<"  NamedConcSer : "<<Cosmos::SecondsValue(measuredDelay)
			 <<" "<<Cosmos::SecondsValue(TEST_DELAY2)<<std::endl;
	CHECK(measuredDelay > (TEST_DELAY2 - DELAY_EPSILON) );	
}
 
TEST(NamedRule3)
{
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;

    // Special rule 3.
	//system and user delays add up
	Cosmos::CpuTickTime testStart;
    myDM.QueueSystemDelay ("KenR3", TEST_DELAY);
    myDM.QueueUserDelay ("KenR3", TEST_DELAY);
    myDM.WaitForUser ("KenR3");
    double measuredDelay(Cosmos::CpuTickTime().time(testStart));
	std::cout<<"  NamedRule3 : "<<Cosmos::SecondsValue(measuredDelay)
			 <<" "<<Cosmos::SecondsValue(TEST_DELAY2)<<std::endl;
	CHECK(measuredDelay > (TEST_DELAY2 - DELAY_EPSILON) );		
}


TEST(BasicSystemDelay)
{
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;

    // Simple system.   
	Cosmos::CpuTickTime testStart;
    myDM.QueueSystemDelay (TEST_DELAY);
    myDM.WaitForSystem ();
    double measuredDelay(Cosmos::CpuTickTime().time(testStart));
	std::cout<<"  SysDelay : "<<Cosmos::SecondsValue(measuredDelay)
			 <<" "<<Cosmos::SecondsValue(TEST_DELAY)<<std::endl;
	CHECK(measuredDelay > (TEST_DELAY - DELAY_EPSILON*2) );	
	if(measuredDelay < (TEST_DELAY - DELAY_EPSILON*2))
		printf("measuredDelay = %7.3f \n", measuredDelay);
	
}

#include "dev/PinSupport.h"

//TEST(RFCalAccess)
//{
//	std::string infile, outfile;
//	Cosmos::EnvAccess::getStr(infile,  "UTLRFCal_TestFileIn");
//	Cosmos::EnvAccess::getStr(outfile, "UTLRFCal_TestFileOut");
//
//	if (infile.empty()) {
//		std::cout<<"  Skipping RFCal read/write dumper, use env UTLRFCal_TestFile[In|Out] to define in/out file."<<std::endl;
//		return;
//	}
//	std::cout<<"  Reading RFCal from file: "<<infile<<std::endl;
//	Cosmos::CpuTickTime stime;
//	UTL::RFCalData myData;
//	myData.ReadCalData(infile);
//	std::cout<<"    Read time: "<<Cosmos::SecondsValue(Cosmos::CpuTickTime().time(stime))<<std::endl;
//	if (outfile.empty()) return;
//
//	std::cout<<"  Writing RFCal to file: "<<outfile<<std::endl;
//	stime.tag();
//	myData.UpdateCalData(outfile);
//	std::cout<<"    Write time: "<<Cosmos::SecondsValue(Cosmos::CpuTickTime().time(stime))<<std::endl;
//}

TEST(AnonymousSystemDelays)
{
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;

    // Simple system.  
    myDM.DisableAnonymousSystemDelays();
	Cosmos::CpuTickTime testStart;
    myDM.QueueSystemDelay (TEST_DELAY2);
    myDM.QueueSystemDelay ("Ken1", TEST_DELAY);	
    myDM.WaitForSystem (); //waits for all delays
    double measuredDelay(Cosmos::CpuTickTime().time(testStart));
	std::cout<<"  Anonym1 : "<<Cosmos::SecondsValue(measuredDelay)
			 <<" "<<Cosmos::SecondsValue(TEST_DELAY)<<std::endl;
	//here the delay is TEST_DELAY since we are ignoring anonymous  sys delays 
	CHECK(measuredDelay > (TEST_DELAY - DELAY_EPSILON) );	   

    myDM.EnableAnonymousSystemDelays();
    testStart.tag();
    myDM.QueueSystemDelay (TEST_DELAY2);
    myDM.QueueSystemDelay ("Ken2", TEST_DELAY);	
    myDM.WaitForSystem ("Ken2");	
    myDM.WaitForSystem ();
	measuredDelay = Cosmos::CpuTickTime().time(testStart);
	std::cout<<"  Anonym2 : "<<Cosmos::SecondsValue(measuredDelay)
			 <<" "<<Cosmos::SecondsValue(TEST_DELAY2)<<std::endl;
	//here the delay is *2 since we are queuing anonymous and a named sys delay  
	//it does not add to the old delay unless the new delay is greater than what is already queued.
	CHECK(measuredDelay > (TEST_DELAY2 - DELAY_EPSILON) );	    
    
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP ("TestDelay.uno", Setup);


