///////////////////////////////////////////////////////////////////
//Name:          TekMdo.h
//Purpose:       Simple Library For Communicating with the Tektronix MDO4000
//Author:        James Kondel
//Copyright:     (c) LTXC 2012
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Nov 21, 2012    Created
///////////////////////////////////////////////////////////////////

#pragma once

#ifndef _TEK_MDO_H_
#define _TEK_MDO_H_

#include "ScpiLan.h"
#include "Unison.h"

#include <vector>
#include <string>

#define TEK_TRIGGERED       1
#define TEK_NOT_TRIGGERED   2
#define TEK_ERROR           -1

#define TEK_IP_ADDR         "159.75.112.25"
#define TEK_IP_PORT         4000


enum TEK_SCOPE_CHANNEL{CH1, CH2, CH3, CH4};

class TekMdo4000: public ScpiLanConnection
{

	public:
		TekMdo4000();
		~TekMdo4000();
        
    StringS Idn();
    void Reset();
    IntS        ReadDisplayData     (const TEK_SCOPE_CHANNEL &chan, FloatS1D &data);     
    IntS        ReadDisplayData_F   (const TEK_SCOPE_CHANNEL &chan, FloatS frequency, FloatS level, FloatS1D &data);     
    IntS        ReadDisplayData2    (const TEK_SCOPE_CHANNEL &chan, FloatS1D &data);     
    int         GetData             (std::string &returnString);

  private:
    std::vector<std::string> split_csv_string(const std::string &st );
    std::string unsigned_to_string  (const unsigned &value);
    long int    string_to_long_int  (const char *string_val);
    double      string_to_double    ( const char *string_val);

};

#endif
