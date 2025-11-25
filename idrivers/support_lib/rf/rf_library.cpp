//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf_library.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "rf_library.h"

FILE* pDiagTraceFile = NULL;
int driver_trace_line_counter = 0;

void RFS::SetTraceFilePointer(const std::string &filename)
{	
	pDiagTraceFile = fopen(filename.c_str(), "a+");
	
	// driver trace buffer
	// setvbuf(pDiagTraceFile, NULL, _IOFBF, 5e+8); 
}
  
void RFS::DelTraceFilePointer()
{	
	fclose(pDiagTraceFile);
}

int RFS::GetTraceFileLineCounter()
{
	return driver_trace_line_counter;
}

void RFS::ResetTraceFileLineCounter()
{
	driver_trace_line_counter = 0;
}
