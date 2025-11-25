#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>


#ifndef WIN32
#include "TraceMessage.h"
#endif

#include "DataTransfer.h"
#include "../StiUtil/StiException.h"

struct DataTransfer::DataObject * DataTransfer::stack = 0;


void DataTransfer::Push (unsigned int type, unsigned int size, void * data)
{
    if ( (type & DT_FATTYPE) == DT_VOID )
        return;

    if ( size == 0 )
        return;

    if ( (type & DT_ANYTYPE) == DT_ANYTYPE )
        type &= ~DT_ANYTYPE;

    if ( (type & DT_ANYSIGN) == DT_ANYSIGN )
        type &= ~DT_ANYSIGN;

    struct DataObject * element = new struct DataObject;
    element->type = type;
    element->size = size;
    element->data = data;
    
    AddToStack (element);
}

void * DataTransfer::Pop (unsigned int * type, unsigned int * size)
{
    if (!stack) return 0;

    struct DataObject * element = RemoveFromStack ();

    void * rdata = element->data;

    if ( type != NULL && type != 0 )
        *type = element->type;

    if ( size != NULL && size != 0 )
        *size = element->size;

    delete element;

    return rdata;
}


bool DataTransfer::Zero ( void )
{
    return ( ( stack ) ? false : true );
}

void DataTransfer::Clc ( void )
{
    struct DataObject * element;

    while (stack)
	{
		element = RemoveFromStack ();

		try 
		{
			free ( element->data );
		}
		catch (StiException &e) 
		{
#ifdef WIN32
			printf ( "DataTransfer: Unreferenced Stack Object." );
			printf ( e.GetMessage() );
#else
			StiTraceForEnvision("DataTransfer: Unreferenced Stack Object.", STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR);
			StiTraceForEnvision(e.GetMessage(), STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR);
#endif
		}

        delete ( element );
    }
}


void DataTransfer::AddToStack ( struct DataObject * element )
{
    element->stack = stack;
    stack = element;
}

struct DataTransfer::DataObject * DataTransfer::RemoveFromStack ( void )
{
    struct DataObject * element = stack;

    stack = element->stack;
    element->stack = 0;

    return element;
}

// Following are debug functions for DataTransfer.

static void mprint ( const char * text )
{
	char buff[256];

	sprintf (buff, "DataTransfer DEBUG: %s", text);

#ifdef WIN32
	printf ( buff );
#else
	StiTraceForEnvision ( buff, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ALWAYS );
#endif
}

static char * MakeValue ( char * buffer, unsigned int type, void * data, unsigned char element = 0 )
{
	switch (type & DT_FATTYPE )
	{
	case DT_BYTE:
		if ( ( type & DT_ANYTYPE ) == DT_INTEGER )
		{
			if ( ( type & DT_ANYSIGN ) == DT_UNSIGNED )
				sprintf ( buffer, "%u", ((unsigned char *) data)[element] );
			else if ( ( type & DT_ANYSIGN ) == DT_SIGNED )
				sprintf ( buffer, "%d", ((char *) data)[element] );
			else if ( isprint ( ((unsigned char *) data)[element] ) )
				sprintf ( buffer, "\'%c\'", ((unsigned char *) data)[element] );
			else
				buffer[0] = '\0';
		}
		else if ( isprint ( ((unsigned char *) data)[element] ) )
			sprintf ( buffer, "\'%c\'", ((unsigned char *) data)[element] );
		else
			buffer[0] = '\0';
		
		break;
		
	case DT_SHORT:
		if ( ( type & DT_ANYTYPE ) == DT_INTEGER )
		{
			if ( ( type & DT_ANYSIGN ) == DT_UNSIGNED )
				sprintf ( buffer, "%u", ((unsigned short *) data)[element] );
			else if ( ( type & DT_ANYSIGN ) == DT_SIGNED )
				sprintf ( buffer, "%d", ((short *) data)[element] );
			else
				buffer[0] = '\0';
		}
		else
			buffer[0] = '\0';
		
		break;
		
	case DT_LONG:
		if ( ( type & DT_ANYTYPE ) == DT_INTEGER )
		{
			if ( ( type & DT_ANYSIGN ) == DT_UNSIGNED )
				sprintf ( buffer, "%u", ((unsigned int *) data)[element] );
			else if ( ( type & DT_ANYSIGN ) == DT_SIGNED )
				sprintf ( buffer, "%d", ((signed int *) data)[element] );
			else
				buffer[0] = '\0';
		}
		else if ( ( type & DT_ANYTYPE ) == DT_FLOAT )
		{
			if ( ( type & DT_ANYSIGN ) == DT_UNSIGNED )
				buffer[0] = '\0';
			else if ( ( type & DT_ANYSIGN ) == DT_SIGNED )
				sprintf ( buffer, "%g", ((float *) data)[element] );
			else
				buffer[0] = '\0';
		}
		else
			buffer[0] = '\0';
		
		break;
		
	case DT_DOUBLE:
		if ( ( type & DT_ANYTYPE ) == DT_FLOAT )
		{
			if ( ( type & DT_ANYSIGN ) == DT_UNSIGNED )
				buffer[0] = '\0';
			else if ( ( type & DT_ANYSIGN ) == DT_SIGNED )
				sprintf ( buffer, "%g", ((double *) data)[element] );
			else
				buffer[0] = '\0';
		}
		else
			buffer[0] = '\0';
		
		break;
		
	default:
		buffer[0] = '\0';
	}

	return buffer;
}

