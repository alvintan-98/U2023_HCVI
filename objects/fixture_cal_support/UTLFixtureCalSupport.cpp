
#include "UTL_FixtureCalSupport.h"

using namespace LTXC;
bool UTLFixtureCalSupport::debug = false;

std::vector<fixutureCalRequirements> singleExecTasks = {FixtureCalRemoveDUT, FixtureCalReplaceDUT, FixtureCalRemoveLB, FixtureCalReplaceLB};

UTLFixtureCalSupport::UTLFixtureCalSupport()
{
    debug=(getenv("FIXTURE_CAL_DEBUG") != NULL);
}

UTLFixtureCalSupport::~UTLFixtureCalSupport()
{
}

// create the merged task list given the task requirements for each driver. This is used
// by the UTL_CalibrateFixture method to create a merge list of the requirements for each
// driver.
bool UTLFixtureCalSupport::
createMergedOrderedTasks(std::map <int, std::vector<fixutureCalRequirements>>& taskRquirements,
			 std::vector<fixutureCalRequirements>& mergedOrderedTasks)
{
    bool mergeStatus = true;
    
    std::vector<std::vector<fixutureCalRequirements>> preTasks;
    std::vector<std::vector<fixutureCalRequirements>> postTasks;
    std::vector<fixutureCalRequirements> mergedList;
    std::vector<fixutureCalRequirements> orderedTasks;
    std::vector<fixutureCalRequirements>::iterator findIter;
    fixutureCalRequirements task;

    if (debug)
	displayRequirements(taskRquirements);
    
    // add the requirements to the mergedList and update the preTasks and postTasks;
    for (std::map<int, std::vector<fixutureCalRequirements>>::iterator instIter = taskRquirements.begin(); instIter !=  taskRquirements.end(); instIter++) {
	std::vector<fixutureCalRequirements>& taskList = instIter->second;
	fixutureCalRequirements previousTask = FixtureCalNoTask;
	fixutureCalRequirements  postTask = FixtureCalNoTask;
	int previousMergedIndex = -1;
	for (std::vector<fixutureCalRequirements>::iterator tasksIter = taskList.begin(); tasksIter != taskList.end(); tasksIter++) {
	    task = *tasksIter;
	    if (previousMergedIndex >= 0) {
		// update the postTask for the previous entry
		findIter = std::find(postTasks[previousMergedIndex].begin(), postTasks[previousMergedIndex].end(), task);
		if (findIter == postTasks[previousMergedIndex].end())
		    postTasks[previousMergedIndex].push_back(task);
	    }
	    findIter = find(mergedList.begin(), mergedList.end(), task);
	    if (findIter != mergedList.end()) {
		// task was found in the list, just update the previousTask and postTask info in the merged list
		int mergeIndex = findIter - mergedList.begin();
		findIter = std::find(preTasks[mergeIndex].begin(), preTasks[mergeIndex].end(), previousTask);
		if (findIter == preTasks[mergeIndex].end())
		    preTasks[mergeIndex].push_back(previousTask);
		previousMergedIndex = mergeIndex;
	    }
	    else {
		// task not found the merge list add it to the list, and add entries in the preTasks an postTasks
		mergedList.push_back(task);
		std::vector<fixutureCalRequirements> pre;
		pre.push_back(previousTask);
		preTasks.push_back(pre);
		std::vector<fixutureCalRequirements> post;
		post.push_back(postTask);
		postTasks.push_back(post);
	        previousMergedIndex = mergedList.size()-1;
	    }
	    previousTask = task;
	}
    }
    // remove extra NoTask entries from postTaks
    for (std::vector<std::vector<fixutureCalRequirements>>::iterator piter = postTasks.begin(); piter != postTasks.end(); piter++) {
	if (piter->size() > 1)
	    piter->erase(piter->begin());
    }

    //    if (debug)
    //	dumpMergedList(mergedList, preTasks, postTasks);
    
    mergeStatus = CreateOrderedTasks(mergedList, preTasks, postTasks, mergedOrderedTasks);
    return mergeStatus;

}

