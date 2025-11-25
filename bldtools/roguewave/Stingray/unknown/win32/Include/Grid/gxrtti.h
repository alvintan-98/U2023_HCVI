// This is a part of the Objective Grid C++ Library.
// Copyright (C) 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Grid Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Grid product.
//
// Author: Daniel Jebaraj
//
// Just give a warning about RTTI. The workbook persistence and DAO grid implementations use RTTI.

#pragma once
// RTTI check
#if !defined(_CPPRTTI)
#pragma message( "-------------------------------------------------------------------------------------" )
#pragma message( "One or more Objective Grid components you have enabled require RTTI (Run-Time Type Information)." )
#pragma message( "You can enable this for your project in the Build Wizard." )
#pragma message( "-------------------------------------------------------------------------------------" )
#error RTTI required
#endif
