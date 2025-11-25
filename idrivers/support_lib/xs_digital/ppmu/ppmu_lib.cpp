#include "ppmu_lib.h"
#include "FX1_tester_specific.hxx" // for evReg.Read()

using namespace std;


// use this to look at IntM1D data.  Since IntM1D code is in a header file, totalview cannot explore it
void debugdump(const IntM1D &data)
{
  int len = data.GetSize();
  IntM mValue;
  SiteIter site_iter;
  //const IntS intSval;
  SITE site;
  int value;
  printf("\n");
  
  for (int i = 0; i < len; i++) {
	mValue = data[i];
	for ( site_iter = ActiveSites.Begin(); !site_iter.End(); ++site_iter) {
	  site = site_iter.GetValue();
	  const IntS intSval = mValue[site]; //.GetScalarValue();
	  value = (int)intSval;
	  //cout << "site: " << site_iter;
	  printf("site: %d value: 0x%X, ", site, value);
	}
	printf("\n");
  }
}

void debugdump(const FloatM1D &data)
{
  cout << "Data Config: " << data.GetDataConfig();
  int len = data.GetSize();
  FloatM mValue;
  SiteIter site_iter;
  //const IntS intSval;
  SITE site;
  float value;
  printf("\n");
  
  for (int i = 0; i < len; i++) {
	mValue = data[i];
	for ( site_iter = ActiveSites.Begin(); !site_iter.End(); ++site_iter) {
	  site = site_iter.GetValue();
	  const FloatS floatSval = mValue[site]; //.GetScalarValue();
	  value = (float)floatSval;
	  //cout << "site: " << site_iter;
	  printf("site: %d value: %f, ", site, value);
	}
	printf("\n");
  }

}

void debugdump(const IntS1D &data)
{
  int len = data.GetSize();
  IntS intSval;
  //SiteIter site_iter;
  //const IntS intSval;
  //SITE site;
  int value;
  printf("\n");
  
  for (int i = 0; i < len; i++) {
	//mValue = data[i];
	//for ( site_iter = ActiveSites.Begin(); !site_iter.End(); site_iter++) {
	//site = site_iter.GetValue();
	  intSval = data[i]; //.GetScalarValue();
	  value = (int)intSval;
	  //cout << "site: " << site_iter;
	  printf("value: 0x%X, ", value);
  }
  printf("\n");
}

// use this to look at utl_IPinML data.  Since the code is in a header file, totalview cannot explore it
void debugdump(const utl_IPinML &pins)
{
	std::cout <<"/n"<<pins<<std::endl;
}

/*
  Timer Class
*/


PPMU_TIMER::PPMU_TIMER( void )
{
  minCumulativeExecTime = 0;
  maxCumulativeExecTime = 0;
  pollingIsNecessary = true;
}

void PPMU_TIMER::setMinTime(double minDelay)
{
  minCumulativeExecTime = minDelay;
}
void PPMU_TIMER::setMaxTime(double maxDelay)
{
  maxCumulativeExecTime = maxDelay;
}

