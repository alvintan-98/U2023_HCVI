/*
 Copyright (C) Trillium A Division of LTX 2000
               ALL RIGHTS RESERVED

 Author: Initially RR Van Tuyl
 Module: DiagHwAccess.hxx
 Created: Feb 2000
 Description: Contains symbolic representations of register fields for use by diagnostics.
 History:
 02/00 rrvt  Separate file for module created
*/



#include "DiagHwAccess.hxx"


// Translate between head index and TPA number for tr_read/tr_write calls

const ev_tpa_num tpaFromIndex[2] = {TPA_0, TPA_1};

