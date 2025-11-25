#pragma once
//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: SACDigital.h
// Created: Apr 26, 2012
// Description:
//
//   This file contains definition of the class used by PatternCompile when UTLModelInterace
//   calls are made.  The Compiler will call these methods for each digital type.
//   during the pattern compile.

#include <map>
#include <string>
#include <vector>

// base class for all digitals
class SACDigital {
public:
    SACDigital(bool enable_gwids, bool enable_pselids, bool enable_dirs): EnableGwids(enable_gwids), EnablePSelIds(enable_pselids), EnableDirIds(enable_dirs) {}
    virtual ~SACDigital() {}

    virtual int SAC_SetupTranslation(unsigned int pid) = 0;
    virtual int SAC_Translate(unsigned int pid) = 0;
    virtual void SAC_DestructPattern(unsigned int pid) = 0;

    bool GwidsEnabled() { return EnableGwids; }
    bool PSelIdsEnabled() { return EnablePSelIds; }

    bool DirIdsEnabled() {return EnableDirIds; }

 private:
    bool EnableGwids;
    bool EnablePSelIds;
    bool EnableDirIds;
};

// typedef to make it easier to set up our factory
typedef SACDigital* SACDigitalMaker();
// our global factory
extern std::map <std::string, SACDigitalMaker *> SACDigRegistration;
extern std::vector<SACDigital*> SACDigitals;
