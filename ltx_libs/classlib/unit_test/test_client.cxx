#include <util/ltx_trans_path.h>
#include <stdio.h> 
#include <string.h>
#include <varargs.h>
#include <stdlib.h>
#include <sys/file.h>
 
#include "include/ltx_std.h"
#include "include/sts.hxx" 
#include "include/status.h"
#include "include/mbx_ipc.hxx"  
#include "include/ipc_msg.hxx"  

#define ASTAT status_$t   


 
/*-h- VOID  main () 
 * 
 *      Main() is the mailbox client which opens  a mailbox,sends  messages to
 *      the server and gets the server reply.
 *     
 *     
 */  

VOID main () 
{
 TEXT    mbx_name[MAX_PNAME];
 STS     sts(STS_MSG); 
 DSP_HDR hdr;
 WORD    r;
 TEXT    wbuf[18];
 TEXT    rbuf[18];

 strcpy (mbx_name,"test_mailbox");  
 strcpy (wbuf,"This is a message");
 
 MBX_IPC mbx_client;  
 mbx_client.open (mbx_name,2,sts); 
 if (!sts.ok ())
      return;
 fprintf (stdout,"channel is opened\n"); 
 IPC_MSG dsp_msg;

 while (1) 
 { 

  hdr.source = 2;
  hdr.dest   = 1;
  hdr.cmd    = 10;                            
  hdr.head   = 1;
  hdr.eoc    = YES; 
  hdr.len    = 0; 
  
 dsp_msg.write_msg (&mbx_client,hdr,sts);  
 dsp_msg.write (&wbuf, LCOUNT (sizeof (wbuf)),sts);
 dsp_msg.close_write (sts); 
 fprintf (stdout,"Message  is sent\n"); 

 dsp_msg.read_msg (&mbx_client,hdr,sts);
 if (dsp_msg.read (&rbuf, LCOUNT (sizeof (rbuf),sts)));
  fprintf (stdout,"%s\n",rbuf);
 dsp_msg.close_read (sts);   
  if (!(*rbuf)) 
       {
       fprintf (stdout,"No data read");
       return;
       }       

  hdr.source = 2;
  hdr.dest   = 1;
  hdr.cmd    = 20;                            
  hdr.head   = 1;
  hdr.eoc    = NO; 
  hdr.len    = 0; 

 
 dsp_msg.write_msg (&mbx_client,hdr,sts);  

 for (WORD i =  0; i <= 2000; i++) 
   dsp_msg.write (i,sts); 
 dsp_msg.close_write(sts); 
 
 fprintf (stdout,"Number of words written %d\n",i); 

 dsp_msg.read_msg (&mbx_client,hdr,sts);

 for (i = 0; i <= 200; i++)  
  {
    if ( dsp_msg.read (r,sts))
           fprintf (stdout,"word read %d\n",r);
   
         else
            fprintf (stdout,"ERROR word read %d\n",i);
   }
  
 dsp_msg.close_read (sts);      
 fprintf (stdout,"Number of words read %d\n",i);    
  }
 }






