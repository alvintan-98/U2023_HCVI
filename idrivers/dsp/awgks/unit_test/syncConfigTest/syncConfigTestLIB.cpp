/*************************************************************************\
* (c) Copyright 2022-2022, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "../syncConfigTest/syncConfigTest.h"

///////////////////////////////////////////////////////////////////////////////
//  This software unit test is for validating the KSAWG and MMW_SLOT RFSYNC 
//  mapping in the unison_config using valid slot number and EXT1/EXT2 syntax on 
//  the MMW_SLOT instrument to the KSAWG. If the slot number on either instrument
//  is off, or if an actor/generator is used without the correct EXT1/EXT2 mapping, 
//  then an exception will be thrown. 
//
//  There are two KSAWGs and one MMW_SLOT in the unison_config. One KSAWG has both 
//  of its two RFSYNC mappings to the MMW_SLOT, and the other KSAWG does not. 
//  One test sets up a SyncTable with a KSAWG pin used as a Destination (EXT1),
//  another test sets up a SyncTable with a KSAWG pin used as a Source (EXT2), and
//  the third test uses a KSAWG pin on a different slot without an RFSYNC connection
//  defined in the unison_config to test the different slot number and negative test
//  the missing mapping.

TEST(EXT1ActorTest)
{
    PrintTestName();

    VERBOSE(UnitTestSetupObjects setupObjects("SyncTable1"));
}

TEST(EXT2GeneratorTest)
{
    PrintTestName();

    VERBOSE(UnitTestSetupObjects setupObjects("SyncTable2"));
}

TEST(DifferentSlotMissingMappingNegativeTest)
{
    PrintTestName();

    NEGATIVE(UnitTestSetupObjects setupObjects("SyncTable3"));
}
