/* Modified to build under C++  09/16/93 -Neela */
// ported for linux compatibility 5/2004 Brune 


#include <unistd.h>
//#include <sys/ioctl.h>
#include <stdio.h>
//#include <sgtty.h>
//#include <fcntl.h>  
#include <termios.h>

static char first_time = 'Y';
static struct termios ttybuf_save;
static struct termios ttybuf;
//static struct sgttyb ttybuf_save;
//static struct sgttyb ttybuf;
/* ----------- */
void init_1key_mode()
{
//  ioctl(0,TIOCGETP,&ttybuf_save);    /* save the original state */
//  ioctl(0,TIOCGETP,&ttybuf);
  tcgetattr(0,&ttybuf_save);
  tcgetattr(0,&ttybuf);

  ttybuf.c_lflag |= ICANON;
  ttybuf.c_lflag &= ~ECHO;
//  ttybuf.sg_flags |= CBREAK;
//  ttybuf.sg_flags &= ~ECHO;
  first_time = 'N';
}
/* ----------- */
void enter_1key_mode()
{
  if (first_time == 'Y') init_1key_mode();
  //ioctl(0,TIOCSETP,ttybuf);
  tcsetattr(0,TCSANOW,&ttybuf);
}
/* ----------- */
void exit_1key_mode()
{
  if (first_time == 'N') 
//	  ioctl(0,TIOCSETP,ttybuf_save);     /* restore the original state */
	  tcsetattr(0,TCSANOW,&ttybuf_save);
}
