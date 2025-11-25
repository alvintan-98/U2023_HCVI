#pragma once
#include <Xm/Xm.h>
#include <signal.h>

void tool_sig_handler(int sig, int code=0, sigcontext* scp=0, char* addr=0);
void SetupMotifSignalHandler(XtAppContext app, void(*func)() = 0);