////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1990 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//      ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******            //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//  Module:   EV_File_Comm.cxx  -  implementation file for the EV_File_Comm class //
//                                                                                //
//  Created:  Bala Kulasekaran    Oct 2,  1992                                    //
//                                                                                //
//  Purpose:  method implementation for the EV_File_Comm used for load and save.  //
//                                                                                //
//  History:  Rev   Date      Intls  Comments                                     //
//            ---   ------    -----  -------------------------------------------  //
//            1.0   10/02/92  BK    Initial Implementation                        //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef _EV_File_Comm_hxx_
#include "EV_File_Comm.hxx"
#endif

/* ******************************************************************** */
/*                             EV_File_Comm                             */
/* Purpose:   constructor with custom data object create.               */
/* ******************************************************************** */
EV_File_Comm::EV_File_Comm (signed int wid) : EV_Comm (wid)
{
   SharedMemory::lock shmLock;
   Chrptr1dArray *info_holder =
     new(BASE_SHARED_SHMINFO) Chrptr1dArray(BASE_SHARED_SHMINFO);
   set_custom_data ( info_holder );
}

/* ******************************************************************** */
/*                             ~EV_File_Comm                            */
/* Purpose:   destructor that cleans out the custom data object.        */
/* ******************************************************************** */
EV_File_Comm::~EV_File_Comm ()
{
   SharedMemory::lock shmLock;
   Chrptr1dArray * info_holder = get_custom_obj ();
   if ( info_holder )
      delete info_holder;
   info_holder = NULL;
}

/* ******************************************************************** */
/*                             get_custom_obj                           */
/* Purpose:   get custom object                                         */
/* ******************************************************************** */
Chrptr1dArray * EV_File_Comm::get_custom_obj ()
{
   BaseSharedObjectPtr file_custom_data ( get_custom_data () );
   return ( (Chrptr1dArray *) file_custom_data.dref() );
}


