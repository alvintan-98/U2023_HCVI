/***************************************************************************
	Copyright (C) LTX Corporation 2000. All rights reserved.

	Module: Vx6_WFCompilerLTS.cxx

	Created: Ravi Kant Cherukupalli

        Date: 01/08/2004

	Purpose: Implement the Vx6 Waveform Compiler Local Time Set Handling

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:

 ***************************************************************************/

#include "UTLWaveformSupport.h"

/* ***************************************************************************** */

struct EVW_StateTypeQuery {
    bool 			IsDrive;
    bool 			IsCompare;
    bool 			IsDriverOn;
    bool 			IsDriverOff;
    bool			IsDriveHigh;
    bool			IsDriveLow;
    int				HLState;	// 0 = low, 1 = high, 2 = niether, 3 = both
    bool                     IsCompareWindow;
    UTL_StateType 		CloseEvent;
};

#define Vx6WFC Vx6_WFCompiler

static EVW_StateTypeQuery query [] = {
        { false, false, false, false, false, false, 2, false, UTL_NO_STATE},  /* UTL_FIRST_STATE */
        { true,  false, true,  false, true,  false, 1, false, UTL_NO_STATE},  /* UTL_DR_H */
        { true,  false, true,  false, true,  false, 1, false, UTL_NO_STATE},  /* UTL_DR_H_IF1 */
        { true,  false, false, false, true,  false, 1, false, UTL_NO_STATE},  /* UTL_DR_H_IFON */
        { true,  false, false, false, true,  false, 1, false, UTL_NO_STATE},  /* UTL_DR_H_IFON_IF1 */
        { true,  false, true,  false, false, true,  0, false, UTL_NO_STATE},  /* UTL_DR_L */
        { true,  false, true,  false, false, true,  0, false, UTL_NO_STATE},  /* UTL_DR_L_IF0 */
        { true,  false, false, false, false, true,  0, false, UTL_NO_STATE},  /* UTL_DR_L_IFON */
        { true,  false, false, false, false, true,  0, false, UTL_NO_STATE},  /* UTL_DR_L_IFON_IF0 */
        { true,  false, true,  false, true,  true,  3, false, UTL_NO_STATE},  /* UTL_DR_D */
        { true,  false, false, false, true,  true,  3, false, UTL_NO_STATE},  /* UTL_DR_D_IFON */
        { true,  false, true,  false, false, false, 3, false, UTL_NO_STATE},  /* UTL_DR_DNOT */
        { true,  false, false, false, false, false, 2, false, UTL_NO_STATE},  /* UTL_DR_DNOT_IFON */
        { true,  false, false, true,  false, false, 2, false, UTL_NO_STATE},  /* UTL_DR_OFF */
        { true,  false, true,  false, false, false, 2, false, UTL_NO_STATE},  /* UTL_DR_P */
        { true,  false, false, false, true,  false, 1, false, UTL_NO_STATE},  /* UTL_DR_SET_H */
        { true,  false, false, false, true,  false, 1, false, UTL_NO_STATE},  /* UTL_DR_SET_H_IF1 */
        { true,  false, false, false, false, true,  0, false, UTL_NO_STATE},  /* UTL_DR_SET_L */
        { true,  false, false, false, false, true,  0, false, UTL_NO_STATE},  /* UTL_DR_SET_L_IF0 */
        { true,  false, false, false, true,  true,  3, false, UTL_NO_STATE},  /* UTL_DR_SET_D */
        { true,  false, false, false, false, false, 3, false, UTL_NO_STATE},  /* UTL_DR_SET_DNOT */
        { false, true,  false, false, false, false, 3, false, UTL_NO_STATE},  /* UTL_CP_D */
        { false, true,  false, false, false, false, 1, false, UTL_NO_STATE},  /* UTL_CP_H_IF1 */
        { false, true,  false, false, false, false, 0, false, UTL_NO_STATE},  /* UTL_CP_L_IF0 */
        { false, true,  false, false, false, false, 2, false, UTL_NO_STATE},  /* UTL_CP_F */
        { false, true,  false, false, false, false, 3, true,  UTL_CP_CLOSE_D},  /* UTL_CP_OPEN_D */
        { false, true,  false, false, false, false, 3, true,  UTL_NO_STATE},  /* UTL_CP_CLOSE_D */
        { false, true,  false, false, false, false, 2, true,  UTL_CP_CLOSE_F},  /* UTL_CP_OPEN_F */
        { false, true,  false, false, false, false, 2, true,  UTL_NO_STATE},  /* UTL_CP_CLOSE_F */
        { false, true,  false, false, false, false, 2, true,  UTL_CP_CLOSE_FNOT},  /* UTL_CP_OPEN_FNOT */
        { false, true,  false, false, false, false, 2, true,  UTL_NO_STATE},  /* UTL_CP_CLOSE_FNOT */
        { false, false, false, false, false, false, 2, false, UTL_NO_STATE},  /* UTL_XCARE */
        { false, false, false, false, false, false, 2, false, UTL_NO_STATE},  /* UTL_NO_STATE */
        { false, true,  false, false, false, false, 1, false, UTL_NO_STATE},  /* UTL_CP_H */
        { false, true,  false, false, false, false, 0, false, UTL_NO_STATE},  /* UTL_CP_L */
        { false, true,  false, false, false, false, 1, true,  UTL_CP_CLOSE_H},  /* UTL_CP_OPEN_H */
        { false, true,  false, false, false, false, 1, true,  UTL_NO_STATE},  /* UTL_CP_CLOSE_H */
        { false, true,  false, false, false, false, 0, true,  UTL_CP_CLOSE_L},  /* UTL_CP_OPEN_L */
        { false, true,  false, false, false, false, 0, true,  UTL_NO_STATE},  /* UTL_CP_CLOSE_L */
        { false, true,  false, false, false, false, 0, true,  UTL_ECP_CLOSE},  /* UTL_ECP_OPEN_L */
        { false, true,  false, false, false, false, 3, true,  UTL_ECP_CLOSE},  /* UTL_ECP_OPEN_D */
        { false, true,  false, false, false, false, 1, true,  UTL_ECP_CLOSE},  /* UTL_ECP_OPEN_H */
        { false, true,  false, false, false, false, 2, true,  UTL_NO_STATE},  /* UTL_ECP_CLOSE */
        { false, true,  false, false, false, false, 2, true,  UTL_NO_STATE},  /* UTL_CP_CONT_H */
        { false, true,  false, false, false, false, 2, true,  UTL_NO_STATE},  /* UTL_CP_CONT_L */
        { false, true,  false, false, false, false, 2, true,  UTL_NO_STATE},  /* UTL_CP_CONT_F */
        { false, true,  false, false, false, false, 2, true,  UTL_NO_STATE},  /* UTL_CP_CONT_FNOT */
                                                                                            
        { false, true,  false, false, false, false, 3, false, UTL_NO_STATE},  /* UTL_CP_D2 */
        { false, true,  false, false, false, false, 3, false, UTL_NO_STATE},  /* UTL_CP_D3 */
        { false, true,  false, false, false, false, 3, true,  UTL_CP_CLOSE_D},  /* UTL_CP_OPEN_D2 */
        { false, true,  false, false, false, false, 3, false, UTL_NO_STATE},  /* UTL_CP_D_HOLD */
        { false, true,  false, false, false, false, 0, false, UTL_NO_STATE},  /* UTL_CP_L_HOLD */
        { false, true,  false, false, false, false, 1, false, UTL_NO_STATE},  /* UTL_CP_H_HOLD */
        { true,  false, false, false, false, false, 2, false, UTL_NO_STATE},  /* UTL_DR_V */
                                                                                    
        { false, true,  false, false, false, false, 3, false, UTL_NO_STATE},  /* UTL_CP_DNOT */
        { false, true,  false, false, false, false, 2, false, UTL_NO_STATE},  /* UTL_CP_FNOT */
        { true,  false, false, false, false, false, 3, false, UTL_NO_STATE},  /* UTL_DR_D3_NOT */
        { false, true,  false, false, false, false, 3, false, UTL_NO_STATE},  /* UTL_CP_D2_NOT */
        { false, true,  false, false, false, false, 3, false, UTL_NO_STATE},  /* UTL_CP_D3_NOT */
        { false, false, false, false, false, false, 3, false, UTL_NO_STATE},  /* UTL_SPARE_STATE_59 */
                                                                                    
        { false, false, false, false, false, false, 2, false, UTL_NO_STATE},  /* UTL_RESP_XCARE */

        { true,  false, false, false, false, false, 2, false, UTL_NO_STATE},  /* UTL_DR_D2 */
        { true,  false, false, false, false, false, 2, false, UTL_NO_STATE},  /* UTL_DR_D2_NOT */
        { true,  false, false, false, false, false, 2, false, UTL_NO_STATE}   /* UTL_DR_D3 */
};

bool
EVW_IsCompareEvent (UTL_StateType state)
{
    return ((state >= UTL_FIRST_STATE) && (state <= UTL_RESP_XCARE)) ? query[state].IsCompare : false;
}

bool
EVW_IsDriveEvent (UTL_StateType state)
{
    return ((state >= UTL_FIRST_STATE) && (state <= UTL_RESP_XCARE)) ? query[state].IsDrive : false;
}
