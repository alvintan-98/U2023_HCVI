//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Unit Test for the class XS_PPMU_DRIVER.cpp and its supporting classes/structs
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//#include "IDrivers.h"
//#include "InitTester.h"
#include <unit_test/LtxEutMacros.h>
#include "TestProg.hxx"
#include <utl_PinML.h>

#include "support_lib/include/xs/xs_ppmu.h"

#include <unit_test/LtxUtso.h>
#include <vector>

#include "FX1_tester_specific.hxx" // for register names, e.g. PERLY
#include <sys/types.h> // so I can get the process id of this
#include <unistd.h>
#include <iostream> // so can open a File

#include <rtts_stubs.h> // for tr_read_int and tr_read_float
//#include <XS_Utilities.h> //don't know why can't find this
//namespace {
//  std::string const DRIVERS[] = {"global_vi", ""};
//}

using namespace std;

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup(void)
{
  printf ("\n--executing PreSetup---\n");

  SharedMemory::lock shmLock;

  // hack until Niraj gets the "tpa" code working
  //extern void init_tpa_globals (int, int);
  //init_tpa_globals (0, (tr_sp != NULL) ? tr_sp -> tcid : 33);
 
  return true;
}

//-----------------------------------------------------------------------------
// PostSetup
//-----------------------------------------------------------------------------
bool PostSetup(void)
{
  {
	SharedMemory::lock shmLock;
	BaseSymbol * tmpSymbol;
	EV_CURTP->SetActiveLoadboard(TR_FindSymbol("my_lb", EV_LOADBOARD));

  } // release shared memory
   
  return true; //don't actually know if the adapterboard switch was successful
}

static PPMU_TIMER *tmpTimer;
static XS_PPMU_DRIVER *mainPPMUDriver;
static PPMU_CONSTANTS *tmpConstants;

const	char	*PPMU_NAME				=	"generic_ppmu";
const	char	*PPMU_GENERIC_NAME		=   "vi";
const	char	*PPMU_VERSION			=	"unknown";

const	double	 PPMU_MAX_VFORCE 		=	 7.0;	//	 7.0
const	double	 PPMU_MIN_VFORCE 		=	-2.0;	//	-2.0

const	double	 PPMU_MAX_VRANGE		=	 7.0;	//	 7.0
const	double	 PPMU_MIN_VRANGE		=	-2.0;	//	-2.0

const	double	 PPMU_MAX_VMEAS 		=	 7.0;	//	 7.0
const	double	 PPMU_MIN_VMEAS 		=	-2.0;	//	-2.0

const	double	 PPMU_MAX_VCLAMP_HI		=	 7.0;	//	 7.0
const	double	 PPMU_MIN_VCLAMP_HI		=	-2.0;	//	-2.0
const   double    PPMU_MAX_VCLAMP_LO             =        7.0;   //       7.0
const   double    PPMU_MIN_VCLAMP_LO             =       -2.0;   //      -2.0

const	double	 PPMU_VCLAMP_DIFF_MIN	        =	 0.1;	//	 0.1

const	double	 PPMU_MAX_IFORCE		=	 0.025;	//	 0.025
const	double	 PPMU_MIN_IFORCE		=	-0.025;	//	-0.025

const	double	 PPMU_MAX_IRANGE		=	 0.025;	//	 0.025
const	double	 PPMU_MIN_IRANGE		=	-0.025;	//	-0.025
const	double	 PPMU_DEFAULT_IRANGE		=	 2e-6;	//	 2e-6

const	double	 PPMU_MAX_IMEAS 		=	 0.025;	//	 0.025
const	double	 PPMU_MIN_IMEAS 		=	-0.025;	//	-0.025

const	double	 PPMU_MAX_ICLAMP		=	 0.025;	//	 0.025
const	double	 PPMU_MIN_ICLAMP		=	-0.025;	//	-0.025
const	double	 PPMU_ICLAMP_DIFF_MIN	=	 0.000;

const   double   PPMU_IRANGE0           =   2e-6;
const   double   PPMU_IRANGE1           =   20e-6;
const   double   PPMU_IRANGE2           =   200e-6;
const   double   PPMU_IRANGE3           =   2e-3;
const   double   PPMU_IRANGE4           =   25e-3;

const   double   PPMU_IFORCE_RANGE0_DELAY     =   400e-6;
const   double   PPMU_IFORCE_RANGE1_DELAY     =   130e-6;
const   double   PPMU_IFORCE_RANGE2_DELAY     =   45e-6;
const   double   PPMU_IFORCE_RANGE3_DELAY     =   35e-6;
const   double   PPMU_IFORCE_RANGE4_DELAY     =   35e-6;

const   double   PPMU_IMEAS_RANGE0_DELAY     =   620e-6;
const   double   PPMU_IMEAS_RANGE1_DELAY     =   65e-6;
const   double   PPMU_IMEAS_RANGE2_DELAY     =   45e-6;
const   double   PPMU_IMEAS_RANGE3_DELAY     =   30e-6;
const   double   PPMU_IMEAS_RANGE4_DELAY     =   30e-6;


// measured jiffies required to execute this by looping it 1000 times
// takes 0.052 user mode jiffies and 0.006 kernel mode jiffies for one execution when running an EUT in a private debug build in totalview
// takes between 0.051 and 0.053 umj and between 0.004 and 0.007 kmj when running an EUT from command line in private debug build
int getMyProcessJiffies(IntS *userModeJiffies, IntS *kernelModeJiffies)
{
  // get the current number of jiffies from /proc/<pid>/stat
  // first get the pid of this process
  // uses information from http://linux.die.net/man/5/proc

  // todo list: 1. add calibration, get /proc/cpuinfo and return cpu cycles
  pid_t myPID = getpid(); // call to an external program.  See <sys/types.h>
  IntS myPID2(myPID);
  StringS myFileName("/proc/");
  myFileName += UTL_CONV::IntToString(myPID2);
  myFileName += "/stat";
  FILE *fptr(fopen(myFileName, "r"));
  IntS userJiffies;
  IntS kernelJiffies;
  if (fptr) {
	int lcnt(0);
	char inbuf[1025];
	while(fgets(inbuf, sizeof(inbuf), fptr)) {
	  ++lcnt;
	}
	IntS spaceLoc(0);
	IntS startLoc(0);
	IntS endLoc(0);
	
	StringS space(" ");
	StringS content(inbuf);
	for (int i = 0; i < 13; i++) {
	  spaceLoc = content.Find(space, (int)++spaceLoc);
	}
	startLoc = spaceLoc;
	endLoc = content.Find(space, (int)++spaceLoc);
	StringS userJiffieString(content.Substring(++startLoc, endLoc - startLoc));
	startLoc = endLoc;
	endLoc = content.Find(space, (int)++endLoc);
	StringS kernelJiffieString(content.Substring(++startLoc, endLoc - startLoc));
	*userModeJiffies = userJiffieString;
	*kernelModeJiffies = kernelJiffieString;
	fclose(fptr);
	return 0;
  }
  else return 1;
}
static double BOGOMIPS = -1;
int getMyProcessBogoMInstructions( void )
{
  // can handle up to 4,294,967 seconds of cpu time
  // which is 49.7 days
  // this will return different numbers on different CPU architectures, e.g.
  //
  // Niraj's Core 2  Stuart's Pentium
  // ----------------------------------
  // 3724.21                  5586.14    bogomips from cat /proc/cpuinfo
  //  418                      662       bogo instructions for one pin evRead in one site pin group in optimized build
  // 112.2                    118.5      nanoSeconds of CPU time (accurate number)
  
  // 1050                     1850       bogo instructions for one pin evRead in four site pin group in optimized build (before bug fixed in tr_read_float)
  // 281.9                    331.2      ns of CPU time (accurate number)
  // -------------------------------
  // conclusion: 1. The core2 is more efficient than the pentium.  It does more work per bogo instruction
  //             2. Niraj's core2 is faster than Stuart's pentium.  Even though the pentium has a higher
  //                bogomips number from its higher clock rate, the benefit is not enough to make up for
  //                the improved efficiency of the core2.
  IntS uMJif;
  IntS kMJif;
  double bogoKips = (double)(BOGOMIPS * 1000);
  getMyProcessJiffies(&uMJif, &kMJif);
  int umj = (int)(uMJif);
  int kmj = (int)(kMJif);

  return (int)((((double)umj * bogoKips) + ((double)kmj * bogoKips)) / 1000000);
}

int getMyComputerBogoMips( void )
{
  StringS myFileName("/proc/cpuinfo");
  FILE *fptr(fopen(myFileName, "r"));
  FloatS bogoMips;
  if (fptr) {
	int lcnt(0);
	char inbuf[1025];
	StringS bogoMipsName("bogomips");
	StringS content("empty");
	while(fgets(inbuf, sizeof(inbuf), fptr)) {
	  ++lcnt;
	  content = inbuf;
	  if (content.Find(bogoMipsName) >= 0)
		break; // only find the first cpu's bogomips.  can be enhanced to find them all in case they are different
	}
	StringS colon(":");
	IntS bogoMipsLoc(0);
	IntS startLoc(0);
	IntS endLoc(0);
	
	startLoc = content.Find(colon);
	startLoc += 1; // ":" 
	endLoc = content.Find("\n");
	StringS bogoMipsString(content.Substring(++startLoc, endLoc - startLoc));
	bogoMips = bogoMipsString;
	BOGOMIPS = (float) bogoMips;
	fclose(fptr);
	cout << "This computer's speed is " << BOGOMIPS << " bogomips" << endl;
    return 0;
  }
  else return 1;
}
IntS *userModeJiffies;
IntS *kernelModeJiffies;
int bogoMinstructions;

TEST( instantiation )
{
  userModeJiffies = new IntS();
  kernelModeJiffies = new IntS();
  getMyComputerBogoMips();
  printf ("\n--- Instantiating XS_PPMU_CONSTANTS, XS_PPMU_DRIVER, and PPMU_TIMER ---\n");
  getMyProcessJiffies(userModeJiffies, kernelModeJiffies);
  bogoMinstructions  = getMyProcessBogoMInstructions();
  //cout << "userModeJiffies="<< *userModeJiffies << ", kernelModeJiffies= " << *kernelModeJiffies << ", bogoMegaInstructions=" << bogoMinstructions << endl;
  tmpTimer = new PPMU_TIMER(); 
  tmpConstants = new PPMU_CONSTANTS(PPMU_NAME, PPMU_GENERIC_NAME, PPMU_VERSION,
									PPMU_MAX_VFORCE, PPMU_MIN_VFORCE,
									PPMU_MAX_VRANGE, PPMU_MIN_VRANGE,
									PPMU_MAX_VMEAS,  PPMU_MIN_VMEAS,
									PPMU_MAX_VCLAMP_HI, PPMU_MIN_VCLAMP_HI,
									PPMU_MAX_VCLAMP_LO, PPMU_MIN_VCLAMP_LO,
									PPMU_VCLAMP_DIFF_MIN,
									PPMU_MAX_IFORCE, PPMU_MIN_IFORCE,
									PPMU_MAX_IRANGE, PPMU_MIN_IRANGE, PPMU_DEFAULT_IRANGE,
									PPMU_MAX_IMEAS,  PPMU_MIN_IMEAS,
									PPMU_MAX_ICLAMP, PPMU_MIN_ICLAMP, PPMU_ICLAMP_DIFF_MIN);

  tmpConstants->ppmu_IRANGE_CONSTANTS_LIST.push_back(new PPMU_IRANGE_CONSTANTS(PPMU_IRANGE0,
                                                                               EVr_PPMU_2UA_RANGE,
                                                                               PPMU_IFORCE_RANGE0_DELAY,
                                                                               PPMU_IMEAS_RANGE0_DELAY));
  tmpConstants->ppmu_IRANGE_CONSTANTS_LIST.push_back(new PPMU_IRANGE_CONSTANTS(PPMU_IRANGE1,
                                                                               EVr_PPMU_20UA_RANGE,
                                                                               PPMU_IFORCE_RANGE1_DELAY,
                                                                               PPMU_IMEAS_RANGE1_DELAY));
  tmpConstants->ppmu_IRANGE_CONSTANTS_LIST.push_back(new PPMU_IRANGE_CONSTANTS(PPMU_IRANGE2,
                                                                               EVr_PPMU_200UA_RANGE,
                                                                               PPMU_IFORCE_RANGE2_DELAY,
                                                                               PPMU_IMEAS_RANGE2_DELAY));
  tmpConstants->ppmu_IRANGE_CONSTANTS_LIST.push_back(new PPMU_IRANGE_CONSTANTS(PPMU_IRANGE3,
                                                                               EVr_PPMU_2MA_RANGE,
                                                                               PPMU_IFORCE_RANGE3_DELAY,
                                                                               PPMU_IMEAS_RANGE3_DELAY));
  tmpConstants->ppmu_IRANGE_CONSTANTS_LIST.push_back(new PPMU_IRANGE_CONSTANTS(PPMU_IRANGE4,
                                                                               EVr_PPMU_25MA_RANGE,
                                                                               PPMU_IFORCE_RANGE4_DELAY,
                                                                               PPMU_IMEAS_RANGE4_DELAY));


  mainPPMUDriver = new XS_PPMU_DRIVER(tmpConstants);
  getMyProcessJiffies(userModeJiffies, kernelModeJiffies);
  bogoMinstructions = getMyProcessBogoMInstructions();
  //cout << "userModeJiffies="<< *userModeJiffies << ", kernelModeJiffies= " << *kernelModeJiffies << ", bogoMegaInstructions=" << bogoMinstructions << endl;
}

TEST( HWInteractionFromPoolAreProperlyLinked )
{
  printf ("\n--- Checking that the pool of PPMU_HW_INTERACTION objects are correctly linked together into a circular queue ---\n");
  getMyProcessJiffies(userModeJiffies, kernelModeJiffies);
  //cout << *userModeJiffies << " " << *kernelModeJiffies << endl;
  getMyProcessJiffies(userModeJiffies, kernelModeJiffies);
  bogoMinstructions = getMyProcessBogoMInstructions();
  //cout << "userModeJiffies="<< *userModeJiffies << ", kernelModeJiffies= " << *kernelModeJiffies << ", bogoMegaInstructions=" << bogoMinstructions << endl;
  PPMU_HW_WRITE_READ_LIST hwInteractionsLst;
  PPMU_STAGES* hwInteractionStges;
  PPMU_REG_INFO *xs_ppmu_PERLY    = new PPMU_REG_INFO( (int) PERLY,    (int) 1, (float)260e-6, (float)(260e-6 + 500e-6), (float)      0, false, true , mainPPMUDriver->GENERIC_INT_BIT_CONFIG,    mainPPMUDriver->XS_PPMU_WRITE_INT   );

  PPMU_HW_WRITE_READ* tmpWR = new PPMU_HW_WRITE_READ( xs_ppmu_PERLY, new IntM1D(1, 0x60), mainPPMUDriver->GENERIC_INT_BIT_CONFIG );

  // need a const utl_IPinML * for the PPMU_HW_WRITE_READS object
  PinML Fx1Pins4 = "FourFx1Pins";
  Adapterboard lb = Adapterboard("my_lb");
  AdapterPinInfo lbPinInfo;
  IntM chans;
  SITE site;
  int chan;
  int chanList[1024];
  int numChans = 0;

  utl_IPinML ipinml = UTL_GetInternalPinML(Fx1Pins4);
  ipinml.DisableInvalidPins(); // This filters out any pins with a NULL PinType
  utl_IPinMLIter piter;
  for (utl_IPinMLIter piter = ipinml.Begin(); !piter.End(); ++piter)
        chanList[numChans++] = (*piter).GetResource();

  const utl_IPinML pins = UTL_GetIPinMLFromResources(chanList, numChans);
  tmpWR->pins = &pins;
  hwInteractionsLst.push_back( tmpWR );
  hwInteractionStges = mainPPMUDriver->ppmuUtil->splitIntoStages(&hwInteractionsLst);
  PPMU_HW_INTERACTION* stage0 = hwInteractionStges->front();

  int numStages = hwInteractionStges->size();
  CHECK ( numStages == 1 ); // since only one HW_WRITE_READ is in the list, there should be only one stage
  CHECK ( !stage0->written ); // check that the written flag is in the correct state, i.e. not written
  
  PPMU_HW_INTERACTION* tmpStage = stage0;
  int poolSizeUpperLimit = 10;
  int poolSize = poolSizeUpperLimit;
  
  // get the number of objects in the pool.  Should be less than 10
  for (int i = 0; i < poolSizeUpperLimit; i++) {
	if ( i < numStages ) {
	  CHECK ( !tmpStage->written ); // if it is a stage to be used, it should not show as written
	  tmpStage->written = true;  // pretend it has been written, so the pool is now clean
	}
	else {
	  CHECK ( tmpStage->written ); // only stage0 should be not written and it has been set, all others should be written
	}
	tmpStage = tmpStage->nextObject; // follow the nextObject pointer around the circular queue
	if (tmpStage == stage0){
	  poolSize = i;
	  break;
	}
  }
  CHECK( poolSize < poolSizeUpperLimit ); // the nextObject pointers are correctly connected around the pool

  // check that the timers are correctly linked around the pool

  PPMU_TIMER *tmpPostTimer;
  PPMU_TIMER *tmpPreTimer;
  
  for (int i = 0; i < poolSize; i++) {
	tmpPostTimer = tmpStage->postTimer;
	tmpStage = tmpStage->nextObject;
	tmpPreTimer = tmpStage->preTimer; // the post timer of the previous stage is the pre timer of the current stage
	
	CHECK ( tmpPostTimer == tmpPreTimer );
  }

  // add enough more HW_WRITE_READs that require polling that additional HW_INTERACTIONs (stages) will be created
  for (int i = 0; i < poolSize; i++) {
	PPMU_HW_WRITE_READ* tmpWR = new PPMU_HW_WRITE_READ( xs_ppmu_PERLY,  new IntM1D(1, 0x60), mainPPMUDriver->GENERIC_INT_BIT_CONFIG ); 
	tmpWR->pins = &pins;
	hwInteractionsLst.push_back( tmpWR );
  }
  hwInteractionStges = mainPPMUDriver->ppmuUtil->splitIntoStages(&hwInteractionsLst);
  stage0 = hwInteractionStges->front(); //start back at the beginning
  numStages = hwInteractionStges->size();
  
  // revalidate that everything is still connected correctly
  int originalPoolSize = poolSize;
  poolSizeUpperLimit = (poolSize * 2) + 1;
  poolSize = poolSizeUpperLimit;
  tmpStage = stage0;
  // get the number of objects in the pool
  for (int i = 0; i < poolSizeUpperLimit; i++) {
	if ( i < numStages ) {
	  CHECK ( !tmpStage->written ); // if it is a stage to be used, it should not show as written
	  tmpStage->written = true;  // pretend it has been written, so the pool is now clean
	}
	else {
	  CHECK ( tmpStage->written ); // all stages should be written since 
	}
	tmpStage = tmpStage->nextObject; // follow the nextObject pointer around the circular queue
	if (tmpStage == stage0){ // when you have completed the circle, the pointers will have the same value
	  poolSize = i;
	  break;
	}
  }
  CHECK( poolSize > originalPoolSize ); // check that the poolsize did increase;
  CHECK( poolSize < poolSizeUpperLimit ); // the nextObject pointers are still correctly connected around the pool
  
  for (int i = 0; i < poolSize; i++) {
	tmpPostTimer = tmpStage->postTimer;
	tmpStage = tmpStage->nextObject;
	tmpPreTimer = tmpStage->preTimer; // the post timer of the previous stage is the pre timer of the current stage
	
	CHECK ( tmpPostTimer == tmpPreTimer );
  }
  getMyProcessJiffies(userModeJiffies, kernelModeJiffies);
  //cout << *userModeJiffies << " " << *kernelModeJiffies << endl;
  getMyProcessJiffies(userModeJiffies, kernelModeJiffies);
  bogoMinstructions = getMyProcessBogoMInstructions();
  //cout << "userModeJiffies="<< *userModeJiffies << ", kernelModeJiffies= " << *kernelModeJiffies << ", bogoMegaInstructions=" << bogoMinstructions << endl;

}

