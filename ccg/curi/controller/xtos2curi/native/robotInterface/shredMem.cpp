//#include "stdafx.h"
#include <sharedMem.h>
#include <CSharedStruct.h>

#define IOR_BLOCK_SIZE	2048

typedef struct 
{
   char m_IOR[IOR_BLOCK_SIZE];
   char m_STATUS[128];
   int  m_iSTATUS;
} sharedData;



CSharedStruct<sharedData> xtos2isgCorbaShare("xtos2isgCorbaShare");

char getIOR_buffer[(IOR_BLOCK_SIZE*2)];

const char *getIOR(void)
{

	strcpy(getIOR_buffer, xtos2isgCorbaShare->m_IOR);

	return getIOR_buffer;
}



const char *setIOR(const char *ior)
{
	if (!ior) strcpy(xtos2isgCorbaShare->m_IOR, "");
	else strcpy(xtos2isgCorbaShare->m_IOR, ior);
	return ior;
}


