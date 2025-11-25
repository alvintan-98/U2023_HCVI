#ifndef EVO_EXTINTF_HXX
#define EVO_EXTINTF_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: EVO_ExtIntf.hxx

	Created: Ivy Chow    Mar. 17, 1994

	Purpose: This file defines a BaseSymbol object EVO_ExtIntf.  This class
                 serves as a container of a user defined external interface
                 method names. When this object is loaded in with a test pro-
                 gram, this object will initialize the external interface
                 methods of this test program. This information will be sent
                 to Foreman process and is intialized there.

 ***************************************************************************/

#include <tr_typedefs.h>

#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif

#ifndef CHRPTR_1D_ARRAY_HXX
#include <Chrptr1dArray.hxx>
#endif


enum ev_ExtIntfType {
    ExtIntf_NONE,
    ExtIntf_EIM,
    ExtIntf_CURI
};
   
// Added CURI robots to the container class.  The container can either hold EIMs
// or curi robot but not both.  If used for robot then the token and value arrays
// are used to hold options for that robot. 
class EVO_ExtIntf : public BaseSymbol
{
  private:
    Chrptr1dArray          name_list;  // Array of EIMs in this container.
    sm_chrptr	       robot_name; // curi robot used in this container.
    Chrptr1dArray	       token_list;  // option token stirng array
    Chrptr1dArray	       value_list;  // option value string array

    ev_ExtIntfType         intf_type;  // which type of interface it uses. 
    


  public :   
    EVO_ExtIntf();
    EVO_ExtIntf (const char* name);
    ~EVO_ExtIntf();
    bool InsertName(const char *name);
    void DeleteName(const char *name);
    void ClearExtIntf ();
    Chrptr1dArray *GetNameList ();
    bool InsertRobot(const char *name);
    const char *GetRobot() const;
    void DeleteRobot();    
    bool InsertOption(const char *token, const char *value);
    int NumOptions() const;
    bool GetOption(int num, char *&token, char *&value) const;
    void DeleteOption(int num);
    void DeleteOptions();  // delete all options.
    ev_ExtIntfType GetIntfType() const;
    const char *GetIntfTypeString() const;

    virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent = 0, const char* selector = NULL) const;
};

#endif
