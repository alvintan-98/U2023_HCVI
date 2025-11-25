
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: socketop.c

	Created: Ivy Chow  1/2/90

	Purpose: create a server socket and connect a known port.

	Example: <show how it is used>

	Performance: <time and / or space measurements>

	Bugs:	<if you know any, describe them here>

	Limitations & Side effects: <cautions to the user>

	Coding and Maintenance Information: <notes to however may maintain this>

	History: 09/16/93 Modified for C++ -Neela

 ***************************************************************************/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <errno.h>
#include <netdb.h>
