////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ShmValidate.cxx
// Created:     Apr 14, 2005
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              04/14/05  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "ShmValidate.hxx"
#include "../ShmFreeManager.hxx"

// CONSTANT DECLARATION ********************************************************

const char*  ShmValidate::m_command  = "ShmValidate";
ShmValidate* ShmValidate::m_instance = NULL;

// GLOBAL VARIABLE DECLARATION *************************************************

extern char *tr_program_name;
ENVDebugOptionCallback ShmValidateCallback( ShmValidate::CommandName(),
                                            ShmValidate::EnableFeature,
                                            ShmValidate::Parse,
                                            ShmValidate::EnableFeature,
                                            ShmValidate::HelpOptions,
                                            ShmValidate::HelpDescription,
                                            ShmValidate::HelpDetails,
                                            ShmValidate::Status,
                                            NULL,
                                            ShmValidate::Reset,
                                            false,
                                            true );

// CLASS IMPLEMENTATION ********************************************************

EV_RefString ShmValidate::HelpOptions( void )
{
   EV_RefString str;
   str.sprintf( "[off [key] | run [key] | key] -- where key is between from 1 to %d",
                ShmSegmentData::MAX_NUM_SEGMENTS - 1 );
   return str;
} // ShmValidate::HelpOptions */

//------------------------------------------------------------------------------
EV_RefString ShmValidate::HelpDescription( void )
{
   return "Turns on the shared memory validation feature.";
} // ShmValidate::Help */

//------------------------------------------------------------------------------
EV_RefString ShmValidate::HelpDetails( void )
{
   return( "When the shared memory validation feature is turned on, it runs the shared "
           "memory integrity checks whenever the shared memory semaphore is released. "
           "All shared memory segments are validated by default. Specific shared "
           "memory segments can be validated by specifying only those segment keys.\n" +

           ENVDebugOptionCallback::OptLine +
           ENVDebugOptionCallback::TabChar +
           "off turn off the feature.  If key is given, turn off that key." +

           ENVDebugOptionCallback::OptLine +
           ENVDebugOptionCallback::TabChar +
           "run run the validation checks right now, i.e. don't wait for semaphore "
           "release.  If key is given, validate that key. If no key is given,"
           "validates all keys." +

           ENVDebugOptionCallback::OptLine +
           ENVDebugOptionCallback::TabChar +
           "key by default, all keys are validated.  However, a list of keys can " 
           "be given in a form of comma (',') separated lists.  A range of keys "
           "can be given by using a dash ('-'). For example, '5,7,10-12' will "
           "validate segments 5, 7, 10, 11 and 12.\n"
      );
} // ShmValidate::Help */

//------------------------------------------------------------------------------
bool ShmValidate::EnableFeature( ENVDebugOptionData& t_option )
{
   ShmValidateCallback.SetEnabled();
   ShmValidate::instance();
   return ( m_instance ? Parse( t_option, OptionStartup ) : false );
} // ShmValidate::EnableFeature */

//------------------------------------------------------------------------------
bool ShmValidate::Status( EV_RefString& t_status )
{
   // No feature enable, so it is empty
   if( !isEnabled() ) return false;
   if( m_instance->ShmVKey( 0 )) return true;

   int  key   = 1;
   bool comma = false;
   t_status = NULL;
   while( key < ShmSegmentData::MAX_NUM_SEGMENTS )
   {
      if( m_instance->ShmVKey( key ))
      {
         if( comma ) t_status.concatSprintf( "," );
         t_status.concatSprintf( " %d", key );
         comma = true;

         if( m_instance->ShmVKey( key+1 ))
         {
            t_status.concatSprintf( " -" );
            for( key++; ( key < ShmSegmentData::MAX_NUM_SEGMENTS ) && m_instance->ShmVKey( key ); key++ )
               ;
            t_status.concatSprintf( " %d", key - 1 );
         }
      }

      key++;
   }

   if( t_status.isEmpty() ) t_status = "off";
   return true;
} // ShmValidate::status */

//------------------------------------------------------------------------------
bool ShmValidate::isEnabled( void )
{
   return ShmValidateCallback.IsEnabled() && m_instance && m_instance->m_enable;
}

//------------------------------------------------------------------------------
ShmValidate* ShmValidate::instance( void )
{
   if( m_instance == NULL )
   {
      m_instance = ( ShmValidate* )EV_DebugShmemCore::FindSection( CommandName() );

      if( m_instance == NULL )
         m_instance = ( ShmValidate* )EV_DebugShmemCore::SetSection( CommandName(),
                                                                      new ShmValidate() );
   }

   return m_instance;
}

