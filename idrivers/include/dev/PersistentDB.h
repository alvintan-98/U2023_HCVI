#pragma once

#include <list>
#include <map>
#include <string.h>
#include <pthread.h>
#include <fstream>

#include "cosmlib/bitmask/BitMask.h"
#include "cosmlib/thread_support/BasicThread.h" 
#include "cap/area/CapArea.h"
#include "cosmlib/xml/XmlParser.h"

//#define VERBOSE

namespace LTXC
{
	namespace DCV {

		namespace PDB {

			//-----------------------------------------------------------
			//	ChannelResult
			//-----------------------------------------------------------
			// class ChannelResult holds pass and fail channels for patricular timestamp.
			// This class will be used in the LTXC::DCV::PDB::TaskResult class and
			// in the LTXC::DCV::PDB::PdbFactory class (not defined yet)
			//
			class ChannelResult
			{
			public:
				// default constructor
				ChannelResult();

				ChannelResult(const ChannelResult& src);

				ChannelResult& operator=(const ChannelResult& src);
			
				// destructor
				~ChannelResult();
			
				// Get the pass and fail channels.
				// output:
				// 		passChnl   - pass channel number
				// 		failChnl   - fail channel number
				void getResult(LTXC::Cosmos::BitMask& passChnls, LTXC::Cosmos::BitMask& failChnls) const;
			
				// Collect pased and failed channels.
				// Pass and fail channels oh this object will be added to passChnl and failChnl accordingly
				// the TaskResult::mergeChannels() function will be use this function when doing merge
				// output:
				// 		passChnl - pass channel numbers
				// 		failChnl - fail channel numbers
				void collectChnls(LTXC::Cosmos::BitMask& passChnl, LTXC::Cosmos::BitMask& failChnl) const ; 
			
				// Remove the given pass and fail channels from pass or fail lists of this object if they exist
				// return true if the pass and fail lists of this object become empty
				// the TaskResult::mergeChannels() function will be use this function when doing merge
				// in/out:
				// 		passChnl - pass channel numbers, 
				// 					all channels which exist in pass or fail lists 
				// 					of this object will be removed form passChnl 
				// 		failChnl - fail channel numbers,
				// 					all channels which exist in pass or fail lists 
				// 					of this object will be removed form failChnl 
				bool removeChannnels(LTXC::Cosmos::BitMask& passChnls, LTXC::Cosmos::BitMask& failChnls);
			
				// return timestamp of the results
				time_t rsultTime() const {return m_time;}
			
				// Set results for given timestamp
				// input:
				// 		time   		- result timestamp
				// 		passChnls 	- pass channel numbers
				// 		failChnls 	- fail channel numbers
				void setResults(time_t time, LTXC::Cosmos::BitMask& passChnls, LTXC::Cosmos::BitMask& failChnls);

				// add results 
				//  input:
				// 		passChnls 	- pass channel numbers
				// 		failChnls 	- fail channel numbers
				void addResults(const LTXC::Cosmos::BitMask* passChnls, const LTXC::Cosmos::BitMask* failChnls);


				//
				// Save the results to a file.
				void saveResults(std::fstream& filestr);
			
				const LTXC::Cosmos::BitMask* passChannels() const {return m_pass;};
			
				const LTXC::Cosmos::BitMask* failChannels() const {return m_fail;};

				static bool processTimestamp(const LTXC::Cosmos::XmlParser::TagSection *secTag, 
									  std::string& time, std::string& pass, std::string& fail, std::string& err); 
			

				void dump();

			private:
				// Results timestamp
				time_t m_time;
			
				// Pass channels
				LTXC::Cosmos::BitMask* m_pass;
			
				// Fail channels
				LTXC::Cosmos::BitMask* m_fail;
			};

			typedef std::list<ChannelResult> ChannelResultList;
			
			//-----------------------------------------------------------
			//	TaskResult
			//-----------------------------------------------------------
			// class TaskResult holds channels' result for patricular task 
			// This class will be used in the LTXC::DCV::PDB::SlotResult class 
			// 
			class TaskResult
			{
			public:
				// Constructor
				TaskResult() {};
			
				// Destructor
				~TaskResult();
			
				// Set pass and fail channels for given timestamp
				// input:
				// 		time   - requested timestamp 
				// 		passChnls - pass channel numbers
				// 		failChnls - fail channel numbers
				void setChannels(time_t time, LTXC::Cosmos::BitMask& passChnls, LTXC::Cosmos::BitMask& failChnls);

