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


/** @brief UserBaseClass should be inherited and its methods overriden to provide custom functionality.*/
class UserBaseClass : public BasicVar
{

public:
    // Display custom text in the debugger
    /**
    @starttable
      @startrow
         @header{ Synopsis }
         @header{ Description }
      @endrow
      @startrow
         @cell{ virtual StringS GetText (); }
         @cell{ Override to display custom text in the debugger upon class object mouse-over.}
      @endrow
    @endtable
    @par Example

    @code

// Inherit from UserBaseClass
class YourClass : public UserBaseClass  
{
public: 
    // Override GetText() to provide custom-formatted text for debugger mouse-over
    // The implementation below shows multiline formatting of local variables 
    
    virtual StringS GetText() const {return StringS((string("classFloat = ") + string(classFloat.GetText()) + "\n" +
                                                    string("classString = ") + string(classString.GetText())).c_str());}
    FloatS classFloat;
    StringS classString;
};

    // Instantiate and assign values
    YourClass yourClass;
    yourClass.classFloat    = 2.997;
    yourClass.classString   = "This is a class string";
    
    // Can print the value
    yourClass.GetText().Print();
   
    TIME.Wait(0ms); // Breakpoint.  Mouse-over "yourClass" to see GetText() return value.
    @endcode
    */

    virtual StringS GetText() const {return "";}     /// Override to see this return value in debugger mouse-over
//    virtual BasicVar GetPlot() const {FloatM1D empty; return empty;}    /// Override to plot this data <not yet implemented>

private:
    virtual const char* GetTextPrivate() const {return (const char*)GetText();}    // Used by debugger to display data
};

} // namespace UTL