bool UTLFixtureCalSupport::
createMergedOrderedTasks(std::map <std::string, std::vector<fixutureCalRequirements>>& taskRquirements,
			 std::vector<fixutureCalRequirements>& mergedOrderedTasks)
{
    bool mergeStatus = true;
    
    std::vector<std::vector<fixutureCalRequirements>> preTasks;
    std::vector<std::vector<fixutureCalRequirements>> postTasks;
    std::vector<fixutureCalRequirements> mergedList;
    std::vector<fixutureCalRequirements> orderedTasks;
    std::vector<fixutureCalRequirements>::iterator findIter;
    fixutureCalRequirements task;

    if (debug)
	displayRequirements(taskRquirements);
    
    // add the requirements to the mergedList and update the preTasks and postTasks;
    for (std::map<std::string, std::vector<fixutureCalRequirements>>::iterator instIter = taskRquirements.begin(); instIter !=  taskRquirements.end(); instIter++) {
	std::vector<fixutureCalRequirements>& taskList = instIter->second;
	fixutureCalRequirements previousTask = FixtureCalNoTask;
	fixutureCalRequirements  postTask = FixtureCalNoTask;
	int previousMergedIndex = -1;
	for (std::vector<fixutureCalRequirements>::iterator tasksIter = taskList.begin(); tasksIter != taskList.end(); tasksIter++) {
	    task = *tasksIter;
	    if (previousMergedIndex >= 0) {
		// update the postTask for the previous entry
		findIter = std::find(postTasks[previousMergedIndex].begin(), postTasks[previousMergedIndex].end(), task);
		if (findIter == postTasks[previousMergedIndex].end())
		    postTasks[previousMergedIndex].push_back(task);
	    }
	    findIter = find(mergedList.begin(), mergedList.end(), task);
	    if (findIter != mergedList.end()) {
		// task was found in the list, just update the previousTask and postTask info in the merged list
		int mergeIndex = findIter - mergedList.begin();
		findIter = std::find(preTasks[mergeIndex].begin(), preTasks[mergeIndex].end(), previousTask);
		if (findIter == preTasks[mergeIndex].end())
		    preTasks[mergeIndex].push_back(previousTask);
		previousMergedIndex = mergeIndex;
	    }
	    else {
		// task not found the merge list add it to the list, and add entries in the preTasks an postTasks
		mergedList.push_back(task);
		std::vector<fixutureCalRequirements> pre;
		pre.push_back(previousTask);
		preTasks.push_back(pre);
		std::vector<fixutureCalRequirements> post;
		post.push_back(postTask);
		postTasks.push_back(post);
	        previousMergedIndex = mergedList.size()-1;
	    }
	    previousTask = task;
	}
    }
    // remove extra NoTask entries from postTaks
    for (std::vector<std::vector<fixutureCalRequirements>>::iterator piter = postTasks.begin(); piter != postTasks.end(); piter++) {
	if (piter->size() > 1)
	    piter->erase(piter->begin());
    }

    //    if (debug)
    //	dumpMergedList(mergedList, preTasks, postTasks);
    
    mergeStatus = CreateOrderedTasks(mergedList, preTasks, postTasks, mergedOrderedTasks);
    return mergeStatus;
}


