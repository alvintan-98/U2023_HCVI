// ***************************************************************************** 
// File: phxFixtureCalSupport.h
// Support method for doing phased fixture calibration. These methods are used to
// merge requirements from drivers and instances.
// ***************************************************************************** 

#include <map>
#include <vector>
#include <iostream>
#include <string>
#include <set>
#include <vector>
#include <algorithm>
#include <UTLFocusCalSupport.h>

namespace LTXC {

// ***************************************************************************** 
// GlobalPhxDigital class

class UTLFixtureCalSupport {
public:
    UTLFixtureCalSupport();
    ~UTLFixtureCalSupport();

    // create the merged task list given the task requirements for each driver. This is used
    // by the UTL_CalibrateFixture method to create a merge list of the requirements for each
    // driver.
    bool createMergedOrderedTasks(std::map <std::string, std::vector<fixutureCalRequirements>>& taskRquirements,
				  std::vector<fixutureCalRequirements>& mergedOrderedTasks);
    
    // create the sequence order for the non-instancing verison of the fixtureCal. This creates
    // a vector which has the merged taks and the execution requirements for the non-instancing
    // code.
    void createSequenceOrder(std::vector<fixutureCalRequirements>& mergedOrderedTasks,
			     std::vector<std::pair<fixutureCalRequirements, bool>>& sequenceData);
    
    // create the sequence order lists for each  of the instances. The requirements for each instances
    // are given in the task requirements. This is used by the server programs for MIU processing to
    // run fixture calibration while running in instancing mode.  The server gets the requirements for
    // each instances, and create the sequence order for each instance.
    bool createSequenceOrders(std::map <int, std::vector<fixutureCalRequirements>>& taskRquirements,
			      std::map <int, std::vector<std::pair<fixutureCalRequirements, bool>>>& sequenceData);

    bool debugEnabled() { return debug; }
    static bool debug;

private:

    // Given the merged task list, the preTask and postTasks this method create the ordered
    // list of tasks. The return value is the status and will be true if the orderList is
    // created with no errors, and false if it is not possible to create an ordered list.
    bool CreateOrderedTasks(std::vector<fixutureCalRequirements>& mergedList,
			    std::vector<std::vector<fixutureCalRequirements>>& preTasks,
			    std::vector<std::vector<fixutureCalRequirements>>& postTasks,
			    std::vector<fixutureCalRequirements>& orderedList);

    // This method verifies the orderedList meets all the requirements based on mergedList
    // preTask and postTasks. If the requirments are met true is returned. If the ordered
    // list does not meet the requirements false is returned.
    bool verifySequence(std::vector<fixutureCalRequirements>& orderedList,
			std::vector<fixutureCalRequirements>& mergedList,
			std::vector<std::vector<fixutureCalRequirements>> preTasks,
			std::vector<std::vector<fixutureCalRequirements>> postTasks);

    // create the merged task list given the task requirements for each instance. This is used
    // by the UTL_CalibrateFixture method to create a merge list of the requirements for each
    // driver.
    bool createMergedOrderedTasks(std::map <int, std::vector<fixutureCalRequirements>>& taskRquirements,
				  std::vector<fixutureCalRequirements>& mergedOrderedTasks);
    
    // returns a string which represents the task
    std::string getTaskName(fixutureCalRequirements task);

    // debug dump for the sequenceOrderData to std::cout, used for debug purposes.
    void dumpSequenceOrders(std::map<int, std::vector<std::pair<fixutureCalRequirements, bool>>>& sequenceData);

    // debug dump forthe task list to std::cout, used for debug purposes.
    void dumpOrderedTasks(std::vector<fixutureCalRequirements> orderedTasks);

    // debug dump for themergedList info to std::cout, used for debug purposes
    void dumpMergedList(std::vector<fixutureCalRequirements>& mergedList,
			   std::vector<std::vector<fixutureCalRequirements>>& preTasks,
			   std::vector<std::vector<fixutureCalRequirements>>& postTasks);

    // debug dump for requirements map object
    void displayRequirements(std::map<std::string, std::vector<fixutureCalRequirements>>& taskRquirements);
    void displayRequirements(std::map<int, std::vector<fixutureCalRequirements>>& taskRquirements);

};

};
