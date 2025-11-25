//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Todd Kemmerling
// Module: Error.cxx
// Created: Jun 15, 1995
// Description:
//

#include "Error.hxx"
#include <stdlib.h>
#include <stdio.h>


void error(char* fmt, char* msg) { 
char  buf[512];
char* p;
char* q;
char  m[512];
char  line[512];

  if (!msg) msg = "";
    
  sprintf(buf, fmt, msg);

  for (p = buf, q = m; *p; p++) {if (*p == '"') *q++ = '\\';      *q++ = *p;}

  *q = 0;

  sprintf(line, "xmsg -title \"EVATrans.fdc Translation Error\" -err \"%s\"", m); 
  
  system(line);
  }