// create the sequence order for the non-instancing verison of the fixtureCal. This creates
// a vector which has the merged taks and the execution requirements for the non-instancing
// code.
void UTLFixtureCalSupport::createSequenceOrder(std::vector<fixutureCalRequirements>& mergedOrderedTasks,
					       std::vector<std::pair<fixutureCalRequirements, bool>>& sequenceData)
{
    for (std::vector<fixutureCalRequirements>::iterator Iter = mergedOrderedTasks.begin(); Iter != mergedOrderedTasks.end(); Iter++) {
	fixutureCalRequirements task = *Iter;
	std::pair pairData(task, true);
	sequenceData.push_back(pairData);
    }
}

    
// create the sequence order lists for each  of the instances. The requirements for each instances
// are given in the task requirements. This is used by the server programs for MIU processing to
// run fixture calibration while running in instancing mode.  The server gets the requirements for
// each instances, and create the sequence order for each instance.
bool UTLFixtureCalSupport::
createSequenceOrders(std::map <int, std::vector<fixutureCalRequirements>>& taskRquirements,
		     std::map <int, std::vector<std::pair<fixutureCalRequirements, bool>>>& sequenceData)
{
    std::vector<fixutureCalRequirements> orderedTasks;
    bool mergeStatus  = createMergedOrderedTasks(taskRquirements, orderedTasks);
    if (mergeStatus == true) {
	std::map<int, bool> execState;
	for (std::vector<fixutureCalRequirements>::iterator eIter = singleExecTasks.begin(); eIter != singleExecTasks.end(); eIter++) {
	    fixutureCalRequirements task = *eIter;
	    execState[task] = true;
	}
	
	
	// create the sequence task order per instance

	std::vector<fixutureCalRequirements>::iterator findIter;
	for (std::map<int, std::vector<fixutureCalRequirements>>::iterator instIter = taskRquirements.begin(); instIter !=  taskRquirements.end(); instIter++) {
	    int inst = instIter->first;
	    std::vector<std::pair<fixutureCalRequirements, bool>> taskData;
	    std::vector<fixutureCalRequirements>& taskList = instIter->second;
	    for (std::vector<fixutureCalRequirements>::iterator Iter = orderedTasks.begin(); Iter != orderedTasks.end(); Iter++) {
		fixutureCalRequirements task = *Iter;
		findIter = std::find(taskList.begin(), taskList.end(), task);
		bool execute = false;
		if (findIter != taskList.end()) {
		    std::map<int, bool>::iterator mapIter = execState.find(task);
		    if (mapIter == execState.end() || (mapIter->second == true))
			execute = true;
		    if (mapIter != execState.end())
			mapIter->second = false;
		}
		std::pair pairData(task, execute);
		taskData.push_back(pairData);
	    }
	    sequenceData[inst] = taskData;
	}
    }
    
    return mergeStatus;

}
       
    

// Given the merged task list, the preTask and postTasks this method create the ordered
// list of tasks. The return value is the status and will be true if the orderList is
// created with no errors, and false if it is not possible to create an ordered list.
bool UTLFixtureCalSupport::
CreateOrderedTasks(std::vector<fixutureCalRequirements>& mergedList,
		   std::vector<std::vector<fixutureCalRequirements>>& preTasks,
		   std::vector<std::vector<fixutureCalRequirements>>& postTasks,
		   std::vector<fixutureCalRequirements>& orderedList)
{
    orderedList.clear();
    std::vector<fixutureCalRequirements>::iterator findIter;
    for (std::vector<fixutureCalRequirements>::iterator miter = mergedList.begin(); miter != mergedList.end(); miter++) {
	fixutureCalRequirements currentTask = *miter;
	int mergedIndex = miter - mergedList.begin();
	bool addCurrentTask = true;
	for (std::vector<fixutureCalRequirements>::iterator preIter = preTasks[mergedIndex].begin(); preIter != preTasks[mergedIndex].end(); preIter++) {
	    fixutureCalRequirements previousTask = *preIter;
	    if (previousTask != FixtureCalNoTask) {
		// see if previous task is already in the orderedList
		findIter = std::find(orderedList.begin(), orderedList.end(), previousTask);
		if (findIter != orderedList.end()) {
		    // previous task was found ordered list
		    int findIndex = findIter - orderedList.begin();
		    if (findIndex < orderedList.size()-1) {
			// found the previousTask in the ordered list more the one entry before the current entry

			// the previous task already exist in the list, move the current task after it
			if (preTasks[mergedIndex].size() == 1) {
			    // previous tasks only contain one entry move the currentTask up
			    std::vector<fixutureCalRequirements>::iterator findIter2 = std::find(orderedList.begin(), orderedList.end(), currentTask);
			    if (findIter2 != orderedList.end()) {
				// remove existing entry first, then add it back (moving it )
				orderedList.erase(findIter2);
			    }
			    
			    orderedList.insert(findIter+1, currentTask);
			    addCurrentTask = false;
			}
			else {
			    // previousTasks have multiple entries, add then all before the currentTask entry
			    //			    if (
			    //			    orderedList.push_back(previousTask);
			}
		    }
		}
		else {
		    // previousTask was not in the ordered list add it before the currentTask
		    orderedList.push_back(previousTask);
		}
	    }
	}

	if (addCurrentTask)
	    orderedList.push_back(currentTask);
    }

    if (debug)
	dumpOrderedTasks(orderedList);
    bool status = verifySequence(orderedList, mergedList, preTasks, postTasks);
    return status;

}