				// Clear (remove) all data for a given TaskResult.
				void clearChannels();

				// Get result for given timestamp, channel number.
				// Return true if the rwquested data is found, oterwise false
				// input:
				// 		time   - requested timestamp 
				//					(any result with time stamp >= 'time' will be returned)
				// output:
				// 		lastRun   - last run timestamp	
				// 		passChnls - pass channel numbers
				// 		failChnls - fail channel numbers
				// 
				void getChannels(time_t time, time_t& lastRun, LTXC::Cosmos::BitMask& passChnls, LTXC::Cosmos::BitMask& failChnls);
			
				// Merge channels result from the given TaskResult object to this object:
				//   remove all obsolete results from given TaskResult object (obsolete means a 
				//   result with an older timestamp for the same channel) and
				//   add the remaining for which there are no new results in this object
				// in/out:
				// 		taskResult - task results to be merged to
				void mergeChannels(TaskResult& taskResult);
			
				// add result for given timestamp, pass and/or fail channels
				// input:
				// 		time   - result requested timestamp 
				// 		passChnls - pass channel numbers
				// 		failChnls - fail channel numbers
				bool addResult(const std::string& strTime, LTXC::Cosmos::BitMask& passChnls, LTXC::Cosmos::BitMask& failChnls, std::string& err);
			
				void saveTaskResult(std::fstream& filestr);

				void dump();

			private:
				// Results of channels
				ChannelResultList m_resultList;
			
			private:
				// Disallow copies of any kind.
				TaskResult(const TaskResult& src);
				TaskResult& operator=(const TaskResult& src);
			};
			
			//-----------------------------------------------------------
			//	SlotResult
			//-----------------------------------------------------------
			// class SlotResult holds tasks' results for patricular slot.
			// This class will be used in the LTXC::DCV::PDB::PersistentDb class 
			// 
			class SlotResult
			{
			public:
				// Costructor from slot number, on slot installed board part number and serial number  
				SlotResult(int slot, const std::string& partNumber, const std::string& serialNumber);
			
				// Destructor
				~SlotResult();
			
				// Check for matching to given part number and serial number
				bool isMatch(std::string& partNumber, std::string& serialNumber)
				{
					return m_partNumber == partNumber && m_serialNumber == serialNumber;
				}
			
				// Set pass and fail channels for given task, timestamp
				// input:
				// 		taskInd - task PersistentDb internal index 
				// 		time    - requested timestamp 
				// 		passChannels - pass channel numbers
				// 		failChannels - fail channel numbers
				void setSlotResults(int taskInd, time_t time,
								   const std::string& passChannels, const std::string& failChannels);

				// Clear all results for a given task.
				// input:
				//     taskInd - task PersistentDb internal index 
				void clearSlotResults(int taskInd);


				// Get result for given task, slot number, channel number and timestamp
				// return true if the rwquested data is found, oterwise false
				// input:
				// 		taskInd - task PersistentDb internal index 
				// 		time   - requested timestamp 
				//					(any result with time stamp >= 'time' will be returned)
				// output:
				// 		lastRun   - last run timestamp	
				// 		passChnls - pass channel numbers
				// 		failChnls - fail channel numbers
				bool getSlotChannels(int taskInd, time_t time, 
									 time_t& lastRun, 
									 LTXC::Cosmos::BitMask& passChnls, 
									 LTXC::Cosmos::BitMask& failChnls);

				// slotFileName() returns slot PDB file name string
				std::string slotFileName();

				// Save Slot results to XML file
				// with name slot<SlotNumer>_<PartNumber>_<SerialNumber>.xml.
				// If there is file with same name overwrite it.
				// If there is file with name which contains the same slot number 
				// but different part number and/or serial number remove it before 
				// saving the new file.
				void saveSlotResult();
			
				// Load Slot results from XML file with name 
				// slot<SlotNumer>_<PartNumber>_<SerialNumber>.xml
				// to m_active if the the file exists otherwise m_active will remain empty. 
				// It is done on first request to save the results.
				int loadSlotResult();
			
				// Process an entire slot worth of data (i.e. one XML file).
				void processTaskList(const LTXC::Cosmos::XmlParser::TagList &tagList); 

				int slotNumber() {return m_slot;}

