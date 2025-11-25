#include "StiArchive.h"
#include <ctype.h>

static char startTag[]="\0<tag ";
static int startTagLen=6;
static char nameTag[]="tag_name=";
static int nameTagLen=9;
static char endTag[]="\0end_tag>\0";
static int endTagLen=10;


StiArchive::StiArchive(CFile* pFile, UINT nMode, int nBufSize, void* lpBuf):CArchive(pFile, nMode, nBufSize, lpBuf)
{
	endTagFlag=false;
	errorFlag=false;
}



void StiWriteTag(CArchive& ar, const char * tag)
{
	char buffer[1024];
	/*int tag_size;
	//buffer overflow protection
	if (strlen(tag)> static_cast<size_t>(1024-startTagLen-nameTagLen-endTagLen))
		tag_size=(1024-startTagLen-nameTagLen-endTagLen);
	else
		tag_size=strlen(tag);*/
	//TODO - acceptable char protection

	memcpy(buffer,startTag,startTagLen);
	memcpy(buffer+startTagLen,nameTag,nameTagLen);
	memcpy(buffer+startTagLen+nameTagLen,tag,strlen(tag));
	memcpy(buffer+startTagLen+nameTagLen+strlen(tag),endTag,endTagLen);
	ar.Write(buffer,startTagLen+nameTagLen+strlen(tag)+endTagLen);
}

int StiReadTag(CArchive& ar, char* tag)
{
	char buffer[256];
	char ch;
	int count=0;
	//bool endTagFlag=false;
	//bool errorFlag=false;	
//	if (endTagFlag)
//		return STITAG_END_TAG_FOUND; //You need to clean End Tag first
	while (count<startTagLen) 
	{
		if (ar.Read(&ch,1)==0)
		{
			//errorFlag=true;
			return STITAG_EOF; //error - EOF reached
		}
		if (ch!=startTag[count++])
		{	
			//errorFlag=true;
			return STITAG_TAG_NOT_FOUND; //error - tag not found
		}
	}

	count=1;
	if (ar.Read(&ch,1)==0)
	{
		//errorFlag=true;
		return STITAG_EOF; 
	}
	if (ch==nameTag[0])
	{
		while (count<nameTagLen) 
		{
			if (ar.Read(&ch,1)==0)
			{
				//errorFlag=true;
				return STITAG_EOF; 
			}
			if (ch!=nameTag[count++])
			{
				//errorFlag=true;
				return STITAG_TAG_NOT_FOUND; //error - tag not found
			}
		}
	}
	else
	{	
		if (ch!=endTag[0])
		{
			//errorFlag=true;
			return STITAG_TAG_NOT_FOUND;
		}
		while (count<nameTagLen) 
		{
			if (ar.Read(&ch,1)==0)
			{
				//errorFlag=true;
				return STITAG_EOF; 
			}
			if (ch!=endTag[count++])
			{
				//errorFlag=true;
				return STITAG_TAG_NOT_FOUND; //error - tag not found
			}
		}
		//endTagFlag=true;
		return STITAG_END_TAG_FOUND; //error - end tag was found instead;
	}
	count=0;
	if (ar.Read(&ch,1)==0)
		return STITAG_EOF; 
	while (ch!='\0')
	{
		if (!isalnum(ch) && !isspace(ch))
		{
			//errorFlag=true;
			return STITAG_TAG_NOT_FOUND;
		}
		buffer[count++]=ch;
		if (count>255)
		{
			//errorFlag=true;
			return  STITAG_TAG_NOT_FOUND;
		}
		if (ar.Read(&ch,1)==0)
		{
			//errorFlag=true;
			return STITAG_EOF; 
		}
	}
	buffer[count]=ch;
	count=1; // You need to skip first char (/0) - already read.
	while (count<endTagLen) 
	{
		if (ar.Read(&ch,1)==0)
		{
			//errorFlag=true;
			return STITAG_EOF; 
		}
		if (ch!=endTag[count++])
		{
			//errorFlag=true;
			return  STITAG_TAG_NOT_FOUND; //error - tag not found
		}
	}
	strcpy(tag,buffer);
	return  STITAG_NO_ERROR;
}

int StiFindTag(CArchive& ar, const char* tag)
{	
	char buffer[1024];
	int result;
	result=StiReadTag(ar, buffer);
	
	if (result==STITAG_NO_ERROR)
	{	
		if (!strcmp(buffer,tag))
			return result; // nothing skipped
		else
			result=STITAG_TAG_NOT_FOUND; //continue search
	}

	while (result==STITAG_TAG_NOT_FOUND)
	{
		result=StiReadTag(ar, buffer);
		if (result==STITAG_NO_ERROR && strcmp(buffer,tag))
			result=STITAG_TAG_NOT_FOUND; //to skip wrong tag
	}
	if (result==STITAG_NO_ERROR)
		result=STITAG_TAGS_SKIPPED;
	return result;
}