// This method verifies the orderedList meets all the requirements based on mergedList
// preTask and postTasks. If the requirments are met true is returned. If the ordered
// list does not meet the requirements false is returned.
bool UTLFixtureCalSupport::
verifySequence(std::vector<fixutureCalRequirements>& orderedList,
	       std::vector<fixutureCalRequirements>& mergedList,
	       std::vector<std::vector<fixutureCalRequirements>> preTasks,
	       std::vector<std::vector<fixutureCalRequirements>> postTasks)
{
    bool status = true;
    int listSize = orderedList.size();
    std::vector<fixutureCalRequirements>::iterator findIter;
    for (std::vector<fixutureCalRequirements>::iterator iter = orderedList.begin(); iter != orderedList.end() && status == true; iter++) {
	fixutureCalRequirements currentTask = *iter;
	int oindex = iter-orderedList.begin();
	findIter = std::find(mergedList.begin(), mergedList.end(), currentTask);
	int mergeIndex =-1;
	if (findIter != mergedList.end()) {
	    mergeIndex = findIter-mergedList.begin();
	}
	else
	    return false;
	
	
	// check perTasks for this entry
	for (std::vector<fixutureCalRequirements>::iterator preIter = preTasks[mergeIndex].begin(); preIter != preTasks[mergeIndex].end() && status == true; preIter++) {
	    fixutureCalRequirements& previousTask = *preIter;
	    if (previousTask != FixtureCalNoTask) {
		findIter = std::find(orderedList.begin(), orderedList.end(), previousTask);
		if (findIter != orderedList.end()) {
		    int findIndex = findIter - orderedList.begin();
		    if (findIndex > oindex)
			status = false;
		}
	    }
	}
	    
	// check postTasks for this entry
	for (std::vector<fixutureCalRequirements>::iterator postIter = postTasks[mergeIndex].begin(); postIter != postTasks[mergeIndex].end() && status == true; postIter++) {
	    fixutureCalRequirements& postTask = *postIter;
	    if (postTask != FixtureCalNoTask) {
		findIter = std::find(orderedList.begin(), orderedList.end(), postTask);
		if (findIter != orderedList.end()) {
		    int findIndex = findIter - orderedList.begin();
		    if (findIndex < oindex)
			status = false;
		}
	    }
	}
    }
    return status;

}

// returns a string which represents the task
std::string UTLFixtureCalSupport::
getTaskName(fixutureCalRequirements task)
{
    std::string taskName;
    
    switch (task) {
    case FixtureCalNoTask:
	taskName = std::string("NoTask           ");
	break;
    case FixtureCalRemoveDUT:
	taskName = std::string("RemoveDUT        ");
	break;
    case FixtureCalPreTDR:
	taskName = std::string("PreTDR           ");
	break;
    case FixtureCalExecuteTDR:
	taskName = std::string("ExecuteTDR       ");
	break;
    case FixtureCalPostTDR:
	taskName = std::string("PostTDR          ");
	break;
    case FixtureCalLoadToHW:
	taskName = std::string("LoadToHW         ");
	break;
    case FixtureCalCheckErrors:
	taskName = std::string("CheckErrors      ");
	break;
    case FixtureCalReplaceDUT:
	taskName = std::string("ReplaceDUT       ");
	break;
    case FixtureCalPreTDRNoLB:
	taskName = std::string("PreTDRNoLB       ");
	break;
    case FixtureCalRemoveLB:
	taskName = std::string("RemoveLoadboard  ");
	break;
    case FixtureCalExecuteTDRNoLB:
	taskName = std::string("ExecuteTDRNoLB   ");
	break;
    case FixtureCalReplaceLB:
	taskName = std::string("ReplaceLoadboard ");
	break;
    case FixtureCalPostTDRNoLB:
	taskName = std::string("PostTDRNoLB      ");
	break;
    }

    return taskName;

}

