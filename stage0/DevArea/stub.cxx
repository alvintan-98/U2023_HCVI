//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Todd Kemmerling
// Module: stub.cxx
// Created: Feb 03, 1996
// Description:
//

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <mtplib/ev_iostream.hxx>
#include <unistd.h>

int ltx_main( int , char **argv )
{
    cout << argv[0] << " is Running\n";
    cout.flush();
    sleep( 5 );
    return 0;
}