TEST( PPMU_TIMER_Basics )
{
  printf ("\n--- Checkout the Basic Delay functionality of the PPMU_TIMER ---\n");
  getMyProcessJiffies(userModeJiffies, kernelModeJiffies);
  //cout << *userModeJiffies << " " << *kernelModeJiffies << endl;
  getMyProcessJiffies(userModeJiffies, kernelModeJiffies);
  bogoMinstructions = getMyProcessBogoMInstructions();
  //cout << "userModeJiffies="<< *userModeJiffies << ", kernelModeJiffies= " << *kernelModeJiffies << ", bogoMegaInstructions=" << bogoMinstructions << endl;
  double minDelay = 1e-3;
  double maxDelay = 100; // allows for a cpu to be >1600% overloaded.  Validated with 1000e-3 with 16 processes running, each trying to consume 100% of the CPU, and it passed.  I then increased by 100x to add margin.
  
  LTXC::Cosmos::MicroSecDelay dummyTimer;

  // check basic delay function
  tmpTimer->setMinTime(minDelay);
  tmpTimer->setMaxTime(maxDelay);
  tmpTimer->start();
  
  dummyTimer = (int)(minDelay * 1e6); //starts also
  dummyTimer.wait();
  
  CHECK( tmpTimer->remaining() <= (maxDelay - minDelay) );
  CHECK( tmpTimer->remaining() > 0.0);
  tmpTimer->clear();

  tmpTimer->setPolling(false, NULL, NULL);
  CHECK( tmpTimer->getPolling() == false);

  // check that without polling set, the timer waits the maxDelay
  tmpTimer->start();
  dummyTimer = (int)((minDelay) * 1e6); //not enough timer to finish
  dummyTimer.wait();
  CHECK( !tmpTimer->isDone() );
  tmpTimer->clear();
  maxDelay = 100e-3;  // change max back to 100ms since we don't want to always wait 100s everytime this test is run
  tmpTimer->setMinTime(minDelay);
  tmpTimer->setMaxTime(maxDelay);
  tmpTimer->start();
  
  dummyTimer = (int)(( maxDelay + (minDelay * 2) ) * 1e6); //enough time to finish
  dummyTimer.wait();
  CHECK( tmpTimer->isDone() );
  tmpTimer->clear();
  dummyTimer.clear();
	
  // check that the wait() without busy waits maxTimer time, not minTimer time
  maxDelay = 100;  // change max back to 100s since we don't want to always wait 100s everytime this test is run
  tmpTimer->setMinTime(minDelay);
  tmpTimer->setMaxTime(maxDelay);
  tmpTimer->start();
  dummyTimer = (int)((minDelay * 2) * 1e6);
  dummyTimer.wait();
  CHECK ( !tmpTimer->isDone() );
  dummyTimer.clear();
  tmpTimer->clear();
  
  getMyProcessJiffies(userModeJiffies, kernelModeJiffies);
  //cout << *userModeJiffies << " " << *kernelModeJiffies << endl;
  getMyProcessJiffies(userModeJiffies, kernelModeJiffies);
  bogoMinstructions = getMyProcessBogoMInstructions();
  //cout << "userModeJiffies="<< *userModeJiffies << ", kernelModeJiffies= " << *kernelModeJiffies << ", bogoMegaInstructions=" << bogoMinstructions << endl;
}

TEST( PPMU_TIMER_Polling )
{
  printf ("\n--- Checkout the Polling functionality of the PPMU_TIMER ---\n");
  getMyProcessJiffies(userModeJiffies, kernelModeJiffies);
  //cout << *userModeJiffies << " " << *kernelModeJiffies << endl;
  getMyProcessJiffies(userModeJiffies, kernelModeJiffies);
  bogoMinstructions = getMyProcessBogoMInstructions();
  //cout << "userModeJiffies="<< *userModeJiffies << ", kernelModeJiffies= " << *kernelModeJiffies << ", bogoMegaInstructions=" << bogoMinstructions << endl;
  PinML Fx1Pins4 = "FourFx1Pins";
  Adapterboard lb = Adapterboard("my_lb");
  AdapterPinInfo lbPinInfo;
  IntM chans;
  SITE site;
  int chan;
  int chanList[1024];
  int numChans = 0;

  utl_IPinML ipinml = UTL_GetInternalPinML(Fx1Pins4);
  ipinml.DisableInvalidPins(); // This filters out any pins with a NULL PinType
  utl_IPinMLIter piter;
  for (utl_IPinMLIter piter = ipinml.Begin(); !piter.End(); ++piter)
        chanList[numChans++] = (*piter).GetResource();

  const utl_IPinML pins = UTL_GetIPinMLFromResources(chanList, numChans);
  
  IntM1D setBusyData(Fx1Pins4.GetNumPins(), 0x3); 
  IntM1D clearBusyData(Fx1Pins4.GetNumPins(), 0x2);
  IntM1D readBusyData(Fx1Pins4.GetNumPins(), 0x1); 
  
  IntM1D readData(Fx1Pins4.GetNumPins());
  float minDelay = 1e-3;
  float maxDelay = 100;
  int remaining = -1;
  LTXC::Cosmos::MicroSecDelay dummyTimer;

  // polling on
  tmpTimer->setMinTime(minDelay);
  tmpTimer->setMaxTime(maxDelay);

  tmpTimer->setPolling(true, &pins, NULL); 
  
  // clear PPBUG, should exit busy loop immediately
  evWrite(PPBUG, Fx1Pins4, clearBusyData);
  dummyTimer = (int)(maxDelay * 1e6);
  remaining = dummyTimer.remaining();
  tmpTimer->start();
  tmpTimer->wait(); // this should return immediately after minDelay is done
  remaining = dummyTimer.remaining();
  CHECK ( remaining >= (int)(minDelay * 1e6) );
  CHECK ( remaining < (int)(maxDelay * 1e6) );
  tmpTimer->clear();
  dummyTimer.clear();

  // set busy on PPBUG, so polling should continue until maxDelay is done
  maxDelay = 100e-3;
  tmpTimer->setMaxTime(maxDelay);
  
  evWrite(PPBUG, Fx1Pins4, setBusyData);
  dummyTimer = (int)((maxDelay + minDelay) * 1e6);
  tmpTimer->start();
  tmpTimer->wait(); // this should return immediately after minDelay is done
  remaining = dummyTimer.remaining();
  CHECK ( remaining <= (minDelay * 1e6) );
  tmpTimer->clear();
  dummyTimer.clear();
  getMyProcessJiffies(userModeJiffies, kernelModeJiffies);
  //cout << *userModeJiffies << " " << *kernelModeJiffies << endl;
  getMyProcessJiffies(userModeJiffies, kernelModeJiffies);
  bogoMinstructions = getMyProcessBogoMInstructions();
  //cout << "userModeJiffies="<< *userModeJiffies << ", kernelModeJiffies= " << *kernelModeJiffies << ", bogoMegaInstructions=" << bogoMinstructions << endl;
}

TEST( HW_Interaction_Pool_Does_Not_Grow )
{
  
}

// this test could get moved to the primitives directory
// added this test after changing /vobs/src/rtts/primitives/tr_read_float.cxx and tr_read_int.cxx
// in SPR 134946
TEST( tr_read_int_variants)
{ // check tr_read_float and tr_read_int to make sure they work with different types of instance
  // i.e. negative channel encoding, positive channel, pgid
  printf ("\n--- tr_read_int variants ---\n");
  int numChannels = 32;
  int testChan = 8; // testChan must be one of the channels in the pin group "FourFx1Pins"
  int tpaNum = 0;
  int errorFlag = 0;
  
  int intActual;
  int intProgrammed = 0x1;
  
  float floatProgrammed = 1.0;
  float floatActual;

  
  // write all channels of peppmufv to 0x0
  for (int i = 0; i < numChannels; i++) {
	tr_write_int(PEPPMUFV, ~i, 0x0, 0x0);
  }
  // write one channel to 0x1
  tr_write_int(PEPPMUFV, ~testChan, intProgrammed, 0x0);
  
  // read the same channel using pos and neg channel encoding and make sure it is 0x1
  intActual = tr_read_int(TPA_0, PEPPMUFV, ~testChan, &errorFlag);
  CHECK (intProgrammed == intActual);
  CHECK (errorFlag == 0);
  intActual = tr_read_int(TPA_0, PEPPMUFV, testChan + EV_MAX_POSSIBLE_PINS, &errorFlag);
  CHECK (intProgrammed == intActual);
  CHECK (errorFlag == 0);
  // read the same channel with a pgid containing only that channel
  
  // read all other channels to make sure they are still 0x0
  for (int i = 0; i < testChan; i++) {
	intActual = tr_read_int(TPA_0, PEPPMUFV, ~i, &errorFlag);
	CHECK (intActual == 0);
	CHECK (errorFlag == 0);
  }
  for (int i = testChan + 1; i < numChannels; i++) {
	intActual = tr_read_int(TPA_0, PEPPMUFV, ~i, &errorFlag);
	CHECK (intActual == 0);	
	CHECK (errorFlag == 0);
  }
  // set testChan back to 0
  // all channels of peppmufv are 0x0
  tr_write_int(PEPPMUFV, ~testChan, 0x0, 0x0);
  
  // turn a PinML into a pgid
  const PinML Fx1Pins4 = "FourFx1Pins";
  EV_Pgid pgidPins = UTL_GetPgidFromPinML(Fx1Pins4);
  XS_VerifyPinGroup (pgidPins);

  // write the pgid to 0x1
  tr_write_int(PEPPMUFV, pgidPins, intProgrammed, 0x0);
  // read the register with the pgid.  since all values are the same, it should read back one value
  intActual = tr_read_int(TPA_0, PEPPMUFV, pgidPins, &errorFlag);
  CHECK (intProgrammed == intActual);
  CHECK (errorFlag == 0);
  
  /*for (int i = 0; i < numChannels; i++) {
	cout << tr_read_int(TPA_0, PEPPMUFV, ~i, &errorFlag) << " ";
  }
  cout << endl;*/
  
  // write one of the channels to 0x0
  tr_write_int(PEPPMUFV, ~testChan, 0x0, 0x0);
  /*for (int i = 0; i < numChannels; i++) {
	cout << tr_read_int(TPA_0, PEPPMUFV, ~i, &errorFlag) << " ";
  }
  cout << endl;*/
  // read the register with the pgid, now it should read back tr_multi_int since they were different
  intActual = tr_read_int(TPA_0, PEPPMUFV, pgidPins, &errorFlag);

  CHECK ( intActual != intProgrammed );
  CHECK (errorFlag == TR_MULTI_INT);

}// repeat above for float values

TEST( tr_read_float_variants)
{ // check tr_read_float and tr_read_int to make sure they work with different types of instance
  // i.e. negative channel encoding, positive channel, pgid
  printf ("\n--- tr_read_float variants ---\n");
  int numChannels = 32;
  int testChan = 8; // testChan must be one of the channels in the pin group "FourFx1Pins"
  int tpaNum = 0;
  //int errorFlag = 0;
  
  float floatActual;
  float floatProgrammed = 1.0;
  
  // write all channels of peppmufv to 0.0 V
  for (int i = 0; i < numChannels; i++) {
	tr_write_float(PEPPMUFV, ~i, 0.0, 0x0);
  }
  // write one channel to 1.0 V
  tr_write_float(PEPPMUFV, ~testChan, floatProgrammed, 0x0);
  
  // read the same channel using pos and neg channel encoding and make sure it is 0x1
  floatActual = tr_read_float(TPA_0, PEPPMUFV, ~testChan );
  CHECK_CLOSE (floatProgrammed, floatActual, 1e-3);
  //CHECK (errorFlag == 0);
  floatActual = tr_read_float(TPA_0, PEPPMUFV, testChan + EV_MAX_POSSIBLE_PINS );
  CHECK_CLOSE (floatProgrammed, floatActual, 1e-3);
  //CHECK (errorFlag == 0);
  // read the same channel with a pgid containing only that channel
  
  // read all other channels to make sure they are still 0.0
  for (int i = 0; i < testChan; i++) {
	floatActual = tr_read_float(TPA_0, PEPPMUFV, ~i );
	CHECK_CLOSE (floatActual, 0.0, 1e-3);
	//CHECK (errorFlag == 0);
  }
  for (int i = testChan + 1; i < numChannels; i++) {
	floatActual = tr_read_float(TPA_0, PEPPMUFV, ~i );
	CHECK_CLOSE (floatActual, 0.0, 1e-3);	
	//CHECK (errorFlag == 0);
  }
  // set testChan back to 0
  // all channels of peppmufv are 0.0V
  tr_write_float(PEPPMUFV, ~testChan, 0x0, 0x0);
  
  // turn a PinML into a pgid
  const PinML Fx1Pins4 = "FourFx1Pins";
  EV_Pgid pgidPins = UTL_GetPgidFromPinML(Fx1Pins4);
  XS_VerifyPinGroup (pgidPins);

  // write the pgid to 1.0 V
  tr_write_float(PEPPMUFV, pgidPins, floatProgrammed, 0x0);
  // read the register with the pgid.  since all values are the same, it should read back one value
  floatActual = tr_read_float(TPA_0, PEPPMUFV, pgidPins );
  CHECK_CLOSE (floatProgrammed, floatActual, 1e-3);
  //CHECK (errorFlag == 0);
  
  /*for (int i = 0; i < numChannels; i++) {
	cout << tr_read_float(TPA_0, PEPPMUFV, ~i ) << " ";
  }
  cout << endl;*/
  
  // write one of the channels to 0.0V
  tr_write_float(PEPPMUFV, ~testChan, 0.0, 0x0);
  /*for (int i = 0; i < numChannels; i++) {
	cout << tr_read_float(TPA_0, PEPPMUFV, ~i ) << " ";
  }
  cout << endl;*/
  // read the register with the pgid, now it should read back tr_multi_float since they were different
  floatActual = tr_read_float(TPA_0, PEPPMUFV, pgidPins );

  CHECK ( floatActual > floatProgrammed + 1e-3 );
  CHECK ( floatActual == TR_MULTI_FLOAT);

}

TEST( evRead_exec_time_One_Site_vs_Four_Sites )
{ // create a utl_IPinMl object with multiple sites
  printf ("\n--- evRead method exec time, one site vs. four sites ---\n");
  PinML Fx1Pins4 = "FourFx1Pins";
  Adapterboard lb = Adapterboard("my_lb");
  AdapterPinInfo lbPinInfo;
  IntM chans;
  SITE firstSite;
  Sites allSites;
  boolean needFirstSite = true;
  int chan;
  int chanList[1024];
  UTL_PinResDef pinResChans[1024];
  for (int i = 0; i < 1024; i++)
	pinResChans[i].Init();
  int numChans = 0;
  
  for (SiteIter site_iter = ActiveSites.Begin(); !site_iter.End(); ++site_iter) {
        SITE site = site_iter.GetValue();
        allSites += site;
        if (needFirstSite) {
          firstSite     = site;
          needFirstSite = false;
        }
  }

  utl_IPinML ipinml = UTL_GetInternalPinML(Fx1Pins4);
  ipinml.DisableInvalidPins(); // This filters out any pins with a NULL PinType
  utl_IPinMLIter piter;
  for (utl_IPinMLIter piter = ipinml.Begin(); !piter.End(); ++piter) {
        int chan = (*piter).GetResource();
	pinResChans[numChans].Res      = chan;
	pinResChans[numChans].Site     = (*piter).GetSite();
	pinResChans[numChans].PinIndex = numChans;

        chanList[numChans++] = chan;
  }

  const utl_IPinML pins = UTL_GetIPinMLFromResources(chanList, numChans);
  const utl_IPinML pinResPins = UTL_GetIPinMLFromResources(pinResChans, numChans);
  
  // create a FloatM1D
  FloatM1D readValues = FloatM1D(pinResPins.GetNumPins());

  int numCalls = 100000;
  double deltaBogoIns = 0;
  int repeatNum = 5;
  /*
  for (int i = 0; i < numCalls; i++) { // spin up the cpu load, so the clock starts going fast.
	evRead(PEPMEM, pins, readValues);
  }
  */
  IntS userModeJiffiesBefore(0);
  IntS userModeJiffiesAfter(0);
  IntS kernelModeJiffiesBefore(0);
  IntS kernelModeJiffiesAfter(0);

  //LTXC::Cosmos::MicroSecDelay dummyTimer;
  //dummyTimer = (int)(60 * 1e6);
  //dummyTimer.wait();
  int evReadOneChanOfFourSites = 0;
  int evReadOneChanOfOneSite = 0;
  float resolution = 0;
  float tolerance = 0;
  float error = 0;
  for (int repeatIndex = 0; repeatIndex < repeatNum; repeatIndex++) {
	getMyProcessJiffies(&userModeJiffiesBefore, &kernelModeJiffiesBefore);
	bogoMinstructions = getMyProcessBogoMInstructions();
	for (int i = 0; i < numCalls; i++) {
	  evRead(PEPMEM, pinResPins, readValues);
	}
	getMyProcessJiffies(&userModeJiffiesAfter, &kernelModeJiffiesAfter);
	deltaBogoIns = (double)(bogoMinstructions * 1e6);
	bogoMinstructions = getMyProcessBogoMInstructions();
	deltaBogoIns = (double)((bogoMinstructions * 1e6) - deltaBogoIns);
	evReadOneChanOfFourSites = (int)(deltaBogoIns / numCalls / pins.GetNumPins());
	cout << numCalls << " 4 site reads takes " << deltaBogoIns / 1e6 << " MInstructions, " << (userModeJiffiesAfter - userModeJiffiesBefore) << " user mode and " << (kernelModeJiffiesAfter - kernelModeJiffiesBefore) << " kernel mode jiffies" << endl;
	
	RunTimeCache::SetActiveSites(firstSite);
	
	getMyProcessJiffies(&userModeJiffiesBefore, &kernelModeJiffiesBefore);
	bogoMinstructions = getMyProcessBogoMInstructions();
	for (int i = 0; i < numCalls; i++) {
	  evRead(PEPMEM, pins, readValues);
	}
	getMyProcessJiffies(&userModeJiffiesAfter, &kernelModeJiffiesAfter);
	deltaBogoIns = bogoMinstructions * 1e6;
	bogoMinstructions = getMyProcessBogoMInstructions();
	deltaBogoIns = (bogoMinstructions * 1e6) - deltaBogoIns;
	evReadOneChanOfOneSite = (int)(deltaBogoIns / numCalls / pins.GetNumPins());
	
	cout << numCalls << " one site reads takes " << deltaBogoIns / 1e6 << " MInstructions, " << (userModeJiffiesAfter - userModeJiffiesBefore) << " user mode and " << (kernelModeJiffiesAfter - kernelModeJiffiesBefore) << " kernel mode jiffies" << endl;
	
	//cout << "one chan one site " << evReadOneChanOfOneSite << " bogo Instructions" << endl;
	resolution = BOGOMIPS * 1000 / numCalls / pins.GetNumPins() * 2 ;
	tolerance = (evReadOneChanOfOneSite * 0.50) + resolution; // changed from 25% to 50%, and added the resolution so this will still work on a very fast machine
	
	cout << "One Chan One  Site  = " << evReadOneChanOfOneSite << " bogo instructions" << endl;
	cout << "One Chan Four Sites = " << evReadOneChanOfFourSites << " bogo instructions" << endl;
	cout << "Allowable range is " << evReadOneChanOfOneSite - tolerance << " to " << evReadOneChanOfOneSite + tolerance << " with a resolution of " << resolution << " bogo instructions" << endl;
	error = abs(evReadOneChanOfFourSites - evReadOneChanOfOneSite);
	cout << "Using " <<  (error / tolerance) * 100 << "% of range, which is " << error / resolution << " of " << tolerance / resolution << " ticks, leaving a margin of  " << (int) ((tolerance / resolution) - (error / resolution)) << " ticks" << endl << endl;
	RunTimeCache::SetActiveSites(allSites);
	if (abs(evReadOneChanOfFourSites - evReadOneChanOfOneSite) < tolerance)
	  break;  // If the test is going to fail, keep trying to see if it will pass.  It it is passing stop now and don't waste the time.
  }
  CHECK_CLOSE( evReadOneChanOfOneSite,  evReadOneChanOfFourSites, tolerance ); // must be within 50% of each other.  Should be even closer.  Why the difference?
}


LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("xs_ppmu_driver_LIB.utso", "xs_ppmu_driver_EUT.uno", PreSetup, PostSetup);

/*  DATA from 5/23/2012 - The percentages over 100.0% caused build fails.  After this, introduced the retry so it will have to fail 5 times in a row in order to cause a build failure.
	
stnelson@ca-stnelson% ./site_performance_extractor.py | grep '^[1-9]..\.'
120.178 1102 152 678 94 U3.0.X.SJ20120413 :  Using 120.178% of range, which is 29.4254 of 24.4848 ticks, leaving a margin of  -4 ticks
107.944 7235 1206 4690 783 U3.0.X.SJ20120425D :  Using 107.944% of range, which is 212.372 of 196.743 ticks, leaving a margin of  -15 ticks
131.08 1383 232 827 138 U3.0.X.SJ20120429 :  Using 131.08% of range, which is 46.4856 of 35.4635 ticks, leaving a margin of  -11 ticks
111.156 1383 231 880 147 UOP.SJ20120520 :  Using 111.156% of range, which is 41.9439 of 37.7343 ticks, leaving a margin of  -4 ticks
132.876 1146 159 677 94 UTLX.SJ20120306 :  Using 132.876% of range, which is 32.5345 of 24.4848 ticks, leaving a margin of  -8 ticks
103.759 1078 178 701 117 UTLX.SJ20120309 :  Using 103.759% of range, which is 31.3884 of 30.2513 ticks, leaving a margin of  -1 ticks
176.848 1330 222 695 116 UTLX.SJ20120514 :  Using 176.848% of range, which is 53.0308 of 29.9866 ticks, leaving a margin of  -23 ticks

stnelson@ca-stnelson% ./site_performance_extractor.py
19.1483 634 99 576 90 HARPOON.SJ20120323 :  Using 19.1483% of range, which is 4.49654 of 23.4827 ticks, leaving a margin of  18 ticks
27.9494 1011 190 884 166 HARPOON.SJ20120406D :  Using 27.9494% of range, which is 11.8727 of 42.4793 ticks, leaving a margin of  30 ticks
32.5296 1132 189 971 162 HARPOON.SJ20120409 :  Using 32.5296% of range, which is 13.4915 of 41.4745 ticks, leaving a margin of  27 ticks
22.0117 5222 871 4702 784 HARPOON.SJ20120409D :  Using 22.0117% of range, which is 43.4131 of 197.227 ticks, leaving a margin of  153 ticks
17.1423 346 72 317 65 HARPOON.SJ20120410 :  Using 17.1423% of range, which is 2.99814 of 17.4898 ticks, leaving a margin of  14 ticks
30.4251 936 175 810 152 HARPOON.SJ20120410D :  Using 30.4251% of range, which is 11.8727 of 39.0226 ticks, leaving a margin of  27 ticks
10.5267 1192 198 1132 190 HARPOON.SJ20120411 :  Using 10.5267% of range, which is 5.076 of 48.2201 ticks, leaving a margin of  43 ticks
20.7596 862 143 778 130 HARPOON.SJ20120413 :  Using 20.7596% of range, which is 6.94611 of 33.4597 ticks, leaving a margin of  26 ticks
14.553 5025 837 4683 781 HARPOON.SJ20120413D :  Using 14.553% of range, which is 28.586 of 196.427 ticks, leaving a margin of  167 ticks
13.3774 336 63 314 58 HARPOON.SJ20120418 :  Using 13.3774% of range, which is 2.10402 of 15.7281 ticks, leaving a margin of  13 ticks
35.2936 942 193 797 166 HARPOON.SJ20120418D :  Using 35.2936% of range, which is 14.9907 of 42.4743 ticks, leaving a margin of  27 ticks
18.0795 384 72 351 66 HARPOON.SJ20120423 :  Using 18.0795% of range, which is 3.15601 of 17.4564 ticks, leaving a margin of  14 ticks
25.6903 1006 189 889 167 HARPOON.SJ20120423D :  Using 25.6903% of range, which is 10.971 of 42.7049 ticks, leaving a margin of  31 ticks
22.2213 317 66 284 59 HARPOON.SJ20120429 :  Using 22.2213% of range, which is 3.49784 of 15.7409 ticks, leaving a margin of  12 ticks
27.5699 931 175 815 152 HARPOON.SJ20120429D :  Using 27.5699% of range, which is 10.8207 of 39.248 ticks, leaving a margin of  28 ticks
24.6903 314 58 277 52 HARPOON.SJ20120501 :  Using 24.6903% of range, which is 3.45661 of 13.9998 ticks, leaving a margin of  10 ticks
26.2293 2293 358 2024 316 HARPOON.SJ20120501D :  Using 26.2293% of range, which is 20.9838 of 80.0016 ticks, leaving a margin of  59 ticks
16.5385 649 116 598 106 HARPOON.SJ20120502 :  Using 16.5385% of range, which is 4.57939 of 27.6892 ticks, leaving a margin of  23 ticks
7.52816 7211 1202 6948 1160 HARPOON.SJ20120502D :  Using 7.52816% of range, which is 21.905 of 290.974 ticks, leaving a margin of  269 ticks
24.7771 916 153 1048 175 HARPOON.SJ20120504 :  Using 24.7771% of range, which is 11.0861 of 44.7432 ticks, leaving a margin of  33 ticks
25.6919 2002 358 1772 316 HARPOON.SJ20120504D :  Using 25.6919% of range, which is 20.6072 of 80.2091 ticks, leaving a margin of  59 ticks
14.9109 1707 285 1587 265 HARPOON.SJ20120506 :  Using 14.9109% of range, which is 10.0184 of 67.1886 ticks, leaving a margin of  57 ticks
10.9059 5546 923 5258 877 HARPOON.SJ20120506D :  Using 10.9059% of range, which is 24.0442 of 220.471 ticks, leaving a margin of  196 ticks
3.94993 851 139 868 145 HARPOON.SJ20120508 :  Using 3.94993% of range, which is 1.46937 of 37.2 ticks, leaving a margin of  35 ticks
9.45036 5402 896 5157 861 HARPOON.SJ20120508D :  Using 9.45036% of range, which is 20.4376 of 216.263 ticks, leaving a margin of  195 ticks
22.2213 317 66 284 59 HARPOON.SJ20120509 :  Using 22.2213% of range, which is 3.49784 of 15.7409 ticks, leaving a margin of  12 ticks
29.5411 937 176 814 152 HARPOON.SJ20120509D :  Using 29.5411% of range, which is 11.5721 of 39.1729 ticks, leaving a margin of  27 ticks
21.344 311 58 279 52 HARPOON.SJ20120510 :  Using 21.344% of range, which is 2.98371 of 13.9791 ticks, leaving a margin of  10 ticks
25.6782 1091 205 964 181 HARPOON.SJ20120510D :  Using 25.6782% of range, which is 11.8727 of 46.2365 ticks, leaving a margin of  34 ticks
17.68 314 59 287 54 HARPOON.SJ20120512 :  Using 17.68% of range, which is 2.55485 of 14.4506 ticks, leaving a margin of  11 ticks
26.3025 1081 203 952 179 HARPOON.SJ20120512D :  Using 26.3025% of range, which is 12.0229 of 45.7102 ticks, leaving a margin of  33 ticks
22.0177 749 116 673 105 HARPOON.SJ20120515 :  Using 22.0177% of range, which is 5.99538 of 27.2298 ticks, leaving a margin of  21 ticks
28.8736 1120 208 976 182 HARPOON.SJ20120515D :  Using 28.8736% of range, which is 13.4267 of 46.5016 ticks, leaving a margin of  33 ticks
56.2417 1143 191 887 148 HARPOON.SJ20120516 :  Using 56.2417% of range, which is 21.3727 of 38.0014 ticks, leaving a margin of  16 ticks
15.6244 312 65 288 59 HARPOON.SJ20120517 :  Using 15.6244% of range, which is 2.49845 of 15.9907 ticks, leaving a margin of  13 ticks
27.5073 2370 370 2081 325 HARPOON.SJ20120517D :  Using 27.5073% of range, which is 22.6076 of 82.1875 ticks, leaving a margin of  59 ticks
10.8254 5624 939 5948 992 HARPOON.SJ20120518D :  Using 10.8254% of range, which is 26.9805 of 249.234 ticks, leaving a margin of  222 ticks
15.8411 672 105 622 97 HARPOON.SJ20120522 :  Using 15.8411% of range, which is 3.99692 of 25.2313 ticks, leaving a margin of  21 ticks
32.7481 937 196 802 167 HARPOON.SJ20120522D :  Using 32.7481% of range, which is 13.9913 of 42.7242 ticks, leaving a margin of  28 ticks
28.2483 1013 189 885 165 MPT.SJ20120504D :  Using 28.2483% of range, which is 11.9348 of 42.2498 ticks, leaving a margin of  30 ticks
11.2022 1425 238 1348 225 MPT.SJ20120506 :  Using 11.2022% of range, which is 6.41122 of 57.2317 ticks, leaving a margin of  50 ticks
29.7903 2344 365 2037 318 MPT.SJ20120507D :  Using 29.7903% of range, which is 23.9815 of 80.5013 ticks, leaving a margin of  56 ticks
17.4438 378 71 346 65 MPT.SJ20120513 :  Using 17.4438% of range, which is 3.00576 of 17.2311 ticks, leaving a margin of  14 ticks
17.6859 2338 363 2146 335 U3.0.B1.3.SJ20120207D :  Using 17.6859% of range, which is 14.9885 of 84.748 ticks, leaving a margin of  69 ticks
3.80783 5372 897 5271 880 U3.0.B1.3.SJ20120208D :  Using 3.80783% of range, which is 8.41474 of 220.985 ticks, leaving a margin of  212 ticks
21.8742 322 67 288 59 U3.0.B1.3.SJ20120216 :  Using 21.8742% of range, which is 3.49784 of 15.9907 ticks, leaving a margin of  12 ticks
14.7364 628 98 583 91 U3.0.B1.3.SJ20120224 :  Using 14.7364% of range, which is 3.49731 of 23.7325 ticks, leaving a margin of  20 ticks
20.2014 673 105 608 95 U3.0.X.SJ20120327 :  Using 20.2014% of range, which is 4.99615 of 24.7317 ticks, leaving a margin of  19 ticks
17.4438 378 71 346 65 U3.0.X.SJ20120406 :  Using 17.4438% of range, which is 3.00571 of 17.2308 ticks, leaving a margin of  14 ticks
31.2923 4 reads one reads U3.0.X.SJ20120406D :  Using 31.2923% of range, which is 12.023 of 38.4215 ticks, leaving a margin of  26 ticks
16.4213 380 71 349 65 U3.0.X.SJ20120409 :  Using 16.4213% of range, which is 2.83453 of 17.2612 ticks, leaving a margin of  14 ticks
25.826 2325 362 2056 321 U3.0.X.SJ20120409D :  Using 25.826% of range, which is 20.9838 of 81.2507 ticks, leaving a margin of  60 ticks
16.2875 383 72 352 66 U3.0.X.SJ20120412 :  Using 16.2875% of range, which is 2.85544 of 17.5315 ticks, leaving a margin of  14 ticks
29.8933 1001 188 868 163 U3.0.X.SJ20120412D :  Using 29.8933% of range, which is 12.4737 of 41.7274 ticks, leaving a margin of  29 ticks
120.178 1102 152 678 94 U3.0.X.SJ20120413 :  Using 120.178% of range, which is 29.4254 of 24.4848 ticks, leaving a margin of  -4 ticks
22.1551 6091 1017 6852 1144 U3.0.X.SJ20120413D :  Using 22.1551% of range, which is 63.5781 of 286.968 ticks, leaving a margin of  223 ticks
18.9422 1234 200 1126 184 U3.0.X.SJ20120416 :  Using 18.9422% of range, which is 9.0834 of 47.9531 ticks, leaving a margin of  38 ticks
76.9291 6468 1079 4665 778 U3.0.X.SJ20120416D :  Using 76.9291% of range, which is 150.544 of 195.692 ticks, leaving a margin of  45 ticks
19.2858 343 64 311 58 U3.0.X.SJ20120417 :  Using 19.2858% of range, which is 2.98371 of 15.471 ticks, leaving a margin of  12 ticks
28.3001 2286 357 1999 312 U3.0.X.SJ20120417D :  Using 28.3001% of range, which is 22.3578 of 79.0024 ticks, leaving a margin of  56 ticks
18.5953 748 124 683 114 U3.0.X.SJ20120418 :  Using 18.5953% of range, which is 5.47674 of 29.4524 ticks, leaving a margin of  23 ticks
64.7245 6881 1148 5192 866 U3.0.X.SJ20120418D :  Using 64.7245% of range, which is 140.926 of 217.732 ticks, leaving a margin of  76 ticks
19.1106 346 65 314 59 U3.0.X.SJ20120419 :  Using 19.1106% of range, which is 3.00574 of 15.7281 ticks, leaving a margin of  12 ticks
31.7059 868 162 746 139 U3.0.X.SJ20120419D :  Using 31.7059% of range, which is 11.3381 of 35.7602 ticks, leaving a margin of  24 ticks
83.7616 1402 234 982 164 U3.0.X.SJ20120420 :  Using 83.7616% of range, which is 35.1313 of 41.942 ticks, leaving a margin of  6 ticks
57.9547 6372 1064 4935 824 U3.0.X.SJ20120420D :  Using 57.9547% of range, which is 119.954 of 206.979 ticks, leaving a margin of  87 ticks
15.9619 350 73 322 67 U3.0.X.SJ20120422 :  Using 15.9619% of range, which is 2.83158 of 17.7396 ticks, leaving a margin of  14 ticks
27.1077 2280 356 2005 313 U3.0.X.SJ20120422D :  Using 27.1077% of range, which is 21.4834 of 79.2522 ticks, leaving a margin of  57 ticks
51.7081 915 127 721 98 U3.0.X.SJ20120423 :  Using 51.7081% of range, which is 13.4357 of 25.9838 ticks, leaving a margin of  12 ticks
9.62668 5726 956 5462 912 U3.0.X.SJ20120423D :  Using 9.62668% of range, which is 22.0386 of 228.932 ticks, leaving a margin of  206 ticks
19.3885 341 64 309 58 U3.0.X.SJ20120424 :  Using 19.3885% of range, which is 3.00573 of 15.5026 ticks, leaving a margin of  12 ticks
29.4766 889 167 772 145 U3.0.X.SJ20120424D :  Using 29.4766% of range, which is 10.9708 of 37.2188 ticks, leaving a margin of  26 ticks
16.9294 1182 163 1087 151 U3.0.X.SJ20120425 :  Using 16.9294% of range, which is 6.5513 of 38.6977 ticks, leaving a margin of  32 ticks
107.944 7235 1206 4690 783 U3.0.X.SJ20120425D :  Using 107.944% of range, which is 212.372 of 196.743 ticks, leaving a margin of  -15 ticks
15.5108 335 63 309 58 U3.0.X.SJ20120426 :  Using 15.5108% of range, which is 2.40458 of 15.5026 ticks, leaving a margin of  13 ticks
33.5145 905 170 772 145 U3.0.X.SJ20120426D :  Using 33.5145% of range, which is 12.4737 of 37.2188 ticks, leaving a margin of  24 ticks
15.6064 569 78 526 73 U3.0.X.SJ20120427 :  Using 15.6064% of range, which is 2.99806 of 19.2104 ticks, leaving a margin of  16 ticks
9.84336 5224 722 4978 687 U3.0.X.SJ20120427D :  Using 9.84336% of range, which is 17.1 of 173.721 ticks, leaving a margin of  156 ticks
131.08 1383 232 827 138 U3.0.X.SJ20120429 :  Using 131.08% of range, which is 46.4856 of 35.4635 ticks, leaving a margin of  -11 ticks
33.7187 900 168 767 144 U3.0.X.SJ20120429D :  Using 33.7187% of range, which is 12.4739 of 36.9939 ticks, leaving a margin of  24 ticks
18.128 569 79 519 72 U3.0.X.SJ20120430 :  Using 18.128% of range, which is 3.44221 of 18.9883 ticks, leaving a margin of  15 ticks
49.044 6016 835 4827 670 U3.0.X.SJ20120430D :  Using 49.044% of range, which is 82.613 of 168.447 ticks, leaving a margin of  85 ticks
51.3388 1480 247 1174 196 U3.0.X.SJ20120501 :  Using 51.3388% of range, which is 25.6472 of 49.9567 ticks, leaving a margin of  24 ticks
14.7791 5301 881 4935 822 U3.0.X.SJ20120501D :  Using 14.7791% of range, which is 30.5897 of 206.979 ticks, leaving a margin of  176 ticks
20.212 312 65 283 59 U3.0.X.SJ20120502 :  Using 20.212% of range, which is 3.16471 of 15.6576 ticks, leaving a margin of  12 ticks
26.4888 2287 356 2017 315 U3.0.X.SJ20120502D :  Using 26.4888% of range, which is 21.1087 of 79.6894 ticks, leaving a margin of  58 ticks
18.4281 754 126 689 115 U3.0.X.SJ20120503 :  Using 18.4281% of range, which is 5.47674 of 29.7195 ticks, leaving a margin of  24 ticks
10.3632 7252 1210 6894 1150 U3.0.X.SJ20120503D :  Using 10.3632% of range, which is 29.9218 of 288.73 ticks, leaving a margin of  258 ticks
24.299 319 59 282 53 U3.0.X.SJ20120504 :  Using 24.299% of range, which is 3.4566 of 14.2253 ticks, leaving a margin of  10 ticks
31.4602 970 202 836 174 U3.0.X.SJ20120504D :  Using 31.4602% of range, which is 13.9913 of 44.4731 ticks, leaving a margin of  30 ticks
21.1296 314 59 282 53 U3.0.X.SJ20120507 :  Using 21.1296% of range, which is 3.00573 of 14.2252 ticks, leaving a margin of  11 ticks
34.1944 900 169 766 144 U3.0.X.SJ20120507D :  Using 34.1944% of range, which is 12.624 of 36.9182 ticks, leaving a margin of  24 ticks
17.8566 311 58 284 53 U3.0.X.SJ20120508 :  Using 17.8566% of range, which is 2.53615 of 14.2029 ticks, leaving a margin of  11 ticks
30.2248 2267 354 1966 307 U3.0.X.SJ20120508D :  Using 30.2248% of range, which is 23.4819 of 77.6909 ticks, leaving a margin of  54 ticks
94.5169 1563 217 1052 146 U3.0.X.SJ20120509 :  Using 94.5169% of range, which is 35.4214 of 37.4763 ticks, leaving a margin of  2 ticks
39.6412 5529 923 4611 768 U3.0.X.SJ20120509D :  Using 39.6412% of range, which is 76.6675 of 193.403 ticks, leaving a margin of  116 ticks
15.8421 1372 230 1270 212 U3.0.X.SJ20120510 :  Using 15.8421% of range, which is 8.54906 of 53.9641 ticks, leaving a margin of  45 ticks
14.6842 5187 866 5599 935 U3.0.X.SJ20120510D :  Using 14.6842% of range, which is 34.4635 of 234.697 ticks, leaving a margin of  200 ticks
22.9159 660 103 589 92 U3.0.X.SJ20120511 :  Using 22.9159% of range, which is 5.49577 of 23.9823 ticks, leaving a margin of  18 ticks
32.012 931 174 799 150 U3.0.X.SJ20120511D :  Using 32.012% of range, which is 12.3236 of 38.4967 ticks, leaving a margin of  26 ticks
74.7869 988 163 713 119 U3.0.X.SJ20120514 :  Using 74.7869% of range, which is 22.9735 of 30.7187 ticks, leaving a margin of  7 ticks
27.1745 1984 355 1744 312 U3.0.X.SJ20120514D :  Using 27.1745% of range, which is 21.4659 of 78.9927 ticks, leaving a margin of  57 ticks
17.9602 309 58 282 53 U3.0.X.SJ20120515 :  Using 17.9602% of range, which is 2.55487 of 14.2252 ticks, leaving a margin of  11 ticks
33.3781 942 176 804 151 U3.0.X.SJ20120515D :  Using 33.3781% of range, which is 12.9246 of 38.7217 ticks, leaving a margin of  25 ticks
21.7815 692 108 621 97 U3.0.X.SJ20120516 :  Using 21.7815% of range, which is 5.49577 of 25.2313 ticks, leaving a margin of  19 ticks
27.4191 2003 275 1758 244 U3.0.X.SJ20120516D :  Using 27.4191% of range, which is 16.989 of 61.9605 ticks, leaving a margin of  44 ticks
11.2977 785 131 742 123 U3.0.X.SJ20120517 :  Using 11.2977% of range, which is 3.60664 of 31.9236 ticks, leaving a margin of  28 ticks
16.2422 5408 903 5001 835 U3.0.X.SJ20120517D :  Using 16.2422% of range, which is 34.0627 of 209.717 ticks, leaving a margin of  175 ticks
7.92055 647 101 621 96 U3.0.X.SJ20120518 :  Using 7.92055% of range, which is 1.99846 of 25.2313 ticks, leaving a margin of  23 ticks
28.9745 979 184 852 160 U3.0.X.SJ20120518D :  Using 28.9745% of range, which is 11.8727 of 40.9764 ticks, leaving a margin of  29 ticks
16.9037 308 58 282 53 U3.0.X.SJ20120519 :  Using 16.9037% of range, which is 2.40458 of 14.2252 ticks, leaving a margin of  11 ticks
29.7626 980 184 851 160 U3.0.X.SJ20120519D :  Using 29.7626% of range, which is 12.1731 of 40.9008 ticks, leaving a margin of  28 ticks
7.45384 778 130 749 124 U3.0.X.SJ20120520 :  Using 7.45384% of range, which is 2.40443 of 32.2576 ticks, leaving a margin of  29 ticks
27.9336 985 185 862 162 U3.0.X.SJ20120520D :  Using 27.9336% of range, which is 11.5722 of 41.4274 ticks, leaving a margin of  29 ticks
12.1208 647 101 609 95 U3.0.X.SJ20120521 :  Using 12.1208% of range, which is 2.99769 of 24.7317 ticks, leaving a margin of  21 ticks
25.4111 1945 268 1722 238 U3.0.X.SJ20120521D :  Using 25.4111% of range, which is 15.4344 of 60.739 ticks, leaving a margin of  45 ticks
15.8361 5451 910 5049 843 U32BIT.SJ20120314D :  Using 15.8361% of range, which is 33.5254 of 211.703 ticks, leaving a margin of  178 ticks
32.2137 936 176 804 151 U32BIT.SJ20120330D :  Using 32.2137% of range, which is 12.4737 of 38.7217 ticks, leaving a margin of  26 ticks
28.1537 1017 190 889 167 UDIG.SJ20120509D :  Using 28.1537% of range, which is 12.0228 of 42.7042 ticks, leaving a margin of  30 ticks
27.2356 6624 1105 5828 973 UHSIO2.SJ20120228D :  Using 27.2356% of range, which is 66.5166 of 244.226 ticks, leaving a margin of  177 ticks
31.0757 943 177 814 153 UHSIO2.SJ20120403D :  Using 31.0757% of range, which is 12.1733 of 39.1731 ticks, leaving a margin of  26 ticks
6.79 5576 932 5773 964 UHSIO2.SJ20120416D :  Using 6.79% of range, which is 16.4303 of 241.977 ticks, leaving a margin of  225 ticks
30.275 990 186 857 161 UHSIO2.SJ20120418D :  Using 30.275% of range, which is 12.4739 of 41.202 ticks, leaving a margin of  28 ticks
6.17316 5648 778 5829 802 UHSIO2.SJ20120419D :  Using 6.17316% of range, which is 12.5474 of 203.258 ticks, leaving a margin of  190 ticks
26.0006 1967 351 1739 311 UHSIO2.SJ20120421D :  Using 26.0006% of range, which is 20.4641 of 78.7065 ticks, leaving a margin of  58 ticks
7.21769 5995 1000 5785 966 UHSIO2.SJ20120423D :  Using 7.21769% of range, which is 17.4989 of 242.445 ticks, leaving a margin of  224 ticks
28.4563 2248 350 1966 306 UHSIO2.SJ20120424D :  Using 28.4563% of range, which is 22.108 of 77.6909 ticks, leaving a margin of  55 ticks
34.0177 2254 352 1922 300 UHSIO2.SJ20120426D :  Using 34.0177% of range, which is 25.8551 of 76.0047 ticks, leaving a margin of  50 ticks
37.5108 6755 1121 5684 933 UHSIO2.SJ20120427D :  Using 37.5108% of range, which is 89.3643 of 238.236 ticks, leaving a margin of  148 ticks
15.9376 5504 917 5096 850 UHSIO2.SJ20120430D :  Using 15.9376% of range, which is 34.0626 of 213.724 ticks, leaving a margin of  179 ticks
30.4583 948 178 820 154 UHSIO2.SJ20120501D :  Using 30.4583% of range, which is 12.0228 of 39.4731 ticks, leaving a margin of  27 ticks
26.1073 2261 353 1998 311 UHSIO2.SJ20120504D :  Using 26.1073% of range, which is 20.6091 of 78.94 ticks, leaving a margin of  58 ticks
30.4259 1022 192 884 166 UHSIO2.SJ20120507D :  Using 30.4259% of range, which is 12.9247 of 42.4793 ticks, leaving a margin of  29 ticks
16.7289 5097 851 4701 784 UHSIO2.SJ20120508D :  Using 16.7289% of range, which is 32.9911 of 197.21 ticks, leaving a margin of  164 ticks
23.8893 5660 945 5054 843 UHSIO2.SJ20120509D :  Using 23.8893% of range, which is 50.6266 of 211.922 ticks, leaving a margin of  161 ticks
29.8188 2001 358 1739 310 UHSIO2.SJ20120516D :  Using 29.8188% of range, which is 23.4694 of 78.7065 ticks, leaving a margin of  55 ticks
29.0561 1027 193 894 168 UHSIO2.SJ20120517D :  Using 29.0561% of range, which is 12.4738 of 42.9299 ticks, leaving a margin of  30 ticks
16.0252 6038 1006 5588 930 UOP.SJ20120210D :  Using 16.0252% of range, which is 37.5324 of 234.208 ticks, leaving a margin of  196 ticks
27.4722 975 203 855 178 UOP.SJ20120214D :  Using 27.4722% of range, which is 12.4923 of 45.4725 ticks, leaving a margin of  32 ticks
18.2904 571 101 520 93 UOP.SJ20120216 :  Using 18.2904% of range, which is 4.43628 of 24.2547 ticks, leaving a margin of  19 ticks
19.507 357 67 324 61 UOP.SJ20120217 :  Using 19.507% of range, which is 3.15603 of 16.179 ticks, leaving a margin of  13 ticks
17.7537 5447 757 5000 694 UOP.SJ20120223D :  Using 17.7537% of range, which is 30.9799 of 174.499 ticks, leaving a margin of  143 ticks
12.1349 6019 1005 5672 947 UOP.SJ20120224D :  Using 12.1349% of range, which is 28.8531 of 237.769 ticks, leaving a margin of  208 ticks
26.3941 2280 356 2012 314 UOP.SJ20120228D :  Using 26.3941% of range, which is 20.9838 of 79.502 ticks, leaving a margin of  58 ticks
29.0354 6073 1012 5300 885 UOP.SJ20120303D :  Using 29.0354% of range, which is 64.5186 of 222.207 ticks, leaving a margin of  157 ticks
29.811 2013 360 1750 313 UOP.SJ20120313D :  Using 29.811% of range, which is 23.6125 of 79.2073 ticks, leaving a margin of  55 ticks
42.2293 5750 960 4743 792 UOP.SJ20120314D :  Using 42.2293% of range, which is 84.0214 of 198.965 ticks, leaving a margin of  114 ticks
25.7007 2293 358 2030 317 UOP.SJ20120315D :  Using 25.7007% of range, which is 20.6091 of 80.189 ticks, leaving a margin of  59 ticks
23.1973 5349 893 4791 800 UOP.SJ20120320D :  Using 23.1973% of range, which is 46.6151 of 200.951 ticks, leaving a margin of  154 ticks
11.1743 5022 696 4755 656 UOP.SJ20120322D :  Using 11.1743% of range, which is 18.5436 of 165.949 ticks, leaving a margin of  147 ticks
21.0565 5066 843 4582 762 UOP.SJ20120326D :  Using 21.0565% of range, which is 40.4745 of 192.219 ticks, leaving a margin of  151 ticks
29.6109 5828 806 5073 702 UOP.SJ20120401D :  Using 29.6109% of range, which is 52.4105 of 176.997 ticks, leaving a margin of  124 ticks
27.3675 666 104 583 91 UOP.SJ20120409 :  Using 27.3675% of range, which is 6.495 of 23.7325 ticks, leaving a margin of  17 ticks
29.5157 963 181 836 157 UOP.SJ20120409D :  Using 29.5157% of range, which is 11.8727 of 40.225 ticks, leaving a margin of  28 ticks
20.3331 827 138 748 124 UOP.SJ20120410 :  Using 20.3331% of range, which is 6.54539 of 32.1908 ticks, leaving a margin of  25 ticks
9.56374 5587 933 5330 889 UOP.SJ20120410D :  Using 9.56374% of range, which is 21.3727 of 223.476 ticks, leaving a margin of  202 ticks
19.5244 641 100 582 91 UOP.SJ20120411 :  Using 19.5244% of range, which is 4.62144 of 23.67 ticks, leaving a margin of  19 ticks
32.6818 970 181 831 155 UOP.SJ20120411D :  Using 32.6818% of range, which is 12.9791 of 39.7136 ticks, leaving a margin of  26 ticks
18.6412 373 70 340 64 UOP.SJ20120412 :  Using 18.6412% of range, which is 3.15604 of 16.9305 ticks, leaving a margin of  13 ticks
11.9341 4995 833 5312 886 UOP.SJ20120412D :  Using 11.9341% of range, which is 26.5823 of 222.742 ticks, leaving a margin of  196 ticks
13.2943 562 77 526 73 UOP.SJ20120413 :  Using 13.2943% of range, which is 2.5539 of 19.2104 ticks, leaving a margin of  16 ticks
27.9218 2222 347 1947 304 UOP.SJ20120413D :  Using 27.9218% of range, which is 21.4834 of 76.9415 ticks, leaving a margin of  55 ticks
12.2445 641 100 602 94 UOP.SJ20120414 :  Using 12.2445% of range, which is 2.99769 of 24.4819 ticks, leaving a margin of  21 ticks
34.831 985 204 836 173 UOP.SJ20120414D :  Using 34.831% of range, which is 15.4904 of 44.4731 ticks, leaving a margin of  28 ticks
14.0361 564 101 526 94 UOP.SJ20120416 :  Using 14.0361% of range, which is 3.43454 of 24.4694 ticks, leaving a margin of  21 ticks
95.9109 6923 1147 4671 780 UOP.SJ20120416D :  Using 95.9109% of range, which is 187.945 of 195.958 ticks, leaving a margin of  8 ticks
17.0537 647 101 595 93 UOP.SJ20120417 :  Using 17.0537% of range, which is 4.12182 of 24.1697 ticks, leaving a margin of  20 ticks
29.5411 937 175 814 153 UOP.SJ20120417D :  Using 29.5411% of range, which is 11.5721 of 39.173 ticks, leaving a margin of  27 ticks
68.1458 947 157 700 117 UOP.SJ20120418 :  Using 68.1458% of range, which is 20.5712 of 30.1871 ticks, leaving a margin of  9 ticks
18.7464 5839 975 5336 889 UOP.SJ20120418D :  Using 18.7464% of range, which is 41.9438 of 223.743 ticks, leaving a margin of  181 ticks
19.3826 380 78 345 72 UOP.SJ20120419 :  Using 19.3826% of range, which is 3.6644 of 18.9056 ticks, leaving a margin of  15 ticks
28.7547 2254 352 1967 307 UOP.SJ20120419D :  Using 28.7547% of range, which is 22.3578 of 77.7534 ticks, leaving a margin of  55 ticks
94.9751 1150 192 772 129 UOP.SJ20120420 :  Using 94.9751% of range, which is 31.5246 of 33.1925 ticks, leaving a margin of  1 ticks
50.4443 6522 1089 5204 869 UOP.SJ20120420D :  Using 50.4443% of range, which is 110.069 of 218.2 ticks, leaving a margin of  108 ticks
32.3222 711 110 609 95 UOP.SJ20120421 :  Using 32.3222% of range, which is 7.99384 of 24.7317 ticks, leaving a margin of  16 ticks
28.5238 2176 299 1902 264 UOP.SJ20120421D :  Using 28.5238% of range, which is 19.0987 of 66.9572 ticks, leaving a margin of  47 ticks
18.6758 410 77 373 70 UOP.SJ20120422 :  Using 18.6758% of range, which is 3.45657 of 18.5083 ticks, leaving a margin of  15 ticks
30.5962 1065 200 920 172 UOP.SJ20120422D :  Using 30.5962% of range, which is 13.5258 of 44.2075 ticks, leaving a margin of  30 ticks
38.2641 723 113 602 94 UOP.SJ20120423 :  Using 38.2641% of range, which is 9.36778 of 24.4819 ticks, leaving a margin of  15 ticks
26.1236 2104 291 1859 258 UOP.SJ20120423D :  Using 26.1236% of range, which is 17.1 of 65.4582 ticks, leaving a margin of  48 ticks
26.1585 436 82 383 72 UOP.SJ20120424 :  Using 26.1585% of range, which is 4.9595 of 18.9594 ticks, leaving a margin of  13 ticks
0.38137 5839 975 5851 975 UOP.SJ20120424D :  Using 0.38137% of range, which is 0.935055 of 245.183 ticks, leaving a margin of  244 ticks
38.2641 723 111 602 95 UOP.SJ20120425 :  Using 38.2641% of range, which is 9.36778 of 24.4819 ticks, leaving a margin of  15 ticks
30.1757 2168 301 1881 259 UOP.SJ20120425D :  Using 30.1757% of range, which is 19.987 of 66.2355 ticks, leaving a margin of  46 ticks
4.28316 1659 277 1695 283 UOP.SJ20120426 :  Using 4.28316% of range, which is 3.07232 of 71.7303 ticks, leaving a margin of  68 ticks
35.8496 1022 192 863 162 UOP.SJ20120426D :  Using 35.8496% of range, which is 14.8785 of 41.5026 ticks, leaving a margin of  26 ticks
21.8265 419 78 375 70 UOP.SJ20120427 :  Using 21.8265% of range, which is 4.02801 of 18.4547 ticks, leaving a margin of  14 ticks
25.2992 2383 372 2113 329 UOP.SJ20120427D :  Using 25.2992% of range, which is 21.1087 of 83.4365 ticks, leaving a margin of  62 ticks
19.2533 416 78 378 71 UOP.SJ20120428 :  Using 19.2533% of range, which is 3.60689 of 18.7339 ticks, leaving a margin of  15 ticks
30.3252 2466 385 2139 333 UOP.SJ20120428D :  Using 30.3252% of range, which is 25.6053 of 84.4357 ticks, leaving a margin of  58 ticks
40.4028 736 115 609 94 UOP.SJ20120430 :  Using 40.4028% of range, which is 9.9923 of 24.7317 ticks, leaving a margin of  14 ticks
36.7877 1051 196 884 165 UOP.SJ20120430D :  Using 36.7877% of range, which is 15.5153 of 42.1752 ticks, leaving a margin of  26 ticks
25.0009 1330 222 1180 197 UOP.SJ20120501 :  Using 25.0009% of range, which is 12.5564 of 50.2238 ticks, leaving a margin of  37 ticks
58.1303 6911 1153 5349 891 UOP.SJ20120501D :  Using 58.1303% of range, which is 130.373 of 224.278 ticks, leaving a margin of  93 ticks
18.2392 362 68 330 61 UOP.SJ20120502 :  Using 18.2392% of range, which is 3.00574 of 16.4796 ticks, leaving a margin of  13 ticks
34.6039 1097 203 932 175 UOP.SJ20120502D :  Using 34.6039% of range, which is 15.4794 of 44.7331 ticks, leaving a margin of  29 ticks
37.3876 832 139 1030 171 UOP.SJ20120503 :  Using 37.3876% of range, which is 16.4302 of 43.9456 ticks, leaving a margin of  27 ticks
35.8994 5959 993 5048 841 UOP.SJ20120503D :  Using 35.8994% of range, which is 76.0066 of 211.721 ticks, leaving a margin of  135 ticks
19.7718 335 63 303 57 UOP.SJ20120504 :  Using 19.7718% of range, which is 3.00571 of 15.202 ticks, leaving a margin of  12 ticks
31.7939 1076 201 926 174 UOP.SJ20120504D :  Using 31.7939% of range, which is 14.1269 of 44.4328 ticks, leaving a margin of  30 ticks
21.8612 1503 251 1353 226 UOP.SJ20120505 :  Using 21.8612% of range, which is 12.5565 of 57.4373 ticks, leaving a margin of  44 ticks
29.5764 1060 199 921 173 UOP.SJ20120505D :  Using 29.5764% of range, which is 13.075 of 44.2077 ticks, leaving a margin of  31 ticks
10.2659 857 119 814 112 UOP.SJ20120506 :  Using 10.2659% of range, which is 2.99805 of 29.2039 ticks, leaving a margin of  26 ticks
31.6845 2183 300 1881 260 UOP.SJ20120506D :  Using 31.6845% of range, which is 20.9864 of 66.2355 ticks, leaving a margin of  45 ticks
19.7037 372 70 336 63 UOP.SJ20120507 :  Using 19.7037% of range, which is 3.30633 of 16.7802 ticks, leaving a margin of  13 ticks
36.9901 5923 956 4994 829 UOP.SJ20120507D :  Using 36.9901% of range, which is 77.476 of 209.451 ticks, leaving a margin of  131 ticks
20.3263 378 71 341 64 UOP.SJ20120508 :  Using 20.3263% of range, which is 3.45661 of 17.0056 ticks, leaving a margin of  13 ticks
26.8024 2466 385 2172 339 UOP.SJ20120508D :  Using 26.8024% of range, which is 22.9823 of 85.7472 ticks, leaving a margin of  62 ticks
22.2215 612 85 548 75 UOP.SJ20120509 :  Using 22.2215% of range, which is 4.44156 of 19.9877 ticks, leaving a margin of  15 ticks
29.8831 2498 390 2171 338 UOP.SJ20120509D :  Using 29.8831% of range, which is 25.6053 of 85.6848 ticks, leaving a margin of  60 ticks
0 1042 174 1042 173 UOP.SJ20120510 :  Using 0% of range, which is 0 of 44.4799 ticks, leaving a margin of  44 ticks
18.4583 6570 1077 7241 1208 UOP.SJ20120510D :  Using 18.4583% of range, which is 55.9697 of 303.223 ticks, leaving a margin of  247 ticks
24.5766 330 62 292 55 UOP.SJ20120511 :  Using 24.5766% of range, which is 3.60689 of 14.6761 ticks, leaving a margin of  11 ticks
34.1704 1100 229 936 195 UOP.SJ20120511D :  Using 34.1704% of range, which is 16.9895 of 49.7199 ticks, leaving a margin of  32 ticks
23.3976 613 85 547 75 UOP.SJ20120514 :  Using 23.3976% of range, which is 4.66364 of 19.9322 ticks, leaving a margin of  15 ticks
81.5372 7414 1029 5259 729 UOP.SJ20120514D :  Using 81.5372% of range, which is 149.569 of 183.437 ticks, leaving a margin of  33 ticks
19.1106 346 65 314 59 UOP.SJ20120515 :  Using 19.1106% of range, which is 3.00576 of 15.7282 ticks, leaving a margin of  12 ticks
21.3406 6001 1001 5420 904 UOP.SJ20120515D :  Using 21.3406% of range, which is 48.4893 of 227.217 ticks, leaving a margin of  178 ticks
29.0828 357 67 309 58 UOP.SJ20120516 :  Using 29.0828% of range, which is 4.50862 of 15.5027 ticks, leaving a margin of  10 ticks
42.1343 944 176 777 145 UOP.SJ20120516D :  Using 42.1343% of range, which is 15.6645 of 37.1775 ticks, leaving a margin of  21 ticks
26.3629 610 109 536 95 UOP.SJ20120517 :  Using 26.3629% of range, which is 6.58287 of 24.9702 ticks, leaving a margin of  18 ticks
16.495 6025 1005 5564 929 UOP.SJ20120517D :  Using 16.495% of range, which is 38.4707 of 233.227 ticks, leaving a margin of  194 ticks
24.6296 346 72 307 64 UOP.SJ20120518 :  Using 24.6296% of range, which is 4.16409 of 16.9068 ticks, leaving a margin of  12 ticks
34.3896 1027 192 873 164 UOP.SJ20120518D :  Using 34.3896% of range, which is 14.4275 of 41.9532 ticks, leaving a margin of  27 ticks
111.156 1383 231 880 147 UOP.SJ20120520 :  Using 111.156% of range, which is 41.9439 of 37.7343 ticks, leaving a margin of  -4 ticks
20.3014 5828 972 5288 883 UOP.SJ20120520D :  Using 20.3014% of range, which is 45.0162 of 221.74 ticks, leaving a margin of  176 ticks
24.5972 359 67 317 59 UOP.SJ20120521 :  Using 24.5972% of range, which is 3.87882 of 15.7694 ticks, leaving a margin of  11 ticks
36.592 942 177 793 149 UOP.SJ20120521D :  Using 36.592% of range, which is 13.9767 of 38.1961 ticks, leaving a margin of  24 ticks
17.1759 303 57 277 52 UOPBI.SJ20120204 :  Using 17.1759% of range, which is 2.40459 of 13.9998 ticks, leaving a margin of  11 ticks
27.6065 1075 203 942 178 UOPBI.SJ20120204D :  Using 27.6065% of range, which is 12.4738 of 45.1844 ticks, leaving a margin of  32 ticks
18.7494 647 101 589 92 UOPBI.SJ20120205 :  Using 18.7494% of range, which is 4.4965 of 23.9821 ticks, leaving a margin of  19 ticks
15.0488 2261 353 2101 328 UTL.SJ20120212D :  Using 15.0488% of range, which is 12.4893 of 82.9924 ticks, leaving a margin of  70 ticks
10.1007 641 98 608 93 UTL.SJ20120223 :  Using 10.1007% of range, which is 2.49808 of 24.7318 ticks, leaving a margin of  22 ticks
16.6661 641 100 589 92 UTL.SJ20120410 :  Using 16.6661% of range, which is 3.99693 of 23.9823 ticks, leaving a margin of  19 ticks
27.7381 2287 356 2005 313 UTL.SJ20120410D :  Using 27.7381% of range, which is 21.9812 of 79.2456 ticks, leaving a margin of  57 ticks
16.8416 634 99 583 91 UTL.SJ20120429 :  Using 16.8416% of range, which is 3.99693 of 23.7325 ticks, leaving a margin of  19 ticks
29.4632 2268 354 1973 308 UTL.SJ20120429D :  Using 29.4632% of range, which is 22.9804 of 77.9967 ticks, leaving a margin of  55 ticks
16.8416 634 99 583 91 UTL.SJ20120430 :  Using 16.8416% of range, which is 3.99693 of 23.7325 ticks, leaving a margin of  19 ticks
33.2526 2299 359 1967 307 UTL.SJ20120430D :  Using 33.2526% of range, which is 25.8529 of 77.7469 ticks, leaving a margin of  51 ticks
16.8416 634 99 583 91 UTL.SJ20120507 :  Using 16.8416% of range, which is 3.99693 of 23.7325 ticks, leaving a margin of  19 ticks
31.2846 2293 357 1980 309 UTL.SJ20120507D :  Using 31.2846% of range, which is 24.4791 of 78.2465 ticks, leaving a margin of  53 ticks
18.9468 641 100 583 91 UTL.SJ20120508 :  Using 18.9468% of range, which is 4.49654 of 23.7325 ticks, leaving a margin of  19 ticks
30.1038 2274 355 1973 307 UTL.SJ20120508D :  Using 30.1038% of range, which is 23.4799 of 77.9967 ticks, leaving a margin of  54 ticks
16.6661 641 100 589 92 UTL.SJ20120511 :  Using 16.6661% of range, which is 3.99693 of 23.9823 ticks, leaving a margin of  19 ticks
29.2757 2280 356 1986 309 UTL.SJ20120511D :  Using 29.2757% of range, which is 22.9804 of 78.4963 ticks, leaving a margin of  55 ticks
21.6352 647 101 582 91 UTL.SJ20120521 :  Using 21.6352% of range, which is 5.12106 of 23.6701 ticks, leaving a margin of  18 ticks
26.4409 2332 364 2056 321 UTL.SJ20120521D :  Using 26.4409% of range, which is 21.4816 of 81.2439 ticks, leaving a margin of  59 ticks
132.876 1146 159 677 94 UTLX.SJ20120306 :  Using 132.876% of range, which is 32.5345 of 24.4848 ticks, leaving a margin of  -8 ticks
103.759 1078 178 701 117 UTLX.SJ20120309 :  Using 103.759% of range, which is 31.3884 of 30.2513 ticks, leaving a margin of  -1 ticks
21.1296 314 59 282 53 UTLX.SJ20120311 :  Using 21.1296% of range, which is 3.00574 of 14.2253 ticks, leaving a margin of  11 ticks
15.3841 576 80 534 73 UTLX.SJ20120312 :  Using 15.3841% of range, which is 2.99805 of 19.488 ticks, leaving a margin of  16 ticks
30.9388 985 205 850 177 UTLX.SJ20120323D :  Using 30.9388% of range, which is 13.9913 of 45.2226 ticks, leaving a margin of  31 ticks
27.718 1990 356 1744 312 UTLX.SJ20120324D :  Using 27.718% of range, which is 21.8952 of 78.9927 ticks, leaving a margin of  57 ticks
23.9743 5562 772 4964 682 UTLX.SJ20120329D :  Using 23.9743% of range, which is 41.5287 of 173.222 ticks, leaving a margin of  131 ticks
29.1347 974 183 847 159 UTLX.SJ20120331D :  Using 29.1347% of range, which is 11.8727 of 40.7509 ticks, leaving a margin of  28 ticks
21.6209 562 78 504 70 UTLX.SJ20120409 :  Using 21.6209% of range, which is 3.9974 of 18.4886 ticks, leaving a margin of  14 ticks
17.6958 5641 774 5180 712 UTLX.SJ20120409D :  Using 17.6958% of range, which is 31.9793 of 180.717 ticks, leaving a margin of  148 ticks
8.14142 1204 201 1156 193 UTLX.SJ20120410 :  Using 8.14142% of range, which is 4.00738 of 49.2221 ticks, leaving a margin of  45 ticks
29.1807 985 185 857 161 UTLX.SJ20120410D :  Using 29.1807% of range, which is 12.023 of 41.202 ticks, leaving a margin of  29 ticks
18.3426 562 78 512 71 UTLX.SJ20120411 :  Using 18.3426% of range, which is 3.44221 of 18.7662 ticks, leaving a margin of  15 ticks
20.6 5677 785 5144 710 UTLX.SJ20120411D :  Using 20.6% of range, which is 36.9761 of 179.496 ticks, leaving a margin of  142 ticks
17.5346 336 63 308 58 UTLX.SJ20120412 :  Using 17.5346% of range, which is 2.70517 of 15.4275 ticks, leaving a margin of  12 ticks
30.3367 966 200 836 174 UTLX.SJ20120412D :  Using 30.3367% of range, which is 13.4917 of 44.4731 ticks, leaving a margin of  30 ticks
14.3294 553 99 515 92 UTLX.SJ20120413 :  Using 14.3294% of range, which is 3.43454 of 23.9685 ticks, leaving a margin of  20 ticks
15.1188 5851 975 5438 907 UTLX.SJ20120413D :  Using 15.1188% of range, which is 34.4634 of 227.951 ticks, leaving a margin of  193 ticks
23.4326 330 62 293 55 UTLX.SJ20120414 :  Using 23.4326% of range, which is 3.45661 of 14.7513 ticks, leaving a margin of  11 ticks
32.0793 987 184 847 158 UTLX.SJ20120414D :  Using 32.0793% of range, which is 12.9791 of 40.4596 ticks, leaving a margin of  27 ticks
18.7494 647 101 589 91 UTLX.SJ20120419 :  Using 18.7494% of range, which is 4.49654 of 23.9823 ticks, leaving a margin of  19 ticks
27.1389 2075 284 1823 249 UTLX.SJ20120419D :  Using 27.1389% of range, which is 17.4332 of 64.2368 ticks, leaving a margin of  46 ticks
17.3197 320 60 293 55 UTLX.SJ20120420 :  Using 17.3197% of range, which is 2.55489 of 14.7513 ticks, leaving a margin of  12 ticks
29.2256 996 187 867 163 UTLX.SJ20120420D :  Using 29.2256% of range, which is 12.1732 of 41.6525 ticks, leaving a margin of  29 ticks
6.46965 1146 159 1110 154 UTLX.SJ20120421 :  Using 6.46965% of range, which is 2.5539 of 39.475 ticks, leaving a margin of  36 ticks
8.98946 5966 996 5708 954 UTLX.SJ20120421D :  Using 8.98946% of range, which is 21.5043 of 239.217 ticks, leaving a margin of  217 ticks
23.2853 576 101 514 92 UTLX.SJ20120423 :  Using 23.2853% of range, which is 5.58113 of 23.9685 ticks, leaving a margin of  18 ticks
16.53 6096 1009 5630 939 UTLX.SJ20120423D :  Using 16.53% of range, which is 39.005 of 235.965 ticks, leaving a margin of  196 ticks
16.3009 319 60 293 55 UTLX.SJ20120424 :  Using 16.3009% of range, which is 2.40459 of 14.7513 ticks, leaving a margin of  12 ticks
19.2088 913 189 831 171 UTLX.SJ20120424D :  Using 19.2088% of range, which is 8.49474 of 44.2233 ticks, leaving a margin of  35 ticks
20.6504 576 103 520 93 UTLX.SJ20120425 :  Using 20.6504% of range, which is 5.0087 of 24.2547 ticks, leaving a margin of  19 ticks
19.8818 5923 989 5384 898 UTLX.SJ20120425D :  Using 19.8818% of range, which is 44.8825 of 225.746 ticks, leaving a margin of  180 ticks
22.7616 324 60 288 54 UTLX.SJ20120426 :  Using 22.7616% of range, which is 3.30631 of 14.5258 ticks, leaving a margin of  11 ticks
22.0927 898 187 807 168 UTLX.SJ20120426D :  Using 22.0927% of range, which is 9.49413 of 42.974 ticks, leaving a margin of  33 ticks
56.6445 1383 229 1072 179 UTLX.SJ20120427 :  Using 56.6445% of range, which is 25.912 of 45.745 ticks, leaving a margin of  19 ticks
34.1651 2007 359 1711 306 UTLX.SJ20120427D :  Using 34.1651% of range, which is 26.4746 of 77.4901 ticks, leaving a margin of  51 ticks
19.3573 324 61 293 55 UTLX.SJ20120429 :  Using 19.3573% of range, which is 2.85544 of 14.7512 ticks, leaving a margin of  11 ticks
18.9859 958 180 873 163 UTLX.SJ20120429D :  Using 18.9859% of range, which is 7.96513 of 41.9528 ticks, leaving a margin of  33 ticks
28.2528 1282 214 1120 187 UTLX.SJ20120430 :  Using 28.2528% of range, which is 13.4903 of 47.7485 ticks, leaving a margin of  34 ticks
33.0916 2029 363 1739 311 UTLX.SJ20120430D :  Using 33.0916% of range, which is 26.0453 of 78.7065 ticks, leaving a margin of  52 ticks
19.3574 324 61 293 55 UTLX.SJ20120501 :  Using 19.3574% of range, which is 2.85547 of 14.7513 ticks, leaving a margin of  11 ticks
31.3991 947 178 815 153 UTLX.SJ20120501D :  Using 31.3991% of range, which is 12.3235 of 39.2479 ticks, leaving a margin of  26 ticks
21.84 320 60 287 54 UTLX.SJ20120502 :  Using 21.84% of range, which is 3.15603 of 14.4507 ticks, leaving a margin of  11 ticks
37.941 992 185 831 155 UTLX.SJ20120502D :  Using 37.941% of range, which is 15.0677 of 39.7136 ticks, leaving a margin of  24 ticks
21.5045 325 61 292 55 UTLX.SJ20120503 :  Using 21.5045% of range, which is 3.15604 of 14.6762 ticks, leaving a margin of  11 ticks
37.3657 1027 193 862 162 UTLX.SJ20120503D :  Using 37.3657% of range, which is 15.4795 of 41.427 ticks, leaving a margin of  25 ticks
16.6661 640 100 589 92 UTLX.SJ20120504 :  Using 16.6661% of range, which is 3.99692 of 23.9823 ticks, leaving a margin of  19 ticks
30.4259 1022 192 884 166 UTLX.SJ20120504D :  Using 30.4259% of range, which is 12.9247 of 42.4793 ticks, leaving a margin of  29 ticks
19.3573 324 61 293 55 UTLX.SJ20120507 :  Using 19.3573% of range, which is 2.85545 of 14.7513 ticks, leaving a margin of  11 ticks
21.5051 971 201 874 182 UTLX.SJ20120507D :  Using 21.5051% of range, which is 9.99382 of 46.4719 ticks, leaving a margin of  36 ticks
16.4217 562 76 518 71 UTLX.SJ20120508 :  Using 16.4217% of range, which is 3.10909 of 18.9328 ticks, leaving a margin of  15 ticks
8.0664 5584 775 5367 743 UTLX.SJ20120508D :  Using 8.0664% of range, which is 15.1013 of 187.212 ticks, leaving a margin of  172 ticks
18.5088 564 100 515 91 UTLX.SJ20120509 :  Using 18.5088% of range, which is 4.43628 of 23.9685 ticks, leaving a margin of  19 ticks
31.7788 6139 1015 5294 882 UTLX.SJ20120509D :  Using 31.7788% of range, which is 70.5297 of 221.939 ticks, leaving a margin of  151 ticks
23.4326 330 62 293 55 UTLX.SJ20120510 :  Using 23.4326% of range, which is 3.45662 of 14.7513 ticks, leaving a margin of  11 ticks
27.6669 1032 194 905 170 UTLX.SJ20120510D :  Using 27.6669% of range, which is 12.0229 of 43.4559 ticks, leaving a margin of  31 ticks
20.9574 333 62 300 56 UTLX.SJ20120511 :  Using 20.9574% of range, which is 3.1329 of 14.9488 ticks, leaving a margin of  11 ticks
38.4304 2357 368 1973 308 UTLX.SJ20120511D :  Using 38.4304% of range, which is 29.9769 of 78.0032 ticks, leaving a margin of  48 ticks
176.848 1330 222 695 116 UTLX.SJ20120514 :  Using 176.848% of range, which is 53.0308 of 29.9866 ticks, leaving a margin of  -23 ticks
9.56789 6145 1025 5863 976 UTLX.SJ20120514D :  Using 9.56789% of range, which is 23.51 of 245.717 ticks, leaving a margin of  222 ticks
16.3009 319 60 293 55 UTLX.SJ20120515 :  Using 16.3009% of range, which is 2.40459 of 14.7513 ticks, leaving a margin of  12 ticks
20.1056 980 203 889 185 UTLX.SJ20120515D :  Using 20.1056% of range, which is 9.49413 of 47.2214 ticks, leaving a margin of  37 ticks
22.0517 901 124 1016 140 UTLX.SJ20120516 :  Using 22.0517% of range, which is 7.9948 of 36.2549 ticks, leaving a margin of  28 ticks
3.08177 6008 1003 6103 1017 UTLX.SJ20120516D :  Using 3.08177% of range, which is 7.88046 of 255.712 ticks, leaving a margin of  247 ticks
25.3174 970 162 1114 186 UTLX.SJ20120517 :  Using 25.3174% of range, which is 12.0221 of 47.4856 ticks, leaving a margin of  35 ticks
23.3022 332 62 295 55 UTLX.SJ20120518 :  Using 23.3022% of range, which is 3.43127 of 14.7251 ticks, leaving a margin of  11 ticks
29.1829 2287 356 1992 311 UTLX.SJ20120518D :  Using 29.1829% of range, which is 22.9823 of 78.7526 ticks, leaving a margin of  55 ticks
41.5577 1311 182 1081 150 UTLX.SJ20120521 :  Using 41.5577% of range, which is 15.9896 of 38.4756 ticks, leaving a margin of  22 ticks
16.8991 5953 992 5487 916 UTLX.SJ20120521D :  Using 16.8991% of range, which is 38.868 of 230.001 ticks, leaving a margin of  191 ticks
26.3253 2097 374 1851 331 UTL_from_HARPOON_dbg_May17 :  Using 26.3253% of range, which is 22.0383 of 83.7151 ticks, leaving a margin of  61 ticks
31.3768 1996 354 1722 308 UXD3.SJ20111221D :  Using 31.3768% of range, which is 24.4711 of 77.9909 ticks, leaving a margin of  53 ticks
12.5352 569 79 533 73 UXD3.SJ20111230 :  Using 12.5352% of range, which is 2.44286 of 19.488 ticks, leaving a margin of  17 ticks
38.8923 5908 819 4942 686 UXD3.SJ20111230D :  Using 38.8923% of range, which is 67.0677 of 172.445 ticks, leaving a margin of  105 ticks
23.7261 6192 1025 5534 919 UXD3.SJ20120103D :  Using 23.7261% of range, which is 55.0344 of 231.958 ticks, leaving a margin of  176 ticks
18.9468 640 100 583 92 UXD3.SJ20120104 :  Using 18.9468% of range, which is 4.49653 of 23.7325 ticks, leaving a margin of  19 ticks
47.834 1395 226 1120 187 UXD3.SJ20120105 :  Using 47.834% of range, which is 22.842 of 47.7527 ticks, leaving a margin of  24 ticks
25.6127 1297 178 1146 159 UXD3.SJ20120106 :  Using 25.6127% of range, which is 10.4377 of 40.752 ticks, leaving a margin of  30 ticks
7.64422 5019 838 4833 803 UXD3.SJ20120123D :  Using 7.64422% of range, which is 15.4952 of 202.704 ticks, leaving a margin of  187 ticks
15.2992 1510 270 1400 251 UXD3.SJ20120124 :  Using 15.2992% of range, which is 9.75848 of 63.7843 ticks, leaving a margin of  54 ticks
43.3629 5213 932 4281 767 UXD3.SJ20120125D :  Using 43.3629% of range, which is 83.6646 of 192.941 ticks, leaving a margin of  109 ticks
14.4325 640 100 596 93 UXD3.SJ20120127 :  Using 14.4325% of range, which is 3.49731 of 24.2321 ticks, leaving a margin of  20 ticks
0 1096 183 1096 183 UXD3.SJ20120209 :  Using 0% of range, which is 0 of 46.7509 ticks, leaving a margin of  46 ticks
32.8633 5917 988 5079 848 UXD3.SJ20120214D :  Using 32.8633% of range, which is 69.9956 of 212.99 ticks, leaving a margin of  142 ticks
28.074 1967 352 1722 307 UXD3.SJ20120221D :  Using 28.074% of range, which is 21.8952 of 77.9909 ticks, leaving a margin of  56 ticks
4.64533 1245 208 1216 202 UXD3.SJ20120223 :  Using 4.64533% of range, which is 2.40443 of 51.7601 ticks, leaving a margin of  49 ticks
15.3841 555 77 512 71 UXD3.SJ20120301 :  Using 15.3841% of range, which is 2.88701 of 18.7662 ticks, leaving a margin of  15 ticks
21.8619 889 167 799 150 UXD3.SJ20120307D :  Using 21.8619% of range, which is 8.41607 of 38.4966 ticks, leaving a margin of  30 ticks
19.3368 559 100 508 91 UXD3.SJ20120315 :  Using 19.3368% of range, which is 4.57939 of 23.6823 ticks, leaving a margin of  19 ticks
16.0117 432 81 399 75 UXD3.SJ20120319 :  Using 16.0117% of range, which is 3.15601 of 19.7106 ticks, leaving a margin of  16 ticks
26.9369 910 171 799 150 UXD3.SJ20120322D :  Using 26.9369% of range, which is 10.3697 of 38.4962 ticks, leaving a margin of  28 ticks
8.79906 880 146 923 152 UXD3.SJ20120405 :  Using 8.79906% of range, which is 3.47306 of 39.4708 ticks, leaving a margin of  35 ticks
82.7194 1443 241 1013 168 UXD3.SJ20120409 :  Using 82.7194% of range, which is 35.7961 of 43.2741 ticks, leaving a margin of  7 ticks
28.7289 1979 354 1727 309 UXD3.SJ20120409D :  Using 28.7289% of range, which is 22.4676 of 78.2056 ticks, leaving a margin of  55 ticks
25.3555 320 59 282 53 UXD3.SJ20120410 :  Using 25.3555% of range, which is 3.60687 of 14.2252 ticks, leaving a margin of  10 ticks
24.7549 953 179 846 159 UXD3.SJ20120410D :  Using 24.7549% of range, which is 10.0691 of 40.6754 ticks, leaving a margin of  30 ticks
27.9857 1934 346 1694 302 UXD3.SJ20120411D :  Using 27.9857% of range, which is 21.4659 of 76.703 ticks, leaving a margin of  55 ticks
21.0519 647 100 583 91 UXD3.SJ20120412 :  Using 21.0519% of range, which is 4.99615 of 23.7325 ticks, leaving a margin of  18 ticks
31.4986 932 175 803 151 UXD3.SJ20120412D :  Using 31.4986% of range, which is 12.1733 of 38.647 ticks, leaving a margin of  26 ticks
21.1296 314 59 282 53 UXD3.SJ20120416 :  Using 21.1296% of range, which is 3.00576 of 14.2253 ticks, leaving a margin of  11 ticks
16.5539 314 59 288 54 UXD3.SJ20120418 :  Using 16.5539% of range, which is 2.40458 of 14.5258 ticks, leaving a margin of  12 ticks
31.0102 969 182 836 157 UXD3.SJ20120418D :  Using 31.0102% of range, which is 12.4737 of 40.2245 ticks, leaving a margin of  27 ticks
70.6675 1312 219 964 161 UXD3.SJ20120419 :  Using 70.6675% of range, which is 29.1176 of 41.2036 ticks, leaving a margin of  12 ticks
36.652 2013 359 1699 304 UXD3.SJ20120419D :  Using 36.652% of range, which is 28.1918 of 76.9176 ticks, leaving a margin of  48 ticks
21.84 320 60 287 54 UXD3.SJ20120420 :  Using 21.84% of range, which is 3.156 of 14.4506 ticks, leaving a margin of  11 ticks
31.3203 878 165 756 142 UXD3.SJ20120420D :  Using 31.3203% of range, which is 11.4218 of 36.4677 ticks, leaving a margin of  25 ticks
21.84 320 60 287 54 UXD3.SJ20120422 :  Using 21.84% of range, which is 3.15603 of 14.4507 ticks, leaving a margin of  11 ticks
32.7865 933 174 799 149 UXD3.SJ20120422D :  Using 32.7865% of range, which is 12.5316 of 38.2218 ticks, leaving a margin of  25 ticks
17.68 315 59 287 54 UXD3.SJ20120424 :  Using 17.68% of range, which is 2.55488 of 14.4507 ticks, leaving a margin of  11 ticks
21.6658 928 174 836 155 UXD3.SJ20120424D :  Using 21.6658% of range, which is 8.65276 of 39.9374 ticks, leaving a margin of  31 ticks
57.3413 1772 295 1372 229 UXD3.SJ20120425 :  Using 57.3413% of range, which is 33.3948 of 58.2387 ticks, leaving a margin of  24 ticks
4.58216 5049 843 4935 824 UXD3.SJ20120425D :  Using 4.58216% of range, which is 9.48412 of 206.979 ticks, leaving a margin of  197 ticks
19.6578 319 60 288 54 UXD3.SJ20120426 :  Using 19.6578% of range, which is 2.85546 of 14.5259 ticks, leaving a margin of  11 ticks
28.756 998 186 869 162 UXD3.SJ20120426D :  Using 28.756% of range, which is 11.9348 of 41.5039 ticks, leaving a margin of  29 ticks
12.1024 1042 174 982 164 UXD3.SJ20120427 :  Using 12.1024% of range, which is 5.07601 of 41.942 ticks, leaving a margin of  36 ticks
22.0567 5695 951 5127 856 UXD3.SJ20120427D :  Using 22.0567% of range, which is 47.4207 of 214.994 ticks, leaving a margin of  167 ticks
28.9392 976 164 851 142 UXD3.SJ20120430 :  Using 28.9392% of range, which is 10.5528 of 36.4653 ticks, leaving a margin of  25 ticks
9.6331 5827 972 5558 928 UXD3.SJ20120430D :  Using 9.6331% of range, which is 22.4413 of 232.96 ticks, leaving a margin of  210 ticks
24.5766 330 62 292 55 UXD3.SJ20120501 :  Using 24.5766% of range, which is 3.60689 of 14.6761 ticks, leaving a margin of  11 ticks
27.7774 966 201 845 176 UXD3.SJ20120501D :  Using 27.7774% of range, which is 12.4923 of 44.9728 ticks, leaving a margin of  32 ticks
14.9995 591 81 548 76 UXD3.SJ20120502 :  Using 14.9995% of range, which is 2.99806 of 19.9877 ticks, leaving a margin of  16 ticks
11.3357 5072 704 4799 666 UXD3.SJ20120502D :  Using 11.3357% of range, which is 18.9877 of 167.503 ticks, leaving a margin of  148 ticks
20.6121 606 83 547 76 UXD3.SJ20120504 :  Using 20.6121% of range, which is 4.10845 of 19.9322 ticks, leaving a margin of  15 ticks
9.75435 4755 658 4532 627 UXD3.SJ20120504D :  Using 9.75435% of range, which is 15.4344 of 158.231 ticks, leaving a margin of  142 ticks
19.2648 598 107 543 97 UXD3.SJ20120506 :  Using 19.2648% of range, which is 4.8656 of 25.2564 ticks, leaving a margin of  20 ticks
19.8752 5606 936 5096 851 UXD3.SJ20120506D :  Using 19.8752% of range, which is 42.4781 of 213.724 ticks, leaving a margin of  171 ticks
17.4169 598 107 548 98 UXD3.SJ20120508 :  Using 17.4169% of range, which is 4.43628 of 25.4711 ticks, leaving a margin of  21 ticks
21.3791 5576 930 5036 837 UXD3.SJ20120508D :  Using 21.3791% of range, which is 45.1497 of 211.186 ticks, leaving a margin of  166 ticks
12.1553 898 149 845 141 UXD3.SJ20120509 :  Using 12.1553% of range, which is 4.40811 of 36.2649 ticks, leaving a margin of  31 ticks
2.61034 5193 865 5126 856 UXD3.SJ20120509D :  Using 2.61034% of range, which is 5.61033 of 214.927 ticks, leaving a margin of  209 ticks
19.6577 319 60 288 54 UXD3.SJ20120510 :  Using 19.6577% of range, which is 2.85543 of 14.5257 ticks, leaving a margin of  11 ticks
23.8997 968 182 863 161 UXD3.SJ20120510D :  Using 23.8997% of range, which is 9.91894 of 41.5023 ticks, leaving a margin of  31 ticks
17.2217 598 83 548 76 UXD3.SJ20120511 :  Using 17.2217% of range, which is 3.44221 of 19.9877 ticks, leaving a margin of  16 ticks
18.0322 5273 727 4835 668 UXD3.SJ20120511D :  Using 18.0322% of range, which is 30.4247 of 168.724 ticks, leaving a margin of  138 ticks
6.45193 898 148 869 145 UXD3.SJ20120514 :  Using 6.45193% of range, which is 2.40442 of 37.2667 ticks, leaving a margin of  34 ticks
17.854 5678 948 5210 870 UXD3.SJ20120514D :  Using 17.854% of range, which is 39.0052 of 218.467 ticks, leaving a margin of  179 ticks
19.9994 679 105 615 96 UXD3.SJ20120515 :  Using 19.9994% of range, which is 4.99615 of 24.9815 ticks, leaving a margin of  19 ticks
32.0273 942 177 809 152 UXD3.SJ20120515D :  Using 32.0273% of range, which is 12.4738 of 38.9475 ticks, leaving a margin of  26 ticks
57.8622 1210 202 934 154 UXD3.SJ20120516 :  Using 57.8622% of range, which is 23.1091 of 39.9382 ticks, leaving a margin of  16 ticks
25.5816 5875 981 5205 868 UXD3.SJ20120516D :  Using 25.5816% of range, which is 55.8362 of 218.267 ticks, leaving a margin of  162 ticks
14.8347 598 83 555 77 UXD3.SJ20120518 :  Using 14.8347% of range, which is 2.99806 of 20.2098 ticks, leaving a margin of  17 ticks
12.2243 5360 741 5051 698 UXD3.SJ20120518D :  Using 12.2243% of range, which is 21.5416 of 176.219 ticks, leaving a margin of  154 ticks
15.7314 593 106 548 98 UXD3.SJ20120521 :  Using 15.7314% of range, which is 4.00696 of 25.4711 ticks, leaving a margin of  21 ticks
13.1812 5204 868 4881 815 UXD3.SJ20120521D :  Using 13.1812% of range, which is 26.9829 of 204.708 ticks, leaving a margin of  177 ticks
38.5631 1059 198 884 166 UXD3_AM.SJ20111222D :  Using 38.5631% of range, which is 16.3813 of 42.4792 ticks, leaving a margin of  26 ticks
23.2175 964 180 862 161 UXD3_AM.SJ20111229D :  Using 23.2175% of range, which is 9.61837 of 41.4272 ticks, leaving a margin of  31 ticks
21.3649 958 179 863 162 UXD3_AM.SJ20120111D :  Using 21.3649% of range, which is 8.86693 of 41.5023 ticks, leaving a margin of  32 ticks
22.9798 958 180 857 161 UXD3_AM.SJ20120120D :  Using 22.9798% of range, which is 9.46808 of 41.2018 ticks, leaving a margin of  31 ticks
33.7845 1043 196 889 167 UXD3_AM.SJ20120126D :  Using 33.7845% of range, which is 14.4275 of 42.7046 ticks, leaving a margin of  28 ticks
33.9226 1006 189 857 160 UXD3_AM.SJ20120217D :  Using 33.9226% of range, which is 13.9767 of 41.2018 ticks, leaving a margin of  27 ticks
26.6274 974 183 857 161 UXD3_AM.SJ20120224D :  Using 26.6274% of range, which is 10.9709 of 41.2018 ticks, leaving a margin of  30 ticks
27.5209 984 185 863 162 UXD3_AM.SJ20120228D :  Using 27.5209% of range, which is 11.4218 of 41.5023 ticks, leaving a margin of  30 ticks
33.9958 1081 203 921 173 UXD3_AM.SJ20120302D :  Using 33.9958% of range, which is 15.0287 of 44.2075 ticks, leaving a margin of  29 ticks
26.7421 1064 200 937 176 UXD3_AM.SJ20120315D :  Using 26.7421% of range, which is 12.023 of 44.9589 ticks, leaving a margin of  32 ticks
32.263 1097 207 942 177 UXD3_AM.SJ20120317D :  Using 32.263% of range, which is 14.5778 of 45.1844 ticks, leaving a margin of  30 ticks
27.098 1012 190 889 167 UXD3_AM.SJ20120410D :  Using 27.098% of range, which is 11.5721 of 42.7046 ticks, leaving a margin of  31 ticks
29.5738 1011 190 878 165 UXD3_AM.SJ20120411D :  Using 29.5738% of range, which is 12.4738 of 42.1786 ticks, leaving a margin of  29 ticks
31.6201 964 181 830 156 UXD3_AM.SJ20120412D :  Using 31.6201% of range, which is 12.6241 of 39.9243 ticks, leaving a margin of  27 ticks
34.0628 980 184 835 157 UXD3_AM.SJ20120413D :  Using 34.0628% of range, which is 13.6761 of 40.1497 ticks, leaving a margin of  26 ticks
34.7092 921 173 782 147 UXD3_AM.SJ20120417D :  Using 34.7092% of range, which is 13.075 of 37.67 ticks, leaving a margin of  24 ticks
35.2237 899 169 761 143 UXD3_AM.SJ20120418D :  Using 35.2237% of range, which is 12.9247 of 36.6931 ticks, leaving a margin of  23 ticks
32.5661 894 168 766 144 UXD3_AM.SJ20120419D :  Using 32.5661% of range, which is 12.023 of 36.9186 ticks, leaving a margin of  24 ticks
34.0032 883 166 751 141 UXD3_AM.SJ20120420D :  Using 34.0032% of range, which is 12.3235 of 36.2423 ticks, leaving a margin of  23 ticks
23.4027 911 171 814 153 UXD3_UOP_rebase.SJ20120116D :  Using 23.4027% of range, which is 9.1675 of 39.1729 ticks, leaving a margin of  30 ticks
20.1026 2046 364 1856 332 UXD3_UOP_rebase.SJ20120224D :  Using 20.1026% of range, which is 16.8865 of 84.0016 ticks, leaving a margin of  67 ticks
26.0653 2102 377 1856 332 UXD3_UOP_rebase.SJ20120321D :  Using 26.0653% of range, which is 21.8953 of 84.0016 ticks, leaving a margin of  62 ticks
26.9659 1004 195 882 171 UXD3_UOP_rebase.SJ20120413D :  Using 26.9659% of range, which is 11.9928 of 44.4738 ticks, leaving a margin of  32 ticks
34.4095 928 183 790 156 UXD3_UOP_rebase.SJ20120420D :  Using 34.4095% of range, which is 13.7285 of 39.8975 ticks, leaving a margin of  26 ticks
27.5669 2313 358 2029 314 amartiro_HARPOON_141008.May18 :  Using 27.5669% of range, which is 21.9187 of 79.511 ticks, leaving a margin of  57 ticks
30.5898 2351 366 2036 318 armkhach_UTLX_142191-Apr2205 :  Using 30.5898% of range, which is 24.6061 of 80.4389 ticks, leaving a margin of  55 ticks
34.6392 2370 368 2017 314 armkhach_UTLX_142191-Apr2301 :  Using 34.6392% of range, which is 27.6038 of 79.6895 ticks, leaving a margin of  52 ticks
30.1587 1036 277 898 240 asawaya_U3.0.X_142557_May10 :  Using 30.1587% of range, which is 18.4622 of 61.2169 ticks, leaving a margin of  42 ticks
23.7432 317 85 283 75 asawaya_U3.0.X_142682_May16 :  Using 23.7432% of range, which is 4.72289 of 19.8916 ticks, leaving a margin of  15 ticks
30.4028 1040 276 902 240 asawaya_U3.0.X_142911_May21 :  Using 30.4028% of range, which is 18.6769 of 61.4317 ticks, leaving a margin of  42 ticks
18.5561 653 101 596 93 athongkh_U30X.SJ20120409_141158 :  Using 18.5561% of range, which is 4.49653 of 24.2321 ticks, leaving a margin of  19 ticks
24.9986 280 50 247 44 athongkh_U30X.SJ20120430_142406 :  Using 24.9986% of range, which is 2.99804 of 11.9928 ticks, leaving a margin of  8 ticks
24.5601 286 51 252 45 athongkh_U30X.SJ20120517_141700 :  Using 24.5601% of range, which is 2.99802 of 12.2069 ticks, leaving a margin of  9 ticks
19.4275 285 51 258 46 athongkh_U30X.SJ20120518_141700 :  Using 19.4275% of range, which is 2.42697 of 12.4924 ticks, leaving a margin of  10 ticks
11.9996 654 101 615 95 athongkh_U30X.SJ20120520_142829 :  Using 11.9996% of range, which is 2.9977 of 24.9816 ticks, leaving a margin of  21 ticks
15.7532 986 175 913 163 athongkh_UTLX.SJ20120520D_142707 :  Using 15.7532% of range, which is 6.56709 of 41.6874 ticks, leaving a margin of  35 ticks
6.45948 2481 380 2403 369 brinaldo_UTLX_141429 :  Using 6.45948% of range, which is 6.06789 of 93.9377 ticks, leaving a margin of  87 ticks
28.658 1001 188 873 164 brinaldo_UTLX_141429.prev :  Using 28.658% of range, which is 12.0229 of 41.953 ticks, leaving a margin of  29 ticks
34.3784 1038 194 883 165 brinaldo_UTLX_141462 :  Using 34.3784% of range, which is 14.5779 of 42.4041 ticks, leaving a margin of  27 ticks
30.2854 953 179 825 155 brinaldo_UTLX_141462.prev :  Using 30.2854% of range, which is 12.023 of 39.699 ticks, leaving a margin of  27 ticks
14.6575 1081 202 1006 187 brinaldo_UTLX_141463 :  Using 14.6575% of range, which is 7.06353 of 48.1904 ticks, leaving a margin of  41 ticks
25.6108 1065 200 942 177 brinaldo_UTLX_141463.prev :  Using 25.6108% of range, which is 11.5722 of 45.1846 ticks, leaving a margin of  33 ticks
26.4825 979 184 862 162 brinaldo_UTLX_141463_integration :  Using 26.4825% of range, which is 10.971 of 41.4274 ticks, leaving a margin of  30 ticks
34.2587 1107 207 942 177 brinaldo_UTLX_142139 :  Using 34.2587% of range, which is 15.4796 of 45.1844 ticks, leaving a margin of  29 ticks
24.7864 1097 205 974 183 brinaldo_UTLX_142139.prev :  Using 24.7864% of range, which is 11.5721 of 46.6873 ticks, leaving a margin of  35 ticks
32.1444 984 185 846 159 brinaldo_UTLX_142242 :  Using 32.1444% of range, which is 13.0748 of 40.6754 ticks, leaving a margin of  27 ticks
28.2682 1065 199 931 174 brinaldo_UTLX_142242.prev :  Using 28.2682% of range, which is 12.624 of 44.6579 ticks, leaving a margin of  32 ticks
32.2266 948 177 814 153 brinaldo_UXD3_139942 :  Using 32.2266% of range, which is 12.6241 of 39.1729 ticks, leaving a margin of  26 ticks
13.1835 937 176 878 165 brinaldo_UXD3_139942.prev :  Using 13.1835% of range, which is 5.56063 of 42.1787 ticks, leaving a margin of  36 ticks
40.8229 1075 201 889 167 brinaldo_UXD3_140346 :  Using 40.8229% of range, which is 17.4333 of 42.7047 ticks, leaving a margin of  25 ticks
20.0566 1033 194 937 176 brinaldo_UXD3_140346.prev :  Using 20.0566% of range, which is 9.01723 of 44.959 ticks, leaving a margin of  35 ticks
7.50269 4751 661 4578 636 bruno_HDVI_141940 :  Using 7.50269% of range, which is 12.0216 of 160.231 ticks, leaving a margin of  148 ticks
8.54351 4737 656 4542 631 bruno_TVer_141004 :  Using 8.54351% of range, which is 13.5799 of 158.95 ticks, leaving a margin of  145 ticks
6.30259 4686 652 4542 628 bruno_TVer_141004_2 :  Using 6.30259% of range, which is 10.018 of 158.951 ticks, leaving a margin of  148 ticks
10.0841 4772 663 4542 631 bruno_TVer_141004_3 :  Using 10.0841% of range, which is 16.0288 of 158.951 ticks, leaving a margin of  142 ticks
27.2481 1940 346 1705 304 bruno_U3_142844 :  Using 27.2481% of range, which is 21.0366 of 77.2038 ticks, leaving a margin of  56 ticks
26.3237 2300 359 2030 317 bturner_U3.0.X_142810.051712 :  Using 26.3237% of range, which is 21.1088 of 80.1891 ticks, leaving a margin of  59 ticks
33.7431 850 228 726 195 bwhite_U3.0.X_134102 :  Using 33.7431% of range, which is 16.7452 of 49.6255 ticks, leaving a margin of  32 ticks
33.7431 850 228 726 195 bwhite_U3.0.X_141994 :  Using 33.7431% of range, which is 16.7452 of 49.6255 ticks, leaving a margin of  32 ticks
36.7432 1074 223 905 189 bwhite_UOP_141994 :  Using 36.7432% of range, which is 17.6997 of 48.1713 ticks, leaving a margin of  30 ticks
34.6709 1047 281 891 235 bwhite_UOP_142347 :  Using 34.6709% of range, which is 21.0388 of 60.6816 ticks, leaving a margin of  39 ticks
29.6821 958 180 831 156 cgavin_U3.0.X_142223 :  Using 29.6821% of range, which is 11.8727 of 39.9995 ticks, leaving a margin of  28 ticks
28.3651 2255 352 1972 308 cgavin_UOP_142017 :  Using 28.3651% of range, which is 22.108 of 77.941 ticks, leaving a margin of  55 ticks
33.3734 1054 197 900 167 cgavin_UOP_142467 :  Using 33.3734% of range, which is 14.4275 of 43.2306 ticks, leaving a margin of  28 ticks
29.6936 995 187 863 162 cgavin_UTLX_136504 :  Using 29.6936% of range, which is 12.3234 of 41.5019 ticks, leaving a margin of  29 ticks
33.5461 1060 199 905 170 cgavin_UTLX_140381 :  Using 33.5461% of range, which is 14.5777 of 43.4557 ticks, leaving a margin of  28 ticks
27.5295 2421 377 2126 332 cgavin_UTLX_142280 :  Using 27.5295% of range, which is 23.1073 of 83.9364 ticks, leaving a margin of  60 ticks
27.3722 990 186 868 163 cgavin_UTLX_142364 :  Using 27.3722% of range, which is 11.4218 of 41.7276 ticks, leaving a margin of  30 ticks
31.6161 1070 201 921 173 cgavin_UTLX_142667 :  Using 31.6161% of range, which is 13.9766 of 44.2071 ticks, leaving a margin of  30 ticks
12.3787 2254 353 2120 331 cgavin_UTL_141241 :  Using 12.3787% of range, which is 10.367 of 83.7489 ticks, leaving a margin of  73 ticks
32.012 931 175 799 150 cgavin_UTL_142364 :  Using 32.012% of range, which is 12.3235 of 38.4966 ticks, leaving a margin of  26 ticks
31.3663 2079 370 1795 320 chengwle_U3.0.X_142571_0517 :  Using 31.3663% of range, which is 25.4729 of 81.2111 ticks, leaving a margin of  55 ticks
29.2434 2085 371 1817 324 chengwle_UOP_142501_0518 :  Using 29.2434% of range, which is 24.0419 of 82.2128 ticks, leaving a margin of  58 ticks
30.0977 2253 401 1956 350 chengwle_UOP_142805_0518 :  Using 30.0977% of range, which is 26.6178 of 88.438 ticks, leaving a margin of  61 ticks
30.0034 349 72 302 63 deome_3p21 :  Using 30.0034% of range, which is 5.00959 of 16.6967 ticks, leaving a margin of  11 ticks
26.604 350 73 306 64 deome_3p22 :  Using 26.604% of range, which is 4.50863 of 16.9472 ticks, leaving a margin of  12 ticks
29.5813 905 243 786 210 dianaU3.0.X_142513.0516D :  Using 29.5813% of range, which is 15.8861 of 53.7033 ticks, leaving a margin of  37 ticks
18.6223 324 87 295 79 dianaU3.0.X_142513.0517 :  Using 18.6223% of range, which is 3.86419 of 20.7503 ticks, leaving a margin of  16 ticks
18.4201 1010 271 924 248 diana_UOP141153.0306D :  Using 18.4201% of range, which is 11.5926 of 62.9345 ticks, leaving a margin of  51 ticks
35.6807 1021 273 865 230 diana_UOP142425.0517D :  Using 35.6807% of range, which is 21.0384 of 58.9629 ticks, leaving a margin of  37 ticks
27.8199 1047 281 917 244 diana_UOP142425.0521D :  Using 27.8199% of range, which is 17.3887 of 62.5044 ticks, leaving a margin of  45 ticks
23.2915 1013 270 906 242 diana_UXD3_141903.0509D :  Using 23.2915% of range, which is 14.3834 of 61.7537 ticks, leaving a margin of  47 ticks
31.1746 995 266 858 230 diana_UXD3_142716.0521D :  Using 31.1746% of range, which is 18.2474 of 58.533 ticks, leaving a margin of  40 ticks
18.1813 685 108 627 98 dlam_U3.0.X.SJ20120516 :  Using 18.1813% of range, which is 4.62145 of 25.4187 ticks, leaving a margin of  20 ticks
25.2135 2505 389 2222 346 dlam_UOP.SJ20120519D :  Using 25.2135% of range, which is 22.108 of 87.6834 ticks, leaving a margin of  65 ticks
26.2618 692 108 608 95 dlam_UOP.SJ20120521 :  Using 26.2618% of range, which is 6.49501 of 24.7318 ticks, leaving a margin of  18 ticks
12.9765 979 193 917 180 dnguyenUTLX139732_0518D :  Using 12.9765% of range, which is 5.9964 of 46.2097 ticks, leaving a margin of  40 ticks
15.6338 973 191 902 178 dnguyenUTLX139732_0521D :  Using 15.6338% of range, which is 7.101 of 45.4207 ticks, leaving a margin of  38 ticks
25.8936 958 189 846 167 dnguyenUXD3_134259_0517D :  Using 25.8936% of range, which is 11.046 of 42.659 ticks, leaving a margin of  31 ticks
26.0381 953 188 841 165 dnguyenUXD3_138822_0515D :  Using 26.0381% of range, which is 11.046 of 42.4223 ticks, leaving a margin of  31 ticks
27.7739 938 185 821 162 dnguyenUXD3_139732_0517D :  Using 27.7739% of range, which is 11.5194 of 41.4755 ticks, leaving a margin of  29 ticks
34.804 974 190 826 163 dnguyenUXD3_142641_0517D :  Using 34.804% of range, which is 14.5175 of 41.7122 ticks, leaving a margin of  27 ticks
24.837 994 196 882 174 dnguyenUXD3_142686_0513D :  Using 24.837% of range, which is 11.046 of 44.4737 ticks, leaving a margin of  33 ticks
22.663 279 55 248 49 fnguyen_HARPOON142690_120511 :  Using 22.663% of range, which is 2.99819 of 13.2295 ticks, leaving a margin of  10 ticks
17.1422 304 60 279 55 fnguyen_U3X140718_120425 :  Using 17.1422% of range, which is 2.52479 of 14.7286 ticks, leaving a margin of  12 ticks
15.2337 274 54 253 50 fnguyen_U3X140718_120430 :  Using 15.2337% of range, which is 2.0514 of 13.4662 ticks, leaving a margin of  11 ticks
20.3563 310 61 279 55 fnguyen_U3X142272_120420 :  Using 20.3563% of range, which is 2.99819 of 14.7286 ticks, leaving a margin of  11 ticks
24.6066 857 169 760 150 fnguyen_U3X142470_120427D :  Using 24.6066% of range, which is 9.46798 of 38.4774 ticks, leaving a margin of  29 ticks
23.2333 857 169 766 151 fnguyen_U3X142470_120430D :  Using 23.2333% of range, which is 8.99458 of 38.7141 ticks, leaving a margin of  29 ticks
21.6734 963 190 867 171 fnguyen_U3X142618_120507D :  Using 21.6734% of range, which is 9.46798 of 43.6848 ticks, leaving a margin of  34 ticks
24.1019 963 190 857 169 fnguyen_U3X142618_120510D :  Using 24.1019% of range, which is 10.4148 of 43.2114 ticks, leaving a margin of  32 ticks
15.4474 963 190 892 174 fnguyen_U3X142618_120514D :  Using 15.4474% of range, which is 6.94318 of 44.9472 ticks, leaving a margin of  38 ticks
26.882 953 188 837 165 fnguyen_U3X142618_120515D :  Using 26.882% of range, which is 11.3616 of 42.2646 ticks, leaving a margin of  30 ticks
19.0846 274 54 249 49 fnguyen_U3X142625_120504 :  Using 19.0846% of range, which is 2.52479 of 13.2295 ticks, leaving a margin of  10 ticks
18.7492 279 56 254 50 fnguyen_U3X142690_120515 :  Using 18.7492% of range, which is 2.52479 of 13.4662 ticks, leaving a margin of  10 ticks
28.6863 1039 204 907 179 fnguyen_U3X142849_120516D :  Using 28.6863% of range, which is 13.0974 of 45.6573 ticks, leaving a margin of  32 ticks
30.8894 1080 213 933 184 fnguyen_UOP142121_120514D :  Using 30.8894% of range, which is 14.5176 of 46.9986 ticks, leaving a margin of  32 ticks
28.5343 928 183 811 160 fnguyen_UTLX142272_120413D :  Using 28.5343% of range, which is 11.6771 of 40.9231 ticks, leaving a margin of  29 ticks
22.1657 1151 227 1034 203 fnguyen_UXD141730_120410D :  Using 22.1657% of range, which is 11.5194 of 51.9692 ticks, leaving a margin of  40 ticks
26.5842 963 190 847 166 fnguyen_UXD142189_120411D :  Using 26.5842% of range, which is 11.3615 of 42.7378 ticks, leaving a margin of  31 ticks
26.8538 2300 359 2024 315 fnguyen_UXD142301_120416D :  Using 26.8538% of range, which is 21.4833 of 80.0011 ticks, leaving a margin of  58 ticks
28.6104 2455 379 2145 331 g142250A29 :  Using 28.6104% of range, which is 24.0239 of 83.9691 ticks, leaving a margin of  59 ticks
30.8974 954 256 824 221 g142864UdiagM17 :  Using 30.8974% of range, which is 17.3899 of 56.2826 ticks, leaving a margin of  38 ticks
27.5977 2275 407 1996 357 jimosley_UOP_142355_20120509 :  Using 27.5977% of range, which is 24.9003 of 90.2261 ticks, leaving a margin of  65 ticks
26.3395 2041 366 1800 323 jimosley_UTLX_141653_20120321 :  Using 26.3395% of range, which is 21.4658 of 81.4969 ticks, leaving a margin of  60 ticks
28.0865 2018 360 1767 317 jimosley_UTLX_141778_20120331 :  Using 28.0865% of range, which is 22.4674 of 79.9938 ticks, leaving a margin of  57 ticks
25.582 1996 357 1767 316 jimosley_UTLX_141808_20120405 :  Using 25.582% of range, which is 20.4641 of 79.9943 ticks, leaving a margin of  59 ticks
26.2158 2063 367 1822 325 jimosley_UTLX_141808_20120416 :  Using 26.2158% of range, which is 21.6089 of 82.4269 ticks, leaving a margin of  60 ticks
32.0508 2052 367 1766 316 jimosley_UTLX_141846_20120511 :  Using 32.0508% of range, which is 25.6158 of 79.9226 ticks, leaving a margin of  54 ticks
31.4924 1990 356 1716 305 jimosley_UTLX_142454_20120424 :  Using 31.4924% of range, which is 24.471 of 77.7044 ticks, leaving a margin of  53 ticks
32.7906 2035 364 1744 312 jimosley_UTLX_142454_20120430 :  Using 32.7906% of range, which is 25.9021 of 78.9924 ticks, leaving a margin of  53 ticks
28.8943 958 199 834 173 jolee_U3.0.X_142824 :  Using 28.8943% of range, which is 12.8573 of 44.4977 ticks, leaving a margin of  31 ticks
29.4352 954 199 829 173 jolee_U3.0.X_142834 :  Using 29.4352% of range, which is 13.0243 of 44.2472 ticks, leaving a margin of  31 ticks
26.2248 1016 211 896 187 jolee_UTLX_142825 :  Using 26.2248% of range, which is 12.5233 of 47.7537 ticks, leaving a margin of  35 ticks
29.811 2013 358 1750 311 jpanopul_U3.0.X_142338_20120518D :  Using 29.811% of range, which is 23.6132 of 79.2097 ticks, leaving a margin of  55 ticks
20.5276 648 116 587 105 jpridham_HARPOON.WW20120502 :  Using 20.5276% of range, which is 5.58112 of 27.1883 ticks, leaving a margin of  21 ticks
49.9306 5695 951 4552 760 kbasque_U3.0.X_142917_HSB_0522D :  Using 49.9306% of range, which is 95.3756 of 191.017 ticks, leaving a margin of  95 ticks
31.3833 976 261 842 226 kgongU3.0.X.SPR139282.05152012D :  Using 31.3833% of range, which is 18.0339 of 57.4632 ticks, leaving a margin of  39 ticks
27.2414 1013 270 891 238 kgongUXD3.SPR142521.05072012D :  Using 27.2414% of range, which is 16.5311 of 60.6835 ticks, leaving a margin of  44 ticks
24.8528 999 267 887 238 kgongUXD3.SPR142704.05092012D :  Using 24.8528% of range, which is 15.0282 of 60.4689 ticks, leaving a margin of  45 ticks
21.633 911 151 820 137 kjin_U3.0.X_142085_WW0501 :  Using 21.633% of range, which is 7.61401 of 35.1963 ticks, leaving a margin of  27 ticks
19.9715 6109 1019 5552 927 kjin_UTLX_142101_20120409D :  Using 19.9715% of range, which is 46.4855 of 232.759 ticks, leaving a margin of  186 ticks
28.3103 1371 226 1198 200 kjin_UTLX_142101_20120411 :  Using 28.3103% of range, which is 14.4265 of 50.9585 ticks, leaving a margin of  36 ticks
34.8616 2275 406 1934 346 kkaruppa_UOP_141284_Capture_May17 :  Using 34.8616% of range, which is 30.4813 of 87.4351 ticks, leaving a margin of  56 ticks
28.3897 2270 406 1984 355 kkaruppa_UOP_141708_Dsp_May17 :  Using 28.3897% of range, which is 25.4726 of 89.7248 ticks, leaving a margin of  64 ticks
31.1766 2007 359 1733 310 kkaruppa_UTLX_136733_Dsp_May21 :  Using 31.1766% of range, which is 24.4709 of 78.4911 ticks, leaving a margin of  54 ticks
27.2392 927 174 814 152 lmullen_U3.0.X_142098 :  Using 27.2392% of range, which is 10.6704 of 39.1729 ticks, leaving a margin of  28 ticks
31.0104 944 176 815 152 lmullen_UOP_138147_integration :  Using 31.0104% of range, which is 12.084 of 38.9677 ticks, leaving a margin of  26 ticks
27.1526 2318 361 2037 318 lmullen_UOP_138255 :  Using 27.1526% of range, which is 21.8581 of 80.501 ticks, leaving a margin of  58 ticks
33.315 1022 192 873 164 lmullen_UOP_141213 :  Using 33.315% of range, which is 13.9767 of 41.9532 ticks, leaving a margin of  27 ticks
30.2341 2254 351 1954 305 lmullen_UOP_141405 :  Using 30.2341% of range, which is 23.357 of 77.2539 ticks, leaving a margin of  53 ticks
40.5921 1025 212 848 175 lmullen_UOP_142427 :  Using 40.5921% of range, which is 18.3676 of 45.2492 ticks, leaving a margin of  26 ticks
13.6654 2376 371 2223 347 lmullen_UTLX_138147_integration :  Using 13.6654% of range, which is 11.9907 of 87.7455 ticks, leaving a margin of  75 ticks
12.7059 970 181 911 171 lmullen_UTLX_139342 :  Using 12.7059% of range, which is 5.51987 of 43.4433 ticks, leaving a margin of  37 ticks
32.7884 891 186 762 159 lmullen_UTL_138147_integration :  Using 32.7884% of range, which is 13.3582 of 40.7407 ticks, leaving a margin of  27 ticks
28.9386 2254 352 1966 307 lschaefe_UOP_137985D_Mar19 :  Using 28.9386% of range, which is 22.4827 of 77.6912 ticks, leaving a margin of  55 ticks
32.0595 2210 344 1902 297 lschaefe_UOP_141692_Apr03D :  Using 32.0595% of range, which is 24.1065 of 75.1931 ticks, leaving a margin of  51 ticks
26.1006 2235 349 1973 305 lschaefe_UTLX_141831_Mar30D :  Using 26.1006% of range, which is 20.3594 of 78.0034 ticks, leaving a margin of  57 ticks
30.7326 2318 362 2005 313 lschaefe_UTLX_142804D_May16 :  Using 30.7326% of range, which is 24.3564 of 79.2526 ticks, leaving a margin of  54 ticks
30.0691 2363 369 2050 319 myeo_U3.0.X_142763.0517D :  Using 30.0691% of range, which is 24.3563 of 81.0011 ticks, leaving a margin of  56 ticks
30.5853 1115 220 964 190 myeo_UOP_142585.0503D :  Using 30.5853% of range, which is 14.8331 of 48.4975 ticks, leaving a margin of  33 ticks
9.85265 968 191 923 181 myeo_UTLX_132813.0515D :  Using 9.85265% of range, which is 4.57617 of 46.4461 ticks, leaving a margin of  41 ticks
36.0756 2363 368 1998 312 myeo_UTLX_139732.0514D :  Using 36.0756% of range, which is 28.4782 of 78.9402 ticks, leaving a margin of  50 ticks
28.7512 948 187 826 163 myeo_UXD3_142686.0521D :  Using 28.7512% of range, which is 11.9927 of 41.7121 ticks, leaving a margin of  29 ticks
29.1562 2040 363 1778 318 ngreco_U3.0.X_142817 :  Using 29.1562% of range, which is 23.47 of 80.4975 ticks, leaving a margin of  57 ticks
28.2976 2069 371 1811 322 ngreco_UOP_141353 :  Using 28.2976% of range, which is 23.1838 of 81.9288 ticks, leaving a margin of  58 ticks
30.2354 1940 347 1682 301 ngreco_UOP_141410 :  Using 30.2354% of range, which is 23.0407 of 76.2044 ticks, leaving a margin of  53 ticks
29.9452 1968 351 1710 305 ngreco_UOP_141640 :  Using 29.9452% of range, which is 23.1838 of 77.4208 ticks, leaving a margin of  54 ticks
30.9684 2269 405 1962 351 ngreco_UOP_142788 :  Using 30.9684% of range, which is 27.4771 of 88.7264 ticks, leaving a margin of  61 ticks
32.8139 935 195 800 167 nrangwal_UDIG_142283_0507D :  Using 32.8139% of range, which is 14.0262 of 42.7447 ticks, leaving a margin of  28 ticks
32.2344 939 196 805 168 nrangwal_UDIG_142283_0508D :  Using 32.2344% of range, which is 13.8592 of 42.9951 ticks, leaving a margin of  29 ticks
30.4701 925 193 800 167 nrangwal_UDIG_142283_0511D :  Using 30.4701% of range, which is 13.0243 of 42.7447 ticks, leaving a margin of  29 ticks
28.8707 1035 216 901 188 nrangwal_UDIG_142283_0514D :  Using 28.8707% of range, which is 13.8592 of 48.0045 ticks, leaving a margin of  34 ticks
25.73 1035 215 915 190 preiter_U3.0.X_141700 :  Using 25.73% of range, which is 12.5237 of 48.6734 ticks, leaving a margin of  36 ticks
31.5993 995 266 857 229 rpoffen_U3.0.B1.3_140876_0305 :  Using 31.5993% of range, which is 18.4623 of 58.4262 ticks, leaving a margin of  39 ticks
20.5564 347 93 313 84 rpoffen_U3.0.X_142198 :  Using 20.5564% of range, which is 4.50823 of 21.9311 ticks, leaving a margin of  17 ticks
36.377 932 250 786 211 rpoffen_U32BIT_141380 :  Using 36.377% of range, which is 19.5357 of 53.7033 ticks, leaving a margin of  34 ticks
21.2943 1017 273 917 246 rpoffen_UOP_140876_0305 :  Using 21.2943% of range, which is 13.31 of 62.5051 ticks, leaving a margin of  49 ticks
32.2864 1010 270 868 232 rpoffen_UOP_141336_0312 :  Using 32.2864% of range, which is 19.1063 of 59.1776 ticks, leaving a margin of  40 ticks
32.0398 1006 269 865 231 rpoffen_UOP_141636_0314 :  Using 32.0398% of range, which is 18.8916 of 58.9629 ticks, leaving a margin of  40 ticks
29.1898 2013 360 1755 314 sbadalya_UDIG_138275_0518 :  Using 29.1898% of range, which is 23.1838 of 79.4244 ticks, leaving a margin of  56 ticks
17.6792 321 86 294 79 shunter_U3.0.X_141993 :  Using 17.6792% of range, which is 3.64962 of 20.6435 ticks, leaving a margin of  16 ticks
21.248 402 107 362 97 shunter_U3.0.X_142000 :  Using 21.248% of range, which is 5.36708 of 25.2592 ticks, leaving a margin of  19 ticks
23.7952 332 88 295 79 shunter_U30X_142513 :  Using 23.7952% of range, which is 4.93772 of 20.7509 ticks, leaving a margin of  15 ticks
27.2336 387 103 339 90 shunter_UOP_135768 :  Using 27.2336% of range, which is 6.4405 of 23.6491 ticks, leaving a margin of  17 ticks
19.9668 321 86 290 78 shunter_UOP_141926 :  Using 19.9668% of range, which is 4.07898 of 20.4288 ticks, leaving a margin of  16 ticks
14.5103 388 104 361 96 shunter_UOP_142161 :  Using 14.5103% of range, which is 3.64962 of 25.1519 ticks, leaving a margin of  21 ticks
21.3034 384 103 346 92 shunter_UOP_142513 :  Using 21.3034% of range, which is 5.1524 of 24.1858 ticks, leaving a margin of  19 ticks
21.5036 332 89 298 80 shunter_UXD3_141335 :  Using 21.5036% of range, which is 4.50835 of 20.9655 ticks, leaving a margin of  16 ticks
24.427 324 87 287 77 shunter_UXD3_141335_rb :  Using 24.427% of range, which is 4.93772 of 20.2142 ticks, leaving a margin of  15 ticks
17.4438 378 71 346 65 smcphers_U3.0.X_del_141167_040512 :  Using 17.4438% of range, which is 3.00574 of 17.231 ticks, leaving a margin of  14 ticks
21.84 320 60 287 54 smcphers_UTLX_140573_reb_041612 :  Using 21.84% of range, which is 3.15603 of 14.4507 ticks, leaving a margin of  11 ticks
31.755 988 232 851 199 smcphers_UTL_139864_20120208 :  Using 31.755% of range, which is 16.1556 of 50.8758 ticks, leaving a margin of  34 ticks
31.9286 937 219 805 189 smcphers_UTL_141167_021612 :  Using 31.9286% of range, which is 15.4042 of 48.2458 ticks, leaving a margin of  32 ticks
32.5078 933 219 801 187 smcphers_UTL_141167_022112 :  Using 32.5078% of range, which is 15.5921 of 47.964 ticks, leaving a margin of  32 ticks
21.188 660 102 595 93 stang_U3.0.X_141610_120516 :  Using 21.188% of range, which is 5.12102 of 24.1695 ticks, leaving a margin of  19 ticks
18.7148 576 103 525 94 stnelson_U3.0.X_141143.2012-05-08 :  Using 18.7148% of range, which is 4.57941 of 24.4695 ticks, leaving a margin of  19 ticks
34.5576 2074 369 1766 316 stnelson_U3.0.X_141143_2nd.2012-05-15 :  Using 34.5576% of range, which is 27.6196 of 79.9233 ticks, leaving a margin of  52 ticks
36.7576 2080 370 1755 313 stnelson_U3.0.X_141493.2012-03-27 :  Using 36.7576% of range, which is 29.1937 of 79.4222 ticks, leaving a margin of  50 ticks
29.0755 2058 367 1794 321 stnelson_U3.0.X_142781.2012-05-15 :  Using 29.0755% of range, which is 23.6126 of 81.2112 ticks, leaving a margin of  57 ticks
28.2907 2018 361 1766 316 stnelson_U3.0.X_142822.2012-05-16 :  Using 28.2907% of range, which is 22.6108 of 79.9233 ticks, leaving a margin of  57 ticks
11.5144 2124 379 2007 358 stnelson_UOP_134946.2012-02-16 :  Using 11.5144% of range, which is 10.4468 of 90.7276 ticks, leaving a margin of  80 ticks
32.4382 1984 354 1705 304 stnelson_UOP_134946.2012-04-03 :  Using 32.4382% of range, which is 25.0436 of 77.2041 ticks, leaving a margin of  52 ticks
31.432 1957 350 1688 302 stnelson_UOP_139053.2012-04-03 :  Using 31.432% of range, which is 24.0419 of 76.4886 ticks, leaving a margin of  52 ticks
13.9285 592 105 553 98 stnelson_UOP_141079.2012-03-08 :  Using 13.9285% of range, which is 3.57766 of 25.6858 ticks, leaving a margin of  22 ticks
30.7827 2197 392 1901 340 stnelson_UOP_141143.2012-05-02 :  Using 30.7827% of range, which is 26.4747 of 86.0053 ticks, leaving a margin of  59 ticks
31.5797 1985 354 1711 305 stnelson_UOP_141345.2012-03-28 :  Using 31.5797% of range, which is 24.4712 of 77.4903 ticks, leaving a margin of  53 ticks
35.9074 2080 370 1761 315 stnelson_UOP_141493.2012-03-26 :  Using 35.9074% of range, which is 28.6213 of 79.7085 ticks, leaving a margin of  51 ticks
32.9142 2197 392 1884 337 stnelson_UOP_142436.2012-05-07 :  Using 32.9142% of range, which is 28.0489 of 85.2182 ticks, leaving a margin of  57 ticks
30.6849 984 274 852 237 tcanup_U3.0.X_142725_May18 :  Using 30.6849% of range, which is 18.4782 of 60.2193 ticks, leaving a margin of  41 ticks
33.3344 949 264 812 226 tcanup_UOP_139800_Feb28 :  Using 33.3344% of range, which is 19.1461 of 57.4365 ticks, leaving a margin of  38 ticks
28.1544 985 274 862 240 tcanup_UTLX_139102_Apr16 :  Using 28.1544% of range, which is 17.1424 of 60.8872 ticks, leaving a margin of  43 ticks
27.1922 1002 279 881 245 tcanup_UXD3_138467_Feb22 :  Using 27.1922% of range, which is 16.9198 of 62.223 ticks, leaving a margin of  45 ticks
29.0985 981 272 855 237 tcanup_UXD3_139102_Mar01 :  Using 29.0985% of range, which is 17.5877 of 60.442 ticks, leaving a margin of  42 ticks
22.9453 919 256 823 229 tcanup_UXD3_141174_Mar05 :  Using 22.9453% of range, which is 13.3577 of 58.2157 ticks, leaving a margin of  44 ticks
29.1236 1031 287 899 250 tcanup_UXD3_141711_Apr02D :  Using 29.1236% of range, which is 18.4783 of 63.4477 ticks, leaving a margin of  44 ticks
27.7162 959 267 841 232 tcanup_UXD3_142028_May08 :  Using 27.7162% of range, which is 16.4746 of 59.4401 ticks, leaving a margin of  42 ticks
31.5409 985 273 848 236 tcanup_UXD3_142028_May16 :  Using 31.5409% of range, which is 18.9235 of 59.9967 ticks, leaving a margin of  41 ticks
38.9003 1028 282 859 238 tcanup_UXD3_142028_May18 :  Using 38.9003% of range, which is 23.5987 of 60.6646 ticks, leaving a margin of  37 ticks
24.4822 993 196 882 174 tel_dyncomp :  Using 24.4822% of range, which is 10.8882 of 44.4739 ticks, leaving a margin of  33 ticks
21.88 289 57 259 51 tel_harpoonC :  Using 21.88% of range, which is 2.9982 of 13.7029 ticks, leaving a margin of  10 ticks
24.5778 2329 361 2071 321 tel_ka_copy2 :  Using 24.5778% of range, which is 19.9662 of 81.237 ticks, leaving a margin of  61 ticks
19.5812 987 205 896 187 tlamson_UTLX_136432_01 :  Using 19.5812% of range, which is 9.35124 of 47.7562 ticks, leaving a margin of  38 ticks
19.0149 977 203 891 186 tlamson_UTLX_138327_01 :  Using 19.0149% of range, which is 9.01728 of 47.4223 ticks, leaving a margin of  38 ticks
20.5226 996 208 901 187 tlamson_UTLX_142540_01 :  Using 20.5226% of range, which is 9.85222 of 48.0068 ticks, leaving a margin of  38 ticks
20.0857 1222 204 1108 185 tpetrov_UTLX.SJ20120516 :  Using 20.0857% of range, which is 9.48413 of 47.2184 ticks, leaving a margin of  37 ticks
26.6976 2299 358 2024 315 tpo_U3.0.X_142809_SJ :  Using 26.6976% of range, which is 21.3585 of 80.0014 ticks, leaving a margin of  58 ticks
35.714 2562 399 2171 339 tpo_UOP_142203_SJ :  Using 35.714% of range, which is 30.6013 of 85.6845 ticks, leaving a margin of  55 ticks
29.7004 961 219 834 189 wfritzsc_U3.0.X_142696_0509z :  Using 29.7004% of range, which is 14.3906 of 48.4524 ticks, leaving a margin of  34 ticks
33.7268 936 212 799 181 wfritzsc_UOP_141612_0410x :  Using 33.7268% of range, which is 15.6656 of 46.4485 ticks, leaving a margin of  30 ticks
30.0529 1049 239 909 206 wfritzsc_UOP_142353_0509a :  Using 30.0529% of range, which is 15.8478 of 52.7331 ticks, leaving a margin of  36 ticks
34.7091 1076 245 914 208 wfritzsc_UOP_142353_0511j :  Using 34.7091% of range, which is 18.398 of 53.0064 ticks, leaving a margin of  34 ticks
37.8885 1028 233 861 195 wfritzsc_UOP_142353_0515z :  Using 37.8885% of range, which is 18.9445 of 50.0007 ticks, leaving a margin of  31 ticks
32.144 1023 232 879 200 wfritzsc_UOP_142559_0502a :  Using 32.144% of range, which is 16.3943 of 51.0026 ticks, leaving a margin of  34 ticks
31.2511 1049 239 904 206 wfritzsc_UOP_142663_0507a :  Using 31.2511% of range, which is 16.3943 of 52.4599 ticks, leaving a margin of  36 ticks
39.9348 1137 255 944 212 wfritzsc_UOP_142663_0509z :  Using 39.9348% of range, which is 21.8591 of 54.7369 ticks, leaving a margin of  32 ticks

stnelson@ca-stnelson% ./site_performance_extractor.py | grep '^[1-9]..\.'
120.178 1102 152 678 94 U3.0.X.SJ20120413 :  Using 120.178% of range, which is 29.4254 of 24.4848 ticks, leaving a margin of  -4 ticks
107.944 7235 1206 4690 783 U3.0.X.SJ20120425D :  Using 107.944% of range, which is 212.372 of 196.743 ticks, leaving a margin of  -15 ticks
131.08 1383 232 827 138 U3.0.X.SJ20120429 :  Using 131.08% of range, which is 46.4856 of 35.4635 ticks, leaving a margin of  -11 ticks
111.156 1383 231 880 147 UOP.SJ20120520 :  Using 111.156% of range, which is 41.9439 of 37.7343 ticks, leaving a margin of  -4 ticks
132.876 1146 159 677 94 UTLX.SJ20120306 :  Using 132.876% of range, which is 32.5345 of 24.4848 ticks, leaving a margin of  -8 ticks
103.759 1078 178 701 117 UTLX.SJ20120309 :  Using 103.759% of range, which is 31.3884 of 30.2513 ticks, leaving a margin of  -1 ticks
176.848 1330 222 695 116 UTLX.SJ20120514 :  Using 176.848% of range, which is 53.0308 of 29.9866 ticks, leaving a margin of  -23 ticks
stnelson@ca-stnelson%


*/