				enum ELoadState
				{
					LS_NOT_LOADED,
					LS_LOAD,
					LS_LOADING,
					LS_LOADED
				};

				enum ESaveState
				{
					SS_NOT_MODIFIED,
					SS_MODIFIED,
					SS_SAVE,
					SS_SAVING
				};

#ifdef VERBOSE
				void setLoadState(ELoadState eLoadState);
#else
				void setLoadState(ELoadState eLoadState) {m_eLoadState = eLoadState;};
#endif

				ELoadState getLoadState() const { return m_eLoadState;};

#ifdef VERBOSE
				void setSaveState(ESaveState eSaveState) ;
#else
				void setSaveState(ESaveState eSaveState){m_eSaveState = eSaveState;};
#endif
				ESaveState getSaveState() const { return m_eSaveState;};

				bool isSavedToFile() {return !m_save;}
			
			private:
				// Check the validity of pass and fail channel lists for writing to PDB. 
				// Report error in the ErrorTool.
				// The channels are in pass and in fail channel lists 
				// will be removed from pass channel list
				// input:
				// 		slot	 - UTL slot number
				// 		taskName - task description internal name
				// 		passChannels - pass channel numbers text
				// 		failChannels - fail channel numbers text
				// 		bXml - true if the source is XML file, otherwise false
				// inout:
				// 		passChnls - pass channel numbers
				// 		failChnls - fail channel numbers
				void chkPassFailChnlValidity(int slot, 
											 const std::string& taskName, 
											 const std::string& passChannels, 
											 const std::string& failChannels, 
											 bool bXml,
											 LTXC::Cosmos::BitMask& passChnls, 
											 LTXC::Cosmos::BitMask& failChnls);

				// merge saved data with new data
				void mergeFile();
			
				// generate XML file.
				void saveFile();

				// Process one section (task) of XML data from PDB and convert
				// to internal data structures.
				void processTask(LTXC::Cosmos::XmlParser::TagSection *secTag); 
			
			private:
				// slot number
				int m_slot;
			
				// on slot installed board part number
				std::string m_partNumber;
			
				// on slot installed board serial number
				std::string m_serialNumber;
			
				// key is Task PDB index
				typedef std::map<int,TaskResult*> TaskResultMap;
			
				// m_active is for setting/getting new results to memory until 
				// save time (The results will be saved to file peridicaly) . 
				// On save time its contant is moved to m_merge and it becoms empty.
				TaskResultMap* m_active;
			
				// m_merge is for holding the copy of saved data 
				// in memory for quickly getting results since last save to file.
				// On save time its content is moved to m_save and 
				// m_merge gets the content of m_active and merges m_save's data with himself,
				// then its content again is copied to m_save for saving
				// m_merge is multi-threaded:  the SMC+ may be reading from this
				// map (via the provided API's) while the PDB is writing to it (for doing
				// a merge).
				TaskResultMap* m_merge;
			
				// m_save is for temprary use:
				// Until save time it is NULL. 
				// On save time it receives the data from m_merge, then merges 
				// that data back into m_merge, after m_merge has received the new data 
				// from m_active. Then it again receives the merged data from m_merge 
				// for saving. After saving it is cleared.
				// m_save is multi-threaded:  the SMC+ may be reading from this
				// map (via the provided API's) while the PDB is removing data from it (for doing
				// a merge).
			
				TaskResultMap* m_save;
			
				ELoadState m_eLoadState;

				ESaveState m_eSaveState;

			private:
				// Disallow copies of any kind.
				SlotResult(const SlotResult& src);
				SlotResult& operator=(const SlotResult& src);
			};
	
			//-----------------------------------------------------------
			//	PersistentDb
			//-----------------------------------------------------------
			// class PersistentDb holds tasks' results for all slots returned by TesterBus.
			// This class will be used in the LTXC::DCV::PDB::PdbCapFactory class
			// 
			class PersistentDb
			{
				// key is slot number
				// value is PDB file name of the slot
				typedef std::map <int, std::string> SlotBoardMap;

				//-----------------------------------------------------------
				//	PdbThread
				//-----------------------------------------------------------
				class PdbThread : public LTXC::Cosmos::BasicThread 
				{
					void Exec();

				public:
					typedef void *(*PthreadFunc)(void*);

					void createThread();

					SlotBoardMap& replacedBoards(){return m_replacedBoards;};

