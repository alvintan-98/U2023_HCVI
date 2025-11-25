/**************************************************************************
	Copyright (C) Trillium A Division of LTX 1996. All rights reserved.

	resource_keeper_init.cxx

	Created: Anonymous

	Purpose:

	Example:

	Performance:

	Bugs:	None known.

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:
          09-26-96  vas  Code cleanup (Purify) SPR LTXtr07960

 ***************************************************************************/


#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
//#include <cmrpc.hxx>
#include <string.h>



extern char* tr_program_name;
extern int tr_sw_test_program;

//EV_CM_RESPONSE *
//ev_resource_keeper_init(int /* tcid */, char* /* tshost*/, char* /*default_host_name*/)
//{
  //     EV_CM_RESPONSE *result = NULL;

  //      if (!tr_sw_test_program)  {
  //        CLIENT *cl;
  //        cl = clnt_create(tshost,EV_CMPROG,EV_CMVERS,"tcp");
  //        if  (cl == NULL) {
  //           clnt_pcreateerror(tshost);
  //           exit(1);
  //        }
  //        EV_PROGRAM_REPORT rep;
  //        rep.prog = EV_OT_PROGRAM;
  //        rep.tcid = tcid;
  //        rep.pid = (int)getpid();
  //        strncpy(rep.tcname,default_host_name,HOSTLEN);
  //        rep.tcname[HOSTLEN -1] = '\0';
  //result = ev_report_1(&rep,cl);
  //        if (result == NULL) {
  //           clnt_perror(cl,tshost);
  //           exit(1);
  //        }
  //        else if (result->cm_result.status != EV_CM_SUCCESS) {
  //           if (result->cm_result.status == EV_CM_BADARG)
  //              fprintf(stderr,"%s: Sent to ev_cm bad arguments!\n", EV_NS(tr_program_name));
  //           else if (result->cm_result.status == EV_CM_FAIL) {
  //              switch (result->status) {
  //              case EV_BADPARAM:
  //                 fprintf(stderr,"%s: Sent to ev_cm bad parameters!\n", EV_NS(tr_program_name));
  //                 break;
  //              case EV_BADTCID:
  //                 fprintf(stderr,"%s: Illegal tcid number %d\n", EV_NS(tr_program_name),tcid);
  //                 break;
  //              case EV_WRONGTC:
  //                 fprintf(stderr,"%s: Illegal tc name %s\n", EV_NS(tr_program_name),EV_NS(default_host_name));
  //                 break;
  //              case EV_RESPONSE_SUCCESS:
  //                 EV_ASSERT0(0,"Status is EV_RESPONSE_SUCCESS for a EV_CM_FAIL! (coding inconsistency!)");
  //                 break;
  //              default:
  //                 fprintf(stderr,"%s: unknown status %d received from ev_cm!", EV_NS(tr_program_name),result->status);
  //                 break;
  //              }
  //           }
  //           fprintf(stderr,"%s: Reporting to ev_cm failed! %s aborting.\n", EV_NS(tr_program_name), EV_NS(tr_program_name));
  //           exit(1);
  //        }
  //        clnt_destroy(cl);
  //      }  /* art program will be stand alone */

//return result;
//};

