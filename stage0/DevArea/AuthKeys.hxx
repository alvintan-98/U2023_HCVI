//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Todd Kemmerling
// Module: AuthKeys.hxx
// Created: Jan 24, 1996
// Description:
//

#ifndef AUTHKEYS_HXX
#define AUTHKEYS_HXX


static unsigned int AuthKey[] =
{
    0x88888888,
    0x88888888,
    0x88888888,
    0x88888888,
    0x88888888,
    0x88888888,
    0x88888888,
    0x88888888,
    0x88888888,
    0x88888888,
    0x88888888,
    0x88888888,
    0x88888888,
    0x88888888,
    0x88888888,
    0x88888888,
    0xdeadbeef,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000
};

static const int KeySize = sizeof( AuthKey );

#endif
