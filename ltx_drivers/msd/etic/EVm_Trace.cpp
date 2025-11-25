#include <string.h>
#include <stdio.h>

static char gTraceDebugFileName[256] = "";
static FILE* gTraceFile = NULL;
#define MAX_TRACE_PREFIX 256
#define MAX_TRACE_STR 2048

char traceBuf[MAX_TRACE_STR] = "";
char tracePrefix[MAX_TRACE_PREFIX] = "";
static char g_buff[MAX_TRACE_PREFIX+MAX_TRACE_STR+3] = "";

extern int report_fault (const char *filename, int line_num, unsigned int status, const char *fmt, ...);

void TraceDebug(const char* msg)
{
    if (gTraceFile != NULL) {
        fprintf(gTraceFile, "%s%s\n", tracePrefix, msg);
        fflush(gTraceFile);
    }
    else {
#ifdef WIN32    		
		if (FxTraceFunc) {
	        sprintf(g_buff, "%s%s\n", tracePrefix, msg);
			FxTraceFunc(g_buff);
		} else
			printf("%s%s\n", tracePrefix, msg);
#else
			printf("%s%s\n", tracePrefix, msg);
#endif	
    }
}


void TraceError(const char* msg)
{
#ifdef WIN32    
	if (FxTraceErrorFunc) {
		strcpy(g_buff, msg);
		FxTraceErrorFunc(g_buff);
	} else
		printf("%s\n", msg);
#else
    report_fault (__FILE__, __LINE__, 0x7e02d001, msg); // DIGITAL_FAULT_STS fault code
    TraceDebug(msg);
#endif	
}

void SetTracePrefix(const char* prefix)
{
    strncpy(tracePrefix, prefix, MAX_TRACE_PREFIX - 1);
    tracePrefix[MAX_TRACE_PREFIX-1] = '\0';
}

void AddTracePrefix(const char* prefix)
{
    strncat(tracePrefix, prefix, MAX_TRACE_PREFIX - strlen(tracePrefix));
    tracePrefix[MAX_TRACE_PREFIX-1] = '\0';

}

void ClearTracePrefix()
{
    tracePrefix[0] = '\0';
}

void RemoveTracePrefix(const char* prefix)
{
    if (!strcmp(tracePrefix+strlen(tracePrefix)-strlen(prefix), prefix))
        tracePrefix[strlen(tracePrefix)-strlen(prefix)] = '\0';
}