//------------------------------------------------------------------------------
ShmValidate::ShmValidate( void )
   : m_enable( false )
{
   ResetAllShmVKey();
} // ShmValidate::ShmValidate */

//------------------------------------------------------------------------------
void ShmValidate::displayResult( ENVDebugOptionData* t_option,
                                 const EV_RefString& t_segment )
{
   EV_RefString output( m_command );

   if( t_segment.hasString() )
      output += ": segment number(s) " + t_segment + "successfully validated!!\n";
   else
      output += ": no segment has been validated!!\n";

   if( t_option )
      t_option->AppendReport( output );
   else
      fprintf( stderr, "%s", output.getSafeString() );
} // ShmValidate::displayResult */

//------------------------------------------------------------------------------
bool ShmValidate::Parse( ENVDebugOptionData&     t_option,
                         ENVDebugOptionParseMode t_mode )
{
   const char* argv = t_option.GetArg();

   if( argv == NULL )
   {
      // request to turn all the feature on
      if( t_mode != OptionSyntaxCheck )
      {
         m_instance->ResetAllShmVKey();
         m_instance->m_enable = true;
         m_instance->SetShmVKey( 0 );
      }
      return true;
   }

   bool off = false;
   bool run = false;
   bool key_set = false;

   if( strcmp( argv, "off" ) == 0 )      off = true;
   else if( strcmp( argv, "run" ) == 0 ) run = true;
   if( off || run ) argv = t_option.NextArg();

   if(( t_mode != OptionSyntaxCheck ) && !run )
   {
      m_instance->ResetAllShmVKey();
      m_instance->m_enable = true;
   }

   // if no args after run, validate all the segments
   if( run && ( argv == NULL ))
   {
      // using run with no args should always validate - so set the enable flag
      // if it is not already set, and then set it back when we are done.
      bool prevEnabled = m_instance->m_enable;
      m_instance->m_enable = true;
      m_instance->SetShmVKey(0);
      Validate( &t_option );
      m_instance->m_enable = prevEnabled;
      return true;
   }

   int fail = 0;
   EV_RefString validatedSegments;
   while( argv && ((( '0' < argv[0] ) && ( argv[0] <= '9' )) || ( argv[0] == ',' )))
   {
      EV_String cmd( argv );
      int pos = -1;

      do
      {
         int key = atoi( argv + pos + 1 );
         if( t_mode != OptionSyntaxCheck )
         {
            if( run )
            {
               fail = m_instance->validate( key, &t_option );
               validatedSegments.concatSprintf("%d, ", key);
            }
            else
            {
               key_set = true;
               m_instance->SetShmVKey( key );
            }
         }

         int prev = pos + 1;
         pos = cmd.locate( ',', prev );
         int dash = cmd.locate( '-', prev );

         // dash is the last item without any more list
         //if(( pos < 0 ) && ( dash >= 0 )) pos = cmd.length();

         // a range of keys between comma
         if( dash > 0  &&  fail == 0 )
         {
            int to = atoi( argv + dash + 1 );
            for( int ii = key + 1; ii <= to  &&  fail == 0; ii++ )
               if( t_mode != OptionSyntaxCheck )
               {
                  if( run )
                  {
                     fail = m_instance->validate( ii, &t_option );
                     validatedSegments.concatSprintf("%d, ", ii);
                  }
                  else
                  {
                     key_set = true;
                     m_instance->SetShmVKey( ii );
                  }
               }
         }
      }
      while( pos >= 0 && fail == 0 );
      argv = t_option.NextArg();
   }

   if( run && !fail ) displayResult( &t_option, validatedSegments );

   if(( t_mode != OptionSyntaxCheck ) && off && key_set )
      for( int key = 0; key < ShmSegmentData::MAX_NUM_SEGMENTS; key++ )
         if( m_instance->ShmVKey( key )) m_instance->ResetShmVKey( key );
         else m_instance->SetShmVKey( key );

   return true;
} // ShmValidate::Parse */

