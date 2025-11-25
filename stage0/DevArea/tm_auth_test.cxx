//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Todd Kemmerling
// Module: child.cxx
// Created: Jan 24, 1996
// Description:
//

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include <iostream.h>


#include "AuthKeys.hxx"


main( int , char **)
{
    if ( AuthKey[1] == 0xdeadbeef )
    {
        cout << "Program Not Authorized\n";
        cout.flush();
    }
    else
    {
        cout << "Program Authorized\n";
        cout.flush();
    }
    return 0;
}






