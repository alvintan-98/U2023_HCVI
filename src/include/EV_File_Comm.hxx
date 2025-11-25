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
//  Module:   EV_File_Comm.hxx  -  include file for the EV_File_Comm class        //
//                                                                                //
//  Created:  Bala Kulasekaran    Oct 2,  1992                                    //
//                                                                                //
//  Purpose:  definition for the EV_File_Comm used for load and save.             //
//                                                                                //
//  History:  Rev   Date      Intls  Comments                                     //
//            ---   ------    -----  -------------------------------------------  //
//            1.0   10/02/92  BK    Initial Implementation                        //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef _EV_File_Comm_hxx_
#define _EV_File_Comm_hxx_

#ifndef RTM_HXX
#include <rtm.hxx>
#endif

#ifndef CHRPTR_1D_ARRAY_HXX
#include <Chrptr1dArray.hxx>
#endif

#ifndef EV_COMM_HXX
#include  <EV_Comm.hxx>        // inter-tool communication
#endif

#define EV_FILETOOL_MODE      0
#define EV_FILETOOL_TOOLNAME  1
#define EV_FILETOOL_MESSAGE   2
#define EV_FILETOOL_DIRECTORY 3
#define EV_FILETOOL_FILENAME  5


class EV_File_Comm : public EV_Comm 
{
   private :
      Chrptr1dArray * get_custom_obj ();
   public :
      EV_File_Comm (signed int wid);
      ~EV_File_Comm ();
      char *get_file_information ( int field );
      void set_file_information ( int field, char* value );
};


#endif
