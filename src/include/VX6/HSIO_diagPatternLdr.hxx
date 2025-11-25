// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
//

#ifndef HSIO_diagPatternLdr_hxx
#define HSIO_diagPatternLdr_hxx

#include "HSIO_diagPatternParser.hxx"

enum diag_err_type_enum {
 ERR_SUCCESS, 
 ERR_INVALID_LOAD,
 ERR_PARSE_FILE, 
 ERR_START_FAIL,
 ERR_IS_BUSY
};



class HsioDiagPatternLoader {
private:
static HsioDiagPatternLoader* instance;

diag_err_type_enum  returnState;

DiagPatternParser*    parser;                 // Parser object

List*                 dummySeqList;                // List of sequence tables

  HsioDiagPatternLoader();                        // Constructor is private to disallow
                                                 // more than one object.
public:

  static HsioDiagPatternLoader* getInstance() 
                   {if (!instance) instance = new HsioDiagPatternLoader;    return instance;}

 

 ~HsioDiagPatternLoader(); 

  //void    reset() {fileName = 0;}
  diag_err_type_enum load(const char* name);
  diag_err_type_enum start( unsigned int start_addr, boolean block, double timeout );
  diag_err_type_enum stop (double timeout); 
  

  };
#endif