void PPMU_TIMER::setPolling(bool poll, const utl_IPinML *inPins, PPMU_CHAN_LIST *inChanList)
{
  pollingIsNecessary = poll;
  if (pollingIsNecessary) { // figure out which pins to poll.  Since PPBUG is a FMT016 register, only need to hit one per board.
	chanList.numChans = 0; // reset the private member of type PPMU_CHAN_LIST
	bool boardArray[MAX_BOARDS];
	int instance = -1;
	int slot = -1;
	for (int i = 0; i < MAX_BOARDS; i++) {
	  boardArray[i] = false;
	}
	if (inPins) { // was passed a utl_IPinML so stuff the correct information in the chanList
	  utl_IPinMLIter pi;
	  utl_PinSRec psr;
	  //int pinArray[MAX_CHANNELS];
	  int numPins = 0;
	  for (pi = inPins->Begin(); !pi.End(); pi++) {
		psr = *pi;
		instance = psr.GetInstance();
		slot = psr.GetBoardSlot();
		if (!boardArray[slot]) {
		  //pinArray[numPins] = instance;
		  //numPins++;
		  chanList.chans[chanList.numChans] = instance;
		  chanList.numChans++;
		  boardArray[slot] = true;
		}
		//boardChannel = psr.GetBoardChannel();
		//pgid = psr.GetPgid();
		//pinIndex = psr.GetPinIndex();
		//printf("valid: %d, instance: %d, hwType: %d, instance: %d, slot: %d, boardChannel: %d, pgid: %d, pinIndex: %d \n", valid, instance, hwType, instance, slot, boardChannel, pgid, pinIndex );
	  }
	}
	else if (inChanList) {
	  int chansPerBoard = XS_NUM_DIGITAL_CHANNELS / MAX_BOARDS;
	  for (int i = 0; i < inChanList->numChans; i++) {
		instance = inChanList->chans[i];
		slot = instance % chansPerBoard;
		if (!boardArray[slot]) {
		  chanList.chans[chanList.numChans] = instance;
		  chanList.numChans++;
		  boardArray[slot] = true;
		}
	  }
	}
	else {
	  cout << "ERROR - PPMU_TIMER::setPolling() called with a null pin group" << endl;
	}
	if (chanList.numChans == 0) {
	  cout << "ERROR - PPMU_TIMER::setPolling() called with an empty pin group" << endl;
	}	  
	  //pins = UTL_GetIPinMLFromResources(pinArray, numPins);
	//debugdump(pins);
  }
}

bool PPMU_TIMER::getPolling()
{
  return pollingIsNecessary;
}
bool PPMU_TIMER::wait()
{
	
  minTimer.wait(); // This will wait for the described delay to complete.
  // if polling is necessary and current time is < maxtime, then poll
  if (maxTimer.isDone()) {
	return true;
  }
//  if (UTL_PROPERTY_MANAGER::GetSimulation())
// 	return true;  
  if (pollingIsNecessary) {
	if (poll())
	  return true;
  }
  else {
	maxTimer.wait();
	return true;
  }
  return false;
}

bool PPMU_TIMER::isDone()
{
  return maxTimer.isDone();
}

bool PPMU_TIMER::poll()
{
  //IntS1D readData(pins.GetNumPins());
  //IntS1D busyData(pins.GetNumPins(), 0x1);
  int readData = -1;
  int busyData = 0x1;
  
  if (chanList.numChans == 0) {
	cout << "ERROR - PPMU_TIMER::poll() called but there are no channels to poll" << endl;
  }
  bool done = false;

  while (!maxTimer.isDone()) { //max 11 sec for max 32K averages
	//evRead(PPBUG, pins, readData);
	done = true; // see if it sticks
	for (int i = 0; i < chanList.numChans; i++) {
	  readData = evReg.Read(PPBUG, chanList.chans[i]);
	  if ((readData & busyData) == busyData) {
		done = false;
	  }
	}
	if (done) {
	  maxTimer.clear();
	  break;
	}
	// do I need to use this???
	//sched_yield();
  }
  if (!done) {
	UTL_DRIVER_MANAGER *drvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
	if (! drvrMgr->isSimulator()) {
	  unsigned int overloadTime = 1000000;
	  LTXC::Cosmos::MicroSecDelay overLoadTimer = overloadTime; // 1 million microseconds = 1 second
	  while (!overLoadTimer.isDone()) { // 1 second
		done = true; // see if it sticks
		for (int i = 0; i < chanList.numChans; i++) {
		  readData = evReg.Read(PPBUG, chanList.chans[i]);
		  if ((readData & busyData) == busyData) {
			done = false;
		  }
		}
		if (done) {
		  maxTimer.clear();
		  //Will change the following EV_TEST_CURRENT_PPMU to a more generic one if finding it. 
		  TR_DEBUG1(EV_TEST_CURRENT_PPMU, BIT_1, 0, "%duS to complete the ppmu PPBUG polling loop.", (overloadTime - overLoadTimer.remaining()));
		  //cout << "took an additional " << dec << (overloadTime - overLoadTimer.remaining()) << "uS to complete the polling loop." << endl;
		  break;
		}
		//evRead(PPBUG, pins, readData);
	  }
	}
	if (!done) {
	  if (! drvrMgr->isSimulator() ) {
		cout << "exited polling loop while still busy" << endl;
	  }
	}
  }
  return done;
}