//------------------------------------------------------------------------------
int ShmValidate::Validate( ENVDebugOptionData* t_option )
{
   EV_RefString output;
   if( !isEnabled() ) return 0;

   bool all_keys = m_instance->ShmVKey( 0 );

   int fail = 0;
   int numKeys = 0;
   ShmSegmentManager* mgr = ( ShmSegmentManager* )BaseSegmentManager::Instance();
   ShmSegmentIterator segIter( mgr );

   // diana, 11/28/06 - updated this to stop iterating if a failure is detected
   // because once we find corruption the sizes are probably wrong and we  are likely
   // to segfault if we try to continue.
   for( ShmHeader* seg = segIter.Segment(); seg && !fail;
        ++segIter, seg = segIter.Segment(), ++numKeys )
   {
      ShmSegmentKey key = seg->GetKey();
      if( all_keys || m_instance->ShmVKey( key ))
      {
         fail = m_instance->validate( key, t_option );
         output.concatSprintf( "%d, ", key );
      }
   }

   if( !fail ) displayResult( t_option, output );

   return fail;
} // ShmValidate::validate */

//------------------------------------------------------------------------------
int ShmValidate::validate( int t_key, ENVDebugOptionData* t_option )
{
   int fail = 0;
   int prev = 0;
   ShmSegmentManager* mgr = ( ShmSegmentManager* )BaseSegmentManager::Instance();
   ShmBlockIterator iter( mgr, ShmBlockIterator::AllBlocks, t_key );

   // diana, 11/28/06 - updated this to stop iterating if a failure is detected
   // because once we find corruption the sizes are probably wrong and we are likely
   // to segfault if we try to continue.
   for( ShmHeader* hdr = iter.Block(); hdr && !fail; ++iter, hdr = iter.Block() )
   {
      EV_RefString output;
      if( !hdr->Validate() ) // Problem with validation
      {
         output.concatSprintf( "%s: Validate segment_list[%d], info_ptr(%08x), "
                               "ShmHeader is corrupted!  Check value is %d, "
                               "should be 5!  Size is %d, should never be 0!\n",
                               EV_NS( tr_program_name ), t_key, hdr,
                               hdr->GetAlwaysFive(),
                               hdr->GetFullSize() );
         fail++;
      }

      if( prev != hdr->GetPrevSize() )
      {
         output.concatSprintf( "%s: Validate segment_list[%d], info_ptr(%08x), "
                               "ShmHeader is corrupted!  Previous ShmHeader's "
                               "size was %d.  This one thinks it was %d!\n",
                               EV_NS( tr_program_name ), t_key, hdr,
                               hdr->GetPrevSize(), prev );
         fail++;
      }

      // diana, 6/18/2012 -- add check on ShmFreeNode to make sure its next and prev
      // pointers look like valid shmptrs
      // Did this as part of 137578 because that was what was getting corrupted.
      if (!hdr->IsAllocated()) {
        unsigned32 segSize = mgr->SegmentSize();
        unsigned32 numKeys = ShmSegmentData::Instance()->NumKeys();

        ShmFreeNode *freeNode = (ShmFreeNode*)hdr;
        const ShmFreeNodePtr &next = freeNode->Next();
        const ShmFreeNodePtr &prev = freeNode->Previous();

        // note: both key and offset == 0 is SHMNULL and that is ok
        //            key != 0 and in correct range and offset 0 also ok
        //       but if key is 0, offset better be 0 too or something is wrong
        if ((next.addr.key == 0 && next.addr.offset != 0) ||
            next.addr.key >= numKeys || next.addr.offset >= segSize) {
          output.concatSprintf("%s: Validate segment_list[%d], info_ptr(%08x), "
                               "ShmFreeNode has corrupted key(%d) or offset(%d) in its next ptr!\n"
                               "Valid keys are 1 - %d, and valid offsets are 0 - %d\n",
                               EV_NS( tr_program_name ), t_key, hdr,
                               next.addr.key, next.addr.offset,
                               numKeys - 1, segSize - 1);
          fail++;          
        }

        if ((prev.addr.key == 0 && prev.addr.offset != 0) ||
            prev.addr.key >= numKeys || prev.addr.offset >= segSize) {
          output.concatSprintf("%s: Validate segment_list[%d], info_ptr(%08x), "
                               "ShmFreeNode has corrupted key(%d) or offset(%d) in its previous ptr!\n"
                               "Valid keys are 1 - %d, and valid offsets are 0 - %d\n",
                               EV_NS( tr_program_name ), t_key, hdr,
                               prev.addr.key, prev.addr.offset,
                               numKeys - 1, segSize - 1);
         fail++;          
        }
      }

      if( output.hasString() )
      {
         if( t_option ) t_option->AppendReport( output );
         else
            fprintf( stderr, "%s", output.getSafeString() );
      }

      prev = hdr->GetFullSize();
   }

   return fail;
}
//==============================================================================
