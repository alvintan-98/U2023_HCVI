//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Shah Alam
// envif_server_impl.cxx 
//
//      This file contains the implmentation of the envif server
//	side RPC calls. These calls are put in a separate file
//	so that the eal_server_test program can be built without
//	the shared memory stuff.
//
// History:
//   06/29/98  rst  Find the symbol from the object list, and (un)registered if
//                  the symbol is found.
//
//////////////////////////////////////////////////////////////////////

#include "envif_server.hxx"

#if defined(ENVISION)
#include <EVO_ExprObject.hxx>
#endif

//-h- void         registerObject()
//
//	This function registers the socket_id with the object
//
void         registerObject(int array_size, char** object_list, unsigned short socket_id, STS &sts)
{
   char err_buf[ 4096 ] = "The following objects are unable to register:";
   int  no_register     = 0;

#if defined(ENVISION)
   #if DEBUG
   TR_DEBUG0( WINDOW_NOTIFY, BIT_30, 0, "  Inside envif_server::registerObject()" );
   #endif
   for( int ii = 0; ii < array_size; ii++ )
   {
      const char* name = ( object_list[ii] ? object_list[ii] : "(null)" );

      SharedMemory::lock shmLock;
      BaseSymbol* symbol = TR_FindSymbol( name );
      #if DEBUG
      TR_DEBUG4( WINDOW_NOTIFY, BIT_30, 0, "    object[%d] = %s, symbol = "
                 "0x%08x, socket = %d", ii, name, symbol, socket_id );
      #endif

      if( symbol )
         symbol->RegisterSocket( socket_id );
      else
      {
         char buf[ 200 ];
         sprintf( buf, "  %s", name );
         strcat( err_buf, buf );
         no_register++;
      }
   }
#endif

   if( no_register ) sts.error( STS_ERROR, err_buf );
}


//-h- void         unregisterObject()
//
//	This function unregisters the socket_id from the object
//
void         unregisterObject(int array_size, char** object_list, unsigned short socket_id, STS &sts)
{
   char err_buf[ 4096 ] = "The following objects are unable to unregister:";
   int  no_unregister   = 0;

#if defined(ENVISION)
   #if DEBUG
   TR_DEBUG0( WINDOW_NOTIFY, BIT_30, 0, "  Inside envif_server::unregisterObject()" );
   #endif
   for( int ii = 0; ii < array_size; ii++ )
   {
      const char* name = ( object_list[ii] ? object_list[ii] : "(null)" );

      SharedMemory::lock shmLock;
      BaseSymbol* symbol = TR_FindSymbol( name );
      #if DEBUG
      TR_DEBUG4( WINDOW_NOTIFY, BIT_30, 0, "    object[%d] = %s, symbol = "
                 "0x%08x, socket_id = %s", ii, name, symbol, socket_id );
      #endif
      if( symbol )
         symbol->UnRegisterSocket( socket_id );
      else
      {
         char buf[ 200 ];
         sprintf( buf, "  %s", name );
         strcat( err_buf, buf );
         no_unregister++;
      }
   }
#endif

   if( no_unregister ) sts.error( STS_ERROR, err_buf );
}

//-h- void         registerExpresion()
//
//	This function registers the expressions with the object
//	corresponding to the expression. expr_obj_name can be
//      NULL if it's the default ExpressionObject object.
//
void         registerExpression(int array_size, char** expression_list, char* expr_obj_name, STS &sts)
{
#if defined(ENVISION)
   #if DEBUG
   TR_DEBUG0( WINDOW_NOTIFY, BIT_31, 0, "  Inside envif_server::registerExpression()" );
   #endif
   char err_buf[4096] = "The following expressions are unable to register:";
   int  no_register   = 0;

   SharedMemory::lock shmLock;
   if( !expr_obj_name ) return;
   EVO_ExprObject* symbol = (EVO_ExprObject*)TR_FindSymbol( expr_obj_name, EV_EXPR_OBJECT );
   if( symbol )
      for( int ii = 0; ii < array_size; ii++ )
      {
         #if DEBUG
         TR_DEBUG2( WINDOW_NOTIFY, BIT_31, 0, "    expression[%d] = %s", ii, expression_list[ii] );
         #endif
         const char* expression = ( expression_list[ii] ?
                                    expression_list[ii] : "" );
         int result = symbol->add_expression( expression );
         if( result == 0 )
         {
            char temp[256];
            sprintf( temp, " %s", expression );
            strcat( err_buf, temp );
            no_register++;
         }
      }
   else
   {
      sprintf( err_buf, "Unable to find the object name: %s", expr_obj_name );
      no_register = 1;
   }
   if( no_register ) sts.error( STS_ERROR, err_buf );
#endif
}


//-h- void         unregisterExpresion()
//
//	This function unregisters the expressions from the object
//	corresponding to the expression. expr_obj_name can be
//      NULL if it's the default ExpressionObject object.
//
void         unregisterExpression(int array_size, char** expression_list, char* expr_obj_name, STS &sts)
{
#if defined(ENVISION)
   #if DEBUG
   TR_DEBUG0( WINDOW_NOTIFY, BIT_31, 0, "  Inside envif_server::unregisterExpression()" );
   #endif
   char err_buf[4096] = "The following expressions are unable to unregister:";
   int  no_unregister   = 0;

   SharedMemory::lock shmLock;
   if( !expr_obj_name ) return;
   EVO_ExprObject* symbol = (EVO_ExprObject*)TR_FindSymbol( expr_obj_name, EV_EXPR_OBJECT );
   if( symbol )
      for( int ii = 0; ii < array_size; ii++ )
      {
         #if DEBUG
         TR_DEBUG2( WINDOW_NOTIFY, BIT_31, 0, "    expression[%d] = %s", ii, expression_list[ii] );
         #endif
         const char* expression = ( expression_list[ii] ?
                                    expression_list[ii] : "" );
         int result = symbol->remove_expression( expression );
         if( result == 0 )
         {
            char temp[256];
            sprintf( temp, " %s", expression );
            strcat( err_buf, temp );
            no_unregister++;
         }
      }
   else
   {
      sprintf( err_buf, "Unable to find the object name: %s", expr_obj_name );
      no_unregister = 1;
   }
   if( no_unregister ) sts.error( STS_ERROR, err_buf );
#endif
}


