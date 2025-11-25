//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: Background.hxx
// Created: Oct 11, 1994
// Description:
//

#ifndef BACKGROUND_HXX
#define BACKGROUND_HXX

#include <rtm.hxx>
#include <BaseSharedObject.hxx>
#include <PrimitiveArrays.hxx>
#include <sm_chrptr.hxx>

#include <array_typedefs.hxx>
class Background	// graphics stuff for the background of a Flow object
  : public BaseSharedObject
{
  private:
    signed int BGOType;	// i.e. line, circle, box, filled box, etc.
    IntArray XYBuf;	// a list of (x,y) coordinates for the parts of the
                        // above type
    sm_chrptr String;	// an arbitrary string which lies at the first (x,y)
                        // position given
  public:
    Background();
    Background(const Background &bg);
    ~Background();
    
    void PutInt(int where, int val);
                        // sets an int in the XYBuf
    void PutString( const char* str );
                        // sets the string
    int GetInt(int which);
                        // returns 'which' int in the XYBuf
    const char *GetString();
                        // returns the string
    int NumOfBackInts() { return XYBuf.GetSize(); }

      // Because the string can contains double qoute, this will returns a
      // string with \ before double quote to be printed to the eva
      const char* GetPrintString( void ) const;
      void        PutPrintString( const char* the_str );
};


#endif