void PPMU_TIMER::start()
{
  minTimer = (int)(minCumulativeExecTime * 1e6);  // Starts / reset timer for a 10us delay.
  maxTimer = (int)(maxCumulativeExecTime * 1e6); // Sets timer to a 10us delay if this is larger than the current timer value.
}
double PPMU_TIMER::remaining()
{
  return (maxTimer.remaining() / 1e6);
}
void PPMU_TIMER::clear()
{
  minTimer.clear();
  maxTimer.clear();
}

PPMU_DRIVER_UTILITY::PPMU_DRIVER_UTILITY()
{
  stages = new PPMU_STAGES; // a new vector to put the stages into

    // create the HWInteraction Pool with two objects and link them up
  HWInteractionPool.push_back(new PPMU_HW_INTERACTION);
  currentHWInteractionPoolPtr = HWInteractionPool.back();
  currentHWInteractionPoolPtr->preTimer = new PPMU_TIMER();
  currentHWInteractionPoolPtr->postTimer = new PPMU_TIMER();
  currentHWInteractionPoolPtr->written = true;
  HWInteractionPool.push_back(new PPMU_HW_INTERACTION);
  currentHWInteractionPoolPtr->nextObject = HWInteractionPool.back();
  HWInteractionPool.back()->nextObject = currentHWInteractionPoolPtr;
  HWInteractionPool.back()->preTimer = currentHWInteractionPoolPtr->postTimer;
  HWInteractionPool.back()->postTimer = currentHWInteractionPoolPtr->preTimer;
  HWInteractionPool.back()->written = true;
}

PPMU_DRIVER_UTILITY::~PPMU_DRIVER_UTILITY()
{
	for (PPMU_STAGES::iterator iter = stages->begin(); iter != stages->end(); iter++)
		delete *iter;

	stages->clear();
	delete stages;

	for (std::vector<PPMU_HW_INTERACTION*>::iterator iter = HWInteractionPool.begin(); iter != HWInteractionPool.end(); iter++)
		delete *iter;
}

void PPMU_DRIVER_UTILITY::addHWInteractionBetween(PPMU_HW_INTERACTION *nth, PPMU_HW_INTERACTION *nthPlus1)
  {
  PPMU_HW_INTERACTION *newHWInteractionPtr = new PPMU_HW_INTERACTION;
  HWInteractionPool.push_back(newHWInteractionPtr);
  nth->nextObject = newHWInteractionPtr;
  newHWInteractionPtr->preTimer = currentHWInteractionPoolPtr->postTimer;
  newHWInteractionPtr->postTimer = new PPMU_TIMER();
  newHWInteractionPtr->nextObject = nthPlus1;
  nthPlus1->preTimer = newHWInteractionPtr->postTimer;
  newHWInteractionPtr->written = true;
}

PPMU_HW_INTERACTION * PPMU_DRIVER_UTILITY::getHWInteractionFromPool()
{
  // This method manages delivering an unused object from the pool or creates a new one if there are none left
  // get next() PPMU_HW_INTERACTION*
  PPMU_HW_INTERACTION *potentialNextPtr = currentHWInteractionPoolPtr->nextObject;
  // check to see if the next one has been written
  // also need to check the next->next one since the pre-timer of next->next is the post timer of next, and the post-timer may still have data in it.
  if (potentialNextPtr->written & potentialNextPtr->nextObject->written) { // if it has, (the pool is still large enough)
  //   set the current pool pointer to the next object
	currentHWInteractionPoolPtr = potentialNextPtr;
	return currentHWInteractionPoolPtr; 	//   return the pointer
  }
  else { // if it has not (the pool is too small, so increase the size)
	addHWInteractionBetween(currentHWInteractionPoolPtr, potentialNextPtr);
	return getHWInteractionFromPool(); // since one was just added, this should work the first time.
  }
}