extern "C" STISTATUS DTDumpStack ( void )
{
	unsigned int type, size;
	void * data;
	char value[56], buff[256];
	int param = 1;

	if ( DataTransfer::Zero() )
	{
		mprint ("Data Stack is empty.");
		return STISTATUS_OK;
	}

	while ( !DataTransfer::Zero() )
	{
		data = DataTransfer::Pop (&type, &size);

		if ( size == (type & DT_FATTYPE ) )
		{
			MakeValue ( value, type, data );

			sprintf ( buff, "Stack Element %u. Element size %u. One element.", param, type & DT_FATTYPE );

			if ( ( type & (DT_ANYTYPE|DT_ANYSIGN) ) == 0 )
				sprintf ( &buff[strlen(buff)], " Unknown Type.");
			else
				sprintf ( &buff[strlen(buff)], " Type%s%s.",
						( ( type & DT_ANYSIGN ) == DT_SIGNED ) ? " Signed" :
						( ( type & DT_ANYSIGN ) == DT_UNSIGNED ) ? " Unsigned" : "",
						( ( type & DT_ANYTYPE ) == DT_INTEGER ) ? " Integer" :
						( ( type & DT_ANYTYPE ) == DT_FLOAT ) ? " Float" : "" );

			if ( value[0] == '\0' )
			{
				unsigned int n;

				sprintf ( value, "%u", *((unsigned char *) data) );

				for ( n = 1; (n < 10) && (n < size); n++ )
					sprintf ( value, ", %u", ((unsigned char *) data)[n] );

				mprint ( buff );

				if ( size > 10 )
					sprintf (buff, "Content (first 10 bytes): %s <...>", value);
				else
					sprintf (buff, "Content: %s", value);
			}
			else
			{
				sprintf ( &buff[strlen(buff)], " Value: %s.", value );
			}

			mprint ( buff );
			
		}
		else // More then one element:
		{
			unsigned char elems;
			unsigned int esize = type & DT_FATTYPE;
			unsigned int isize = (unsigned int) floor (size / esize);

			if ( type == DT_BYTE ) // String
			{
				sprintf ( buff, "Stack Element %u. Element size %u. String Value \'%s\'.", param, esize, (char *) data);
			}
			else
			{
				sprintf ( buff, "Stack Element %u. Element size %u. %u full elements.", param, esize, isize); //SPR 161389

				if ( ( type & (DT_ANYTYPE|DT_ANYSIGN) ) == 0 )
					sprintf ( &buff[strlen(buff)], " Unknown Type.");
				else
					sprintf ( &buff[strlen(buff)], " Type%s%s.",
							( ( type & DT_ANYSIGN ) == DT_SIGNED ) ? " Signed" :
							( ( type & DT_ANYSIGN ) == DT_UNSIGNED ) ? " Unsigned" : "",
							( ( type & DT_ANYTYPE ) == DT_INTEGER ) ? " Integer" :
							( ( type & DT_ANYTYPE ) == DT_FLOAT ) ? " Float" : "" );

				mprint ( buff );

				for ( elems = 0; (elems < 10) && (elems < isize); elems++ )
				{
					MakeValue ( value, type, data, elems );

					if ( value[0] == '\0' )
					{
						unsigned int n;

						sprintf ( value, "%u", *((unsigned char *) data + esize*elems) );

						for ( n = 1; (n < 10) && (n < size); n++ )
							sprintf ( value, ", %u", ((unsigned char *) data + esize*elems)[n] );

						mprint ( buff );

						if ( size > 10 )
							sprintf (buff, "Data Element %u Content (first 10 bytes): %s <...>", elems, value);
						else
							sprintf (buff, "Data Element %u Content: %s", elems, value);
					}
					else
					{
						sprintf ( buff, "Data Element %u Value: %s.", elems, value );
					}

					mprint ( buff );
				}			

				if ( isize > 10 )
					mprint ("Only first ten data elements are displayed");
			}
		}

		free ( data );
	}

	return STISTATUS_OK;
}

