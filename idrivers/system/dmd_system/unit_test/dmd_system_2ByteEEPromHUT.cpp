// Copyright (C) LTX-Credence Corporation 2009
//               ALL RIGHTS RESERVED

#include <unit_test/LtxHutMacros.h>

// need a ".una" unison session
// need to modify first line of the ".una" file to start with "enVision-Unison"
// probably can remove the "./"

LOAD_RUN_APPLICATION_WITH_UTSO( "./dmd_system_2ByteEEPromHUT.una",
                                "./dmd_systemLIB.utso" )


