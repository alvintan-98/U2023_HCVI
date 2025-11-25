
// "dmd_task_map.h"
// Typedefs and data structs used to interface DMD diags with Unison drivers.

// ------  WARNING!!  WARNING!!  WARNING!!  -----------
// Do not include any executable code, or allocate any data objects in this
// header file.  That means no arrays, no global variables, no classes with
// static data members.  Doing so will cause linking issues for either the
// Diamond diags, or the Unison drivers.
//

#ifndef _DMD_TASK_MAP_H_
#define _DMD_TASK_MAP_H_

#include <string>
#include <map>
class CTaskBase;

// This is the map class used to associate class names with instances in the
// Diamond task wrappers.  The actual map object resides in each diag shared
// library.
typedef std::map<std::string, CTaskBase *> taskMap;
typedef taskMap *p_taskMap;


#endif