					PdbThread(PthreadFunc start_routine, const std::string& name) : 
						BasicThread(name), m_pthreadFunc(start_routine) {};

					virtual ~PdbThread(); 

				private:
					// thread start function
					PthreadFunc m_pthreadFunc;

					// Map of boards filenames which need to be replaced
					SlotBoardMap m_replacedBoards;

				private: // Disallow copies of any kind at base-class level.

					PdbThread(const PdbThread&);

					PdbThread &operator=(const PdbThread&);
				};

			public:
				static PersistentDb* getInstance();

				LTXC::Cosmos::Mutex m_mtxPdb;
			
				PersistentDb();
			
				~PersistentDb();

				typedef std::list<int> SlotNumList;

				// initialize the PDB
                void initializePdb();

				// Set pass and fail channels for given task name, slot number and timestamp
				// input:
				//      taskName - task description internal name
				//      calInt   - cal expiration interval in hours
				//      slotCal  - true if task is slot-to-slot cal, false otherwise
				//      slot     - UTL slot number
				//      time     - timestamp
				//      passChannels - pass channel numbers
				//      failChannels - fail channel numbers
				void setSlotTaskResult(const std::string& taskName, int calInt, bool slotCal, int slot, time_t time,
								   const std::string& passChannels, const std::string& failChannels);

				// Clear (remove) all result data for a given task name and slot, regardless of timestamp.
				// input:
				//      taskName - task description internal name
				//      slot     - UTL slot number
				void clearSlotTaskResult(const std::string& taskName, int slot);


				// Get channels' results for given task name, slot number and timestamp
				// return true if the rwquested data is found, oterwise false
				// input:
				// 		taskName - UDS task description internal name
				// 		slot	 - UTL slot number
				// 		time   	 - requested timestamp 
				//					(any result with time stamp >= 'time' will be returned)
				// output:
				// 		lastRun   - last run timestamp	
				// 		passChnls - collected pass channel numbers which timestamps >= time
				// 		failChnls - collected fail channel numbers which timestamps >= time
				bool getSlotTaskResult(const std::string& taskName, int slot, time_t time,
								   time_t& lastRun, LTXC::Cosmos::BitMask& passChnls, LTXC::Cosmos::BitMask& failChnls);
			
				// Returns task PDB internal index.
				// if taskName not registred then register it
				// input 
				// 		taskName - UDS task description internal name
				int setTaskPdbIndex(const std::string& taskName);
			
				int getTaskPdbIndex(const std::string& taskName)
				{
					TaskNameMap::iterator itr = m_TaskNameMap.find(taskName);
					return itr == m_TaskNameMap.end() ? -1 : itr->second;
				};

				const std::string&  taskName(int task);

				// Set (or return) the calibration interval (in hours)
				// associated with a given task in the PDB record.
				void setTaskCalInt(int task, int calInt) {m_TaskIndexCalIntMap[task] = calInt;};
				int getTaskCalInt(int task) {return m_TaskIndexCalIntMap[task];};

				// Set (or return) a flag indicating whether the task results
				// record is for a slot-to-slot cal task (for a digital
				// instrument).
				void setSlot2SlotFlag(int task, bool f) {m_TaskIndexSlotCalMap[task] = f;};
				bool getSlot2SlotFlag(int task) {return m_TaskIndexSlotCalMap[task];};

				// Set (or return) the software release name associated with a
				// given task in the PDB record.
				void setTaskReleaseName(int task, std::string rel) {m_TaskIndexReleaseNameMap[task] = rel;};
				std::string getTaskReleaseName(int task) {return m_TaskIndexReleaseNameMap[task];};

				void dumpPersistentDb();

				// thread run function to save data to persistent database files.  
				static void* saveResults(void* unused);

				// thread run function to load data from persistent database files.  
				static void* loadResults(void* unused);

				// check if slot has been installed by board
				// if any slot is not installed the exception will be thrown
				// input 
				// 		arrSlots - array of slot numbers
				void checkSlotInsall(const LTXC::Cosmos::ConstArrayOfInt &arrSlots);

				// load data from persistent database files for given slots.
				// loadResults is called from SMC+.
				// input:
				// 		arrSlots - array of slot numbers 
				void loadPdb(LTXC::Cosmos::ArrayOfInt &arrSlots);

				bool isLoaded();

				const std::string& getPdbPath() {return m_pdbPathName;};

				// save data to persistent database files .
				void savePdb();

