#include "dev/ToolManager.h"
#include <iostream>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

using namespace LTXC;
using namespace GUI;

const char* TOOL_NAME = "Tool";
const char* TOOL_OUT_FILE = "Tool.out";

class Communicator: public ParentCommunicator
{
	std::string OutputFile;
    
public:
	Communicator (const std::string& tool_name, const std::string& output_file): 
    			 ParentCommunicator (tool_name), OutputFile (output_file)
    {
    	// Erase the output file:
        unlink (TOOL_OUT_FILE);
    }
    
    
    void Activate ()
    {
    	FILE* f = fopen (OutputFile.c_str(), "a");
		fprintf (f, "Tool activated.\n"); 
    	fclose (f); 
    }

    void Activate (const std::string& object_type, 
    			   const std::string& object_name)
    {
    	FILE* f = fopen (OutputFile.c_str(), "a");
		fprintf (f, "Tool activated for object %s, type %s.\n", 
        		 object_name.c_str(), object_type.c_str());
    	fclose (f); 
    }

    void Message (const std::string& message)
    {
    	FILE* f = fopen (OutputFile.c_str(), "a");
		fprintf (f, "%s\n", message.c_str());
    	fclose (f); 
    }
} CommunicatorInstance (TOOL_NAME, TOOL_OUT_FILE);

int main ()
{
	while(1);
	return 0;
}
