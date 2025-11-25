#pragma once

// Note, this header is used to send data from both utlrt and external tools to utlrt
// External tools send this data over UIPC through the code found in /vobs/objects/uipc/envision/EV_LibEvents.cpp
// utlrt does a direct function call to code found in /vobs/objects/uipc/Events.cpp

// To add more files that include this to libexec, take a look at Makefile.exec.mk and search for
// CPPINCS += -I/vobs/objects/uipc/envision/include
// for an example.

