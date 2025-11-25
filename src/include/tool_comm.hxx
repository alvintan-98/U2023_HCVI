#ifndef TOOL_COMM_HXX
#define TOOL_COMM_HXX

/**********************************************************************************
        Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Subject:  tool_comm.hxx
	establish the connection between tool and Ev_exec.
	use TCP socket connection. define the client class.

	Name :    Shelley Jeng
	Date :    Mar. 2, 1994

************************************************************************************/
#include <stdio.h>

// use TCP communication
class tool_comm
{
  private:
    static int socket_fd;
    static FILE *fp;

  public:
    tool_comm();
    ~tool_comm();

    FILE*  get_fp();
    virtual void   close_connection();
    virtual void   init_connection();
};

#endif
