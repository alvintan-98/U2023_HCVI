//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DEBUG
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "raven_debug.h"

extern FILE* pDiagTraceFile;
extern int driver_trace_line_counter;

using namespace std;

void UTL::RAVEN_DEBUG_IMPL(const char* file, int line, const char* format, ...)
{
	// format message
	va_list args;
	va_start(args, format);
	char str[1000];
	vsprintf(str, format, args);
	va_end(args);

	// check flag
	if (RAVENDebug & RF_DEBUG_TRACE)
	{
		// show message
		if (RAVENDebug & RF_DEBUG_FILE)
		{
			if (pDiagTraceFile != NULL) {
                		fprintf(pDiagTraceFile, "DRVR_TRACE %s %d: %s\n", file, line, str);
                		++driver_trace_line_counter;
            } else {
				string name = getenv("HOME");
				name += "/rf.log";
				FILE* log = fopen(name.c_str(), "a+");
				fprintf(log, "%s\n", str);
				fclose(log);
			}
		}
		else
			printf("%s\n", str);
	}
}

void UTL::RAVEN_DEBUG_IMPL(const char* file, int line, RF_DEBUG flag, const char* format, ...)
{
	// check flag
	if (RAVENDebug & flag)
	{
		// format message
		va_list args;
		va_start(args, format);
		char str[1000];
		vsprintf(str, format, args);
		va_end(args);

		// show message
		if (RAVENDebug & RF_DEBUG_FILE)
		{
			if (pDiagTraceFile != NULL) {
                		fprintf(pDiagTraceFile, "DRVR_TRACE %s %d: %s\n", file, line, str);
                		++driver_trace_line_counter;
            } else {
				string name = getenv("HOME");
				name += "/rf.log";
				FILE* log = fopen(name.c_str(), "a+");
				fprintf(log, "  %s", str);
				fclose(log);
			}
		}
		else
			printf("  %s", str);
	}
}

void UTL::RAVEN_LOG_IMPL(const char* file, int line, const char *format, ...)
{
	// format message
	va_list args;
	va_start(args, format);
	char str[1000];
	vsprintf(str, format, args);
	va_end(args);

	// show message
	char name[200];
    if (pDiagTraceFile != NULL) {
		fprintf(pDiagTraceFile, "DRVR_TRACE %s %d: %s\n", file, line, str);
		++driver_trace_line_counter;
    } else {
		sprintf(name, "%s/testers/%s/log/raven.log", getenv("CUSTOMER_DIR"), getenv("LTX_TESTER"));
		FILE* log = fopen(name, "a+"); 
		fprintf(log, "[]%s\n", str); 
		fclose(log);
	}
}
