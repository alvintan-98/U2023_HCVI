////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <Profiler/ProfilerTimer.hxx>
#include <UTL_OA_Profiler.h>


// UTL namespace
namespace UTL
{
  //--------------------------------------------------------------------------
  Profiler::Profiler(const char *Description)
      : pt(0)
  {
      if (Description != NULL && ProfilerTimer::isEnabled())
      {
      pt = new ProfilerTimer(Description, __FILE__, __LINE__, 0);
  }
  }

  Profiler::Profiler(const StringS &Description)
       : pt(0)
   {
       if (Description.Valid() && ProfilerTimer::isEnabled())
       {
           m_description = Description;
           pt = new ProfilerTimer(m_description, __FILE__, __LINE__, 0);
       }
   }

  //--------------------------------------------------------------------------
  Profiler::Profiler(const char *Description, const char *Comment)
      : pt(0)
  {
      if (Description != NULL && Comment != NULL && ProfilerTimer::isEnabled())
      {
      pt = new ProfilerTimer(Description, __FILE__, __LINE__, Comment);
  }
  }

  Profiler::Profiler(const StringS &Description, const StringS &Comment)
       : pt(0)
   {
       if (Description.Valid() && Comment.Valid() && ProfilerTimer::isEnabled())
       {
           m_description = Description;
           m_comment = Comment;
           pt = new ProfilerTimer(m_description, __FILE__, __LINE__, m_comment);
       }
   }


  //--------------------------------------------------------------------------
  Profiler::~Profiler()
  {
    delete (ProfilerTimer *)pt; // Note: deleting a NULL pointer will not cause a crash
  }

  //--------------------------------------------------------------------------
  void Profiler::Marker(const char *Comment)
  {
    if (Comment != NULL && ProfilerTimer::isEnabled()) {
      ProfilerTimer marker("Profiler Marker", __FILE__, __LINE__, Comment);
    }
  }
  //--------------------------------------------------------------------------
} // namespace UTL
//==============================================================================

