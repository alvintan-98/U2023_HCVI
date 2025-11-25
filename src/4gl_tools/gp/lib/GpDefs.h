//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2011 by LTX-Credence.                                               //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module : Guided Programming module for TestTool
// Created: 09 02 2011
// Description:
//             
//
// History:
//            2011/09/02  amovsisy Created.
//            2011/09/02  amovsisy Added Debug Macros.
//
//////////////////////////////////////////////////////////////////////////////////////
#ifndef GP_DEFS
#define GP_DEFS

#ifdef _WINDOWS

	extern AppFrame* pTest;
#endif

#ifdef _WINDOWS	//debug macros available in Windows
    extern bool g_inUT;
	#define D_TSTART() if(!g_inUT)pTest->StartTimer();
	#define D_TSTOP(segment) if(!g_inUT)pTest->StopTimer(segment);
	#define D_DISPLAY_POS(pos, segment)   if(!g_inUT)pTest->DisplayPos(pos, segment);
	#define D_DISPLAY(str, segment)   if(!g_inUT)pTest->Display(str, segment);
	#define D_DISPLAY_1(str, arg1, segment)   if(!g_inUT){char ddd_buf[128]; sprintf(ddd_buf, str, arg1); pTest->Display(ddd_buf, segment);}
	#define D_DISPLAY_2(str, arg1, arg2, segment)   if(!g_inUT){char ddd_buf[128]; sprintf(ddd_buf, str, arg1, arg2); pTest->Display(ddd_buf, segment);}
	#define D_DISPLAY_3(str, arg1, arg2, arg3, segment)   if(!g_inUT){char ddd_buf[128]; sprintf(ddd_buf, str, arg1, arg2, arg3); pTest->Display(ddd_buf, segment);}
	#define D_DISPLAY_4(str, arg1, arg2, arg3, arg4, segment)   if(!g_inUT){char ddd_buf[128]; sprintf(ddd_buf, str, arg1, arg2, arg3, arg4); pTest->Display(ddd_buf, segment);}
#else  //debug macros are not available in Linux
	#define D_TSTART() 
	#define D_TSTOP(segment) 
	#define D_DISPLAY_POS(pos, segment)
	#define D_DISPLAY(str, segment)
	#define D_DISPLAY_1(str, arg1, segment)
	#define D_DISPLAY_2(str, arg1, arg2, segment)
	#define D_DISPLAY_3(str, arg1, arg2, arg3, segment)
	#define D_DISPLAY_4(str, arg1, arg2, arg3, arg4, segment)
#endif

#endif// GP_DEFS
