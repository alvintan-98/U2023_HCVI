#ifndef EVM_TRACE_H
#define EVM_TRACE_H

void TraceError(const char* msg);
void TraceDebug(const char* msg);
void TraceMessage(const char* msg);
void CloseTraceFile();

void SetTracePrefix(const char* prefix);
void AddTracePrefix(const char* prefix);
void ClearTracePrefix();
void RemoveTracePrefix(const char* prefix);

extern char traceBuf[];
extern char tracePrefix[];

#endif // EVM_TRACE_H

