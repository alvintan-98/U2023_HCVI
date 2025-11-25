///////////////////////////////////////////////////////////////////
//Name:          AgilentPXA.h
//Purpose:       Simple Library For Communicating with the Agilent PXA spectrum Analyzer
//Author:        James Kondel
//Copyright:     (c) LTXC 2013
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Jan 28, 2013    Created
///////////////////////////////////////////////////////////////////


#pragma once


#ifndef _AGILENT_PXA_H_
#define _AGILENT_PXA_H_


#include "ScpiLan.h"
#include "Unison.h"

#include <vector>
#include <string>
 

class AgilentPxa: public ScpiLanConnection
{

	public:
		AgilentPxa();
		~AgilentPxa();
        
    StringS Idn();
    void Reset();
    
   
    FloatS MeasurePower(FloatS freq, FloatS span, FloatS rbw );
    FloatS MeasurePower(FloatS freq, FloatS span, FloatS rbw, FloatS refLevel );
    FloatS MeasurePowerT(FloatS freq, FloatS span, FloatS rbw, FloatS refLevel, IntS extra_wait);
       
     
  private:
    std::vector<std::string> split_csv_string(const std::string &st );
    std::string  unsigned_to_string(const unsigned &value);
    long int string_to_long_int(const char *string_val);
     double  string_to_double( const char *string_val);

};




#endif




