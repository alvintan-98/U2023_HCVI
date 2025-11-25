#ifdef UNUSED_CADENCE
/******************************************************************
 *		Copyright 1998, LTX Corporation, Westwood, MA
 *
 *	Author: Yufeng Xiong
 *      Date:   Oct. 18, 1999
 *	led_client.cxx
 *
 ******************************************************************/


LED_CLIENT::LED_CLIENT(SOCK_IPC *sock_ipc, int head, STS &sts) :
   hd(head),
   sipc(sock_ipc)
{
}







void LED_CLIENT::isCadenceProgramChanged(
   BOOL&	changed,
   STS&	sts)

{
}


#endif // UNUSED_CADENCE
