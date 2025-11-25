//
// Copyright (C) LTX Corporation 2009
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: EnumSource1.cpp
// Created: Jun 05, 2009
// Description:
//

#include <Unison.h>

enum COLOR { RED, ORANGE, BLUE };


void enumFunc(EnumS<COLOR> color)
{
}


enum COLOR_FOR_SUPERSET1 { RED1, ORANGE1, BLUE1 };


void enumFunc1(EnumS<COLOR_FOR_SUPERSET1> color)
{
}


enum COLOR_FOR_SUPERSET2 { RED2, ORANGE2 };


void enumFunc2(EnumS<COLOR_FOR_SUPERSET2> color)
{
}


