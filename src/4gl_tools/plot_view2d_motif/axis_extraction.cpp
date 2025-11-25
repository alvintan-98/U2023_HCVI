////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1995 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// Copyright (C) Trillium A Division of LTX 1995
// Author: Val Greene
// This module takes a EVO_Plots TestSpace/DataSpace and extracts dimension axis
// information, such a labeling strings, current, min, max values.
//

#include <tool_globals.hxx>
static char variance_report[1024];
static char footer_report[1024];

extern Gcm *gcm;
extern EV_Comm *parent_comm;
extern evm_noname *object_holder;
extern plot_model *modelx;
extern char *header_xrt[4]; // 3-17-94 VG
extern char *footer_xrt[FOOTER_SIZE]; // 3-17-94 VG


void build_footer_string ()  // 10-18-95 VG
{
  SharedMemory::lock shmLock;
  UNO_Shmoo *plot_holder = modelx->get_plot();
  if ( plot_holder )
    {
      int i = 0, num = plot_holder->GetNumAxes();
//       for ( i=0; i< FOOTER_SIZE; i++ )
// 	{
//           if ( footer_xrt[i] )
// 	    {
//               free (footer_xrt[i]);
//               footer_xrt[i] = NULL;
// 	    }
// 	}
//       for ( i=0; i<num; i++ )
// 	footer_xrt[i] = strdup( modelx->get_ndimension_footer(i) );

      modelx->set_shmoo_string ( AREA_TITLE, S_STRING_VARIANCE1, modelx->get_ndimension_footer(modelx->dim0()));
      modelx->set_shmoo_string ( AREA_TITLE, S_STRING_VARIANCE1+1, modelx->get_ndimension_footer(modelx->dim1()));
    }
}


