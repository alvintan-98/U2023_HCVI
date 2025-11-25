//
// Copyright (C) LTX Corporation 2010
//               ALL RIGHTS RESERVED
//
// Author: Peter Reiter
// Module: DiagBridgeTestMethod.h
// Created: March 24, 2010
// Description: Test Method wrapper for the UDSTask class.
//

#ifndef DIAGBRIDGETESTMETHOD_H
#define DIAGBRIDGETESTMETHOD_H

#include <Unison.h>
#include <TMFamily.h>
#include <vector>

class DiagBridgeTM : public TMFamily
{
public:
    DiagBridgeTM();
    ~DiagBridgeTM();
    virtual UTL::TM_RETURN DoAction(UTL::TM_ACTION action);

    const UTL::EnumM<TM_RESULT> Execute();

    const UTL::BoolM Initialize();
    const UTL::BoolM ParamCheck();

    virtual void HandleError() const;

private:
    UTL::StringS taskName;     // task name from the global task list
    UTL::PinML configuredPins; // pinlist expression
    std::vector<UTL::BasicVar *> paramPointers; // keep track of these for deletion
    std::set<std::string> opvarName; // name of operator variable representing parameter

    void UpdateCharParameters(int taskIndex);
    void CreateCharParam(const std::string &, const UTL::BasicVar &, const UTL::StringS &);
};

#endif