				bool isSaved();

				// thread run function to update persistent database files.  
				static void* updatePdb(void* arg);

				// collects the slots which has been modified since last save into m_saveSlots
				void getModifiedSlots(SlotBoardMap& replacedBoards);

				// Return true if calibration has expired for any task in the given
				// list of slots.
				bool checkCalExpired(LTXC::Cosmos::ArrayOfInt &arrSlots);

				// Return true if slot-to-slot cal is valid for all slots in
				// the list.  Here, "valid" means all slots were calibrated
				// within approx 1 minute of each other.  Each cage will be
				// checked separately (because that's how DiamondX slot cal
				// works), and checkSlot2SlotCalValid will return true only if
				// both cages are independently valid.
				bool checkSlot2SlotCalValid(LTXC::Cosmos::ArrayOfInt &arrSlots);

				// Return the saved cal interval for the given slot.
				// Limitations:  this returns the cal interval for the first task
				// found.  If multiple tasks have different cal intervals, this will
				// not detect it.
				// Return value is cal interval in hours; -1 means no cal interval is
				// defined / saved in PDB.
				int getCalIntervalPerSlot(int const slot);

				// Return the saved software release name (if any) for the
				// given slot.  If no release name was found, this returns the
				// empty string ("").
				// Limitations:  this returns the release name for the first task
				// found.  If multiple tasks have different release names, this will
				// not detect it.
				std::string getReleaseNamePerSlot(int const slot);

				// Return true if any calibration task for the current slot has a
				// failure recorded in the PDB.  If all cal tasks passed, false is
				// returned.  Non-calibration task results are not considered.  A
				// calibration task is one for which the "CalInt" attribute is present
				// in the XML.
				bool getCalFailStatusPerSlot(int const slot);

			private:
				// sleep the thread for some time before next save
				// sleepTime - sleep time
				static int threadSleep (time_t sleepTime);
			
				// remove the replaced board PDB files
				void rmReplacedBoardFiles(SlotBoardMap& replacedBoards);
			
				void setPdbPath();

				typedef std::list < PdbThread* > PdbThreadList;

				void removeExitedThreads(PdbThreadList& pdbThreadList);

			private:

				// key is TaskDesc internal name (i.e. the internal task name from the XML
				// task description file).
				// value is TaskDesc index in PDB
				typedef std::map <const std::string,int> TaskNameMap;
			
				// m_TaskNameMap is for using task indexes in all classes instead of strings
				TaskNameMap m_TaskNameMap;
			
				// key is TaskDesc index in PDB
				// value is TaskDesc internal name (i.e. the internal task name from the XML
				// task description file).
				typedef std::map <int, std::string> TaskIndexMap;

				TaskIndexMap m_TaskIndexMap;
			
				// Key is task index (from the shmem list of UDS tasks).
				// Second is the calibration interval (if any) associated
				// with that task in the PDB record.
				typedef std::map <int, int> TaskIndexCalIntMap;
				TaskIndexCalIntMap m_TaskIndexCalIntMap;

				// Key is task index (from the shmem list of UDS tasks).
				// Second is the software release name (if any) associated
				// with that task in the PDB record.
				typedef std::map <int, std::string> TaskIndexReleaseMap;
				TaskIndexReleaseMap m_TaskIndexReleaseNameMap;

				// Key is task index (from the shmem list of UDS tasks).
				// Second is a flag indicating whether the task results
				// record is for a slot-to-slot cal task.
				typedef std::map <int, bool> TaskIndexSlotCalMap;
				TaskIndexSlotCalMap m_TaskIndexSlotCalMap;
			
				// key is slot number
				// value is SlotResult pointer
				typedef std::map<int, SlotResult*> SlotsResult;
			
				// m_slotsResult is for holding all slots' results
				SlotsResult m_slotsResult;
			
				std::string m_pdbPathName;
			
				SlotNumList m_loadSlots;

				SlotNumList m_saveSlots;

				PdbThreadList m_loadPdbThreads;

				PdbThreadList m_savePdbThreads;

				// Sync Save thread
				PdbThread m_saveThread;

				// Sync Save thread done flag
				bool m_SyncSaveDone;

			private:
				static PersistentDb *m_pPersistentDb;

				// Disallow copies of any kind.
				PersistentDb(const PersistentDb& src);
				PersistentDb& operator=(const PersistentDb& src);
			};
		}
	}
}
