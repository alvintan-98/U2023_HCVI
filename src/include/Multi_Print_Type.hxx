//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Neela Majumder
// Module: Multi_Print_Type.hxx
// Created: Nov 04, 1994
// Description:
//

#ifndef MULTI_PRINT_TYPE_HXX
#define MULTI_PRINT_TYPE_HXX

enum available_types {
    TYPE_INT,	// will print out with %d
    TYPE_FLOAT,	// will print out with %f
    TYPE_DOUBLE, // will print out with %g
    TYPE_CHAR_PTR, // will print out with %s
    TYPE_EVC_PGID  // will print out the expr string
};

#endif
