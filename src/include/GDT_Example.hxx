////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Description:
//    These are example classes for a gdt instrument.
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              05/01/06       Initial implementation, val_PMOS_107227
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/class/GDT/GDT_Example.cxx
//
////////////////////////////////////////////////////////////////////////////////
#if !defined(GDT_EXAMPLE_HXX)
#define GDT_EXAMPLE_HXX

#ifndef GDT_INSTRUMENT_HXX 
#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "assert.h"
#include "time.h"
#include "vector"
#include "set"
#include "string"
#include "GDTInstrument.h"
#endif


// Example instrument code
class ExampleInstrument : public EVD_GDTInstrument
{
 public :
  ExampleInstrument();
  virtual ~ExampleInstrument();
  int IsPinIdValid ( int resource );  // report if PinId resolves to a usable instrument
  int Initialize();      // create properties, enumerations, operations, links 
  int ApplyProperties(const EVD_GDTPinIdArray &); // Properties have been updated with new data, do required actions
  int GetProperties(const EVD_GDTPinIdArray &);   // capture the current state of the instrument
  int DoOperation(int, const EVD_GDTPinIdArray &);     // perform requested operation
  int PropertyCheck ( const EVD_GDTPinIdArray &); // to evaluate apply settings are correct 
  
  void op_adjust_enum(const EVD_GDTPinIdArray &);  // example code
  void op_change_enum(const EVD_GDTPinIdArray &);
  void op_set_editable(const EVD_GDTPinIdArray &);
  void op_unset_editable(const EVD_GDTPinIdArray &);
  void op_set_valid(const EVD_GDTPinIdArray &);
  void op_unset_valid(const EVD_GDTPinIdArray &);
  void op_set_tooltip(const EVD_GDTPinIdArray &);
  void op_set_errorstring(const EVD_GDTPinIdArray &);
  void op_change_values(const EVD_GDTPinIdArray &);
  void operation_1(const EVD_GDTPinIdArray &);  // do some stuff in the example GDT
  void operation_2(const EVD_GDTPinIdArray &);
  void operation_3(const EVD_GDTPinIdArray &);

  int OnLoad(); ///< GDT Specific on test program load behavior
  int OnUnload(); ///< GDT Specific on test program unload behavior


};


class ExampleInstrument1 : public EVD_GDTInstrument
{
 public :
  ExampleInstrument1();
  virtual ~ExampleInstrument1();
  int IsPinIdValid ( int resource );  // report if PinId resolves to a usable instrument
  int Initialize();      // create properties, enumerations, operations, links 
  int ApplyProperties(const EVD_GDTPinIdArray &); // Properties have been updated with new data, do required actions
  int GetProperties(const EVD_GDTPinIdArray &);   // capture the current state of the instrument
  int DoOperation(int, const EVD_GDTPinIdArray &);     // perform requested operation
  int PropertyCheck ( const EVD_GDTPinIdArray &); // to evaluate apply settings are correct 

  void dump(const EVD_GDTPinIdArray &);
};


#endif