// debug dump for the sequenceOrderData to std::cout, used for debug purposes.
void UTLFixtureCalSupport::
dumpSequenceOrders(std::map<int, std::vector<std::pair<fixutureCalRequirements, bool>>>& sequenceData)
{
    for (std::map<int, std::vector<std::pair<fixutureCalRequirements, bool>>>::iterator seqIter = sequenceData.begin(); seqIter != sequenceData.end(); seqIter++) {
	std::vector<std::pair<fixutureCalRequirements, bool>>& seqData = seqIter->second;
	int inst = seqIter->first;
	int step = 0;
	std::cout << "inst[" << inst << "] =" << std::endl;
	for (std::vector<std::pair<fixutureCalRequirements, bool>>::iterator seqStepIter = seqData.begin(); seqStepIter != seqData.end(); seqStepIter++) {
	    std::pair<fixutureCalRequirements, bool>& stepData = *seqStepIter;
	    fixutureCalRequirements task = stepData.first;
	    bool action = stepData.second;
	    std::cout << "   step[" << step << "] = " << getTaskName(task) << " = " << action << std::endl;
	    step++;
	}
	std::cout << std::endl;
    }

}
    
// debug dump forthe task list to std::cout, used for debug purposes.
void UTLFixtureCalSupport::
dumpOrderedTasks(std::vector<fixutureCalRequirements> orderedTasks)
{
    int index = 0;
    for (std::vector<fixutureCalRequirements>::iterator Iter = orderedTasks.begin(); Iter != orderedTasks.end(); Iter++) {
	fixutureCalRequirements task = *Iter;
	std::cout << "orderedTasks[" << index << "] = " << getTaskName(task) << std::endl;
	index++;
    }

    std::cout << std::endl;
}

// debug dump for themergedList info to std::cout, used for debug purposes
void UTLFixtureCalSupport::
dumpMergedList(std::vector<fixutureCalRequirements>& mergedList,
	       std::vector<std::vector<fixutureCalRequirements>>& preTasks,
	       std::vector<std::vector<fixutureCalRequirements>>& postTasks)
{
    int numElements = mergedList.size();
    for (int index = 0; index < numElements; index++) {
	fixutureCalRequirements task = mergedList[index];
	std::cout << "mergedList[" << index << "] task = " << getTaskName(task);
	std::cout << ", \tPreTasks = ";
	for (std::vector<fixutureCalRequirements>::iterator preIter = preTasks[index].begin(); preIter != preTasks[index].end(); preIter++) {
	    std::cout << getTaskName(*preIter) << ", ";
	}
	std::cout << "\tPostTasks = ";
	for (std::vector<fixutureCalRequirements>::iterator postIter = postTasks[index].begin(); postIter != postTasks[index].end(); postIter++) {
	    std::cout << getTaskName(*postIter) << ", ";
	} 
	std::cout << std::endl;
	std::cout << std::endl;
    }

}
    
// debug dump for requirements map object
void UTLFixtureCalSupport::
displayRequirements(std::map<int, std::vector<fixutureCalRequirements>>& taskRquirements)
{
    for (std::map<int, std::vector<fixutureCalRequirements>>::iterator instIter = taskRquirements.begin(); instIter !=  taskRquirements.end(); instIter++) {
	int inst = instIter->first;
	std::cout << "instrument[" << inst << "] tasks" << std::endl;
	std::vector<fixutureCalRequirements>& taskList = instIter->second;
	int taskIndex = 0;
	for (std::vector<fixutureCalRequirements>::iterator tasksIter = taskList.begin(); tasksIter != taskList.end(); tasksIter++) {
	    fixutureCalRequirements task = *tasksIter;
	    std::cout << "\tTask[" << taskIndex << "] = " << getTaskName(task) << std::endl;
	    taskIndex++;
	}
	std::cout << std::endl;
    }
}


void UTLFixtureCalSupport::
displayRequirements(std::map<std::string, std::vector<fixutureCalRequirements>>& taskRquirements)
{
    for (std::map<std::string, std::vector<fixutureCalRequirements>>::iterator instIter = taskRquirements.begin(); instIter !=  taskRquirements.end(); instIter++) {
	std::string inst = instIter->first;
	std::cout << "instrument[" << inst << "] tasks" << std::endl;
	std::vector<fixutureCalRequirements>& taskList = instIter->second;
	int taskIndex = 0;
	for (std::vector<fixutureCalRequirements>::iterator tasksIter = taskList.begin(); tasksIter != taskList.end(); tasksIter++) {
	    fixutureCalRequirements task = *tasksIter;
	    std::cout << "\tTask[" << taskIndex << "] = " << getTaskName(task) << std::endl;
	    taskIndex++;
	}
	std::cout << std::endl;
    }
}
