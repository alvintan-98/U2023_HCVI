#pragma once

#include "BasicVars.h"
#include "StringVars.h"

// ****************************** Unison ***************************************
// UserBaseClass.h
// The definitions for User Base Class, intended to provide various functionality 
// to apps.
// ****************************** Unison ***************************************

namespace UTL { 

// ***************************************************************************** 


class UserBaseClass : public BasicVar
{

public:
    // Display custom text in the debugger


    virtual StringS GetText() const {return "";}     // Override to see this return value in debugger mouse-over
//    virtual BasicVar GetPlot() const {FloatM1D empty; return empty;}    // Override to plot this data <not yet implemented>

private:
    virtual const char* GetTextPrivate() const {return (const char*)GetText();}    // Used by debugger to display data
};

} // namespace UTL