// take any list of hwInteractions and split it into stages by discovering the things which can be done sequentially
// and where the breaks need to happen
PPMU_STAGES * PPMU_DRIVER_UTILITY::splitIntoStages(PPMU_HW_WRITE_READ_LIST *hwInteractionsList)
{
  vector<PPMU_HW_WRITE_READ*>::iterator hwInteractionIter;
  PPMU_HW_WRITE_READ *tmpWR;
  PPMU_TIMER *tmpPostTimer;
  
  float minDelay = 0;
  float maxDelay = 0;
  bool poll = true;
  bool wait = true;
  
  PPMU_HW_INTERACTION *tmpHWInteraction;
  // clear out the stages from the previous execution
  stages->clear();
  
  // get an PPMU_HW_INTERACTION struct from the pool
  stages->push_back(getHWInteractionFromPool());
  tmpHWInteraction = stages->front();
  tmpHWInteraction->writeReadList.clear(); // clear the old data from the list
  
  for (hwInteractionIter = hwInteractionsList->begin();
	   hwInteractionIter != hwInteractionsList->end();
	   hwInteractionIter++) {
	tmpWR = *hwInteractionIter;
	
	// add the min and max times to the delay
	minDelay += tmpWR->regInfo->minExecTime;
	maxDelay += tmpWR->regInfo->maxExecTime;
	
	// push_back the PPMU_HW_WRITE_READ onto the hw_iteraction's list
	tmpHWInteraction->writeReadList.push_back(tmpWR);
	

	wait = tmpWR->regInfo->waitAfterWrite;
	poll = tmpWR->regInfo->pollAfterWrite;
	if ((wait) || (poll)) {	// if this register needs a pause or poll after it
	  // set the min and max times in the timer in the hw_interaction struct
	  tmpPostTimer = tmpHWInteraction->postTimer;
	  tmpPostTimer->setMinTime(minDelay);
	  tmpPostTimer->setMaxTime(maxDelay);

	  // tell the postTimer if polling may help speed things up or not
	  tmpPostTimer->setPolling(poll, tmpWR->pins, tmpWR->chanList); //add the pins in case polling is needed, the timer needs to know which pins to poll
	  tmpHWInteraction->written = false; // note that it has not been written yet

	  // setup the the next HW interaction for the next time through the loop
	  stages->push_back(getHWInteractionFromPool());
	  tmpHWInteraction = stages->back();
	  tmpHWInteraction->writeReadList.clear(); // clear the old data from the list

	  // set min and max delay back to 0
	  minDelay = 0;
	  maxDelay = 0;
	}
  }

  if ( wait || poll ) { // if the last thing added was after a wait or poll, then the last stage is empty so remove it.
	stages->pop_back(); // remove it from the list of stages
  }
  return stages;
}

void PPMU_DRIVER_UTILITY::writeStage(PPMU_HW_INTERACTION *stage) {
  // wait for the delays to expire before starting the writes for this stage
  // get the timer which needs to expire before this stage gets written
  stage->preTimer->wait();
  // add check to make sure there wasn't an error.  done() can return false
	
  // send the set of HWInteractions for the current stage
  // get the list of hw writes and/or reads which need to happen for this stage
  PPMU_HW_WRITE_READ_LIST WRList = stage->writeReadList; 
	
  vector<PPMU_HW_WRITE_READ*>::iterator hwInteractionIter;
  PPMU_HW_WRITE_READ* tmpWR;
  for  (hwInteractionIter = WRList.begin(); // a list of PPMU_HW_WRITE_READs is at each location in hwIntearctionStages, so get the first one
		hwInteractionIter != WRList.end();
		hwInteractionIter++) {
	tmpWR = *hwInteractionIter;

	// call the function associated with the register which knows how to write the data to hardware
	(tmpWR->regInfo->pt2evWriteReadFunc) (tmpWR);
  }
  stage->postTimer->start(); // start the timer so the next stage will know when it is safe to start
  // now that the stage has been written, note the fact in the hwInteraction object
  stage->written = true;
}

// PPMU_HW_INTERACTION class implementation
PPMU_HW_INTERACTION::PPMU_HW_INTERACTION()
{
  preTimer = NULL;
  nextObject = NULL;
  postTimer = NULL;
}

PPMU_HW_INTERACTION::~PPMU_HW_INTERACTION()
{
// the followinglines are commented 
// since the preTimer and postTimer have the same value for the adjacent PPMU_HW_INTERACTION objects
//  if (preTimer)
//    delete preTimer;

// the followinglines are commented 
// since PPMU_HW_INTERACTION objects are deleted in PPMU_DRIVER_UTILITY::~PPMU_DRIVER_UTILITY()
//  if (nextObject)
//    delete nextObject;

  if (postTimer)
    delete postTimer;
}
