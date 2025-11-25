#include "ExtMicroCode.h"
#include <assert.h>
#include <stdlib.h>
#include <string>
#include <ctype.h>
#include <stdio.h>

// copy;								     
ExtMicroCode::ExtMicroCode(const ExtMicroCode &xm) : Dlink()
{									     
     Init();								     

     *this = xm;
}

// XMC_CFLAG;
// XMC_MODE;
// XMC_FLAG
ExtMicroCode::ExtMicroCode(XMCType type,unsigned int bits)
{
     Init();

     if (type == XMC_CFLAG)
     {
	  if (bits)
	  {
	       m_type                = XMC_CFLAG;
	       m_option.control      = new ControlFlags(bits);
	  }
     }
     else if (type == XMC_MODE)
     {
	  if (bits)
	  {
	       m_type                = XMC_MODE;
	       m_option.ms           = new ModeState(bits);
	  }
     }
     else if (type == XMC_FLAG)
     {
	  if (bits)
	  {
	       m_type                 = XMC_FLAG;
	       m_option.fs            = new FlagState(bits);
	  }
     }
     else
     {
	  assert(0);
     }
}

// XMC_INSTR_TRIG;
// XMC_SYNCBUS_SYNC;
ExtMicroCode::ExtMicroCode(XMCType type, const ChannelMapList *cml)
{
     assert(type == XMC_INSTR_TRIG || type == XMC_SYNCBUS_SYNC);

     Init();

     assert(cml);

     if (type == XMC_INSTR_TRIG)
     {
	  m_type    = XMC_INSTR_TRIG;
	  m_option.itc = new InstTriggerCommand(cml);
     }
     else if (type == XMC_SYNCBUS_SYNC)
     {
	  m_type    = XMC_SYNCBUS_SYNC;
	  m_option.sbc = new SyncBusCommand(cml);
     }
     else
     {
	  assert(0);
     }
}

ExtMicroCode::ExtMicroCode(const WaveTypeControl &wtc)
{
     Init();

     m_type       = XMC_WTC;
     m_option.wtc = new WaveTypeControl(wtc);
}

ExtMicroCode::ExtMicroCode(const WaveFormControl &wfc)
{
     Init();

     m_type       = XMC_WFC;
     m_option.wfc = new WaveFormControl(wfc);
}

// XMC_DSPC;
ExtMicroCode::ExtMicroCode(unsigned int dspSegmentID)
{
     Init();

     assert(dspSegmentID);

     m_type       = XMC_DSPC;
     m_option.dspc = new DSPSendControl(dspSegmentID);
}


// Load from binary file;
ExtMicroCode::ExtMicroCode(istream *in,
			   MsgList *ml)
{
     Init();

     assert(in);
     assert(ml);

	  unsigned char c = 0;

	  in->read((char *)&c, 1);
	  if (in->gcount() != 1)
	  {
	       NewErrorMsg(msg, "extended microcode - ");
	       AddMsgType(msg);

	       msg += "unable to read extended micro code type field";
	       ml->AddMsg(msg);
	       return;
	  }

	  switch((XMCType )c)
	  {
	  case XMC_NONE:
	  {
	       break;
	  }
	  case XMC_TSET:     // TSET Selection;
	  {
	       m_option.tset = new TsetReference(in, ml);

	       if (ml->AddedMsgs())
	       {
		    delete m_option.tset;
		    m_option.tset = (TsetReference *)0;
		    m_type        = XMC_NONE;
	       }
	       else
	       {
		    m_type = XMC_TSET;
	       }
	       break;
	  }

	  case XMC_DAC:      // Digital Acquire Control;
	  {
	       m_option.dac = new DataAcquireControl(in, ml);

	       if (ml->AddedMsgs())
	       {
		    delete m_option.dac;
		    m_option.dac = (DataAcquireControl *)0;
		    m_type       = XMC_NONE;
	       }
	       else
	       {
		    m_type = XMC_DAC;
	       }
	       break;
	  }
		    
	  case XMC_DSC:      // Digital Send Control;
	  {
	       m_option.dsc = new DataSendControl(in, ml);

	       if (ml->AddedMsgs())
	       {
		    delete m_option.dsc;
		    m_option.dsc = (DataSendControl *)0;
		    m_type       = XMC_NONE;
	       }
	       else
	       {
		    m_type = XMC_DSC;
	       }
	       break;
	  }

	  case XMC_CFLAG:    // Control Flag;
	  {
	       m_option.control = new ControlFlags(in, ml);

	       if (ml->AddedMsgs())
	       {
		    m_type = XMC_NONE;
		    delete m_option.control;
		    m_option.control = (ControlFlags *)0;
	       }
	       else
	       {
		    m_type           = XMC_CFLAG;
	       }
	       break;
	  }

	  case XMC_ASRM:      // Digital Acquire Control;
	  {
	       m_option.asrm = new AsyncronousSendControl(in, ml);

	       if (ml->AddedMsgs())
	       {
		    m_type = XMC_NONE;
		    delete m_option.asrm;
		    m_option.asrm = (AsyncronousSendControl *)0;
	       }
	       else
	       {
		    m_type           = XMC_ASRM;
	       }
	       break;
	  }
		   
	  case XMC_PDMARM:
	  {
	       break;
	  }

	  case XMC_INSTR_TRIG:
	  {
	       m_option.itc = new InstTriggerCommand(in, ml);
	       if (ml->AddedMsgs())
	       {
		    m_type = XMC_NONE;
		    delete m_option.itc;
		    m_option.itc = (InstTriggerCommand *)0;
	       }
	       else
	       {
		    m_type           = XMC_INSTR_TRIG;
	       }
	       break;
	  }

	  case XMC_SYNCBUS_SYNC:
	  {
	       m_option.sbc = new SyncBusCommand(in, ml);
	       if (ml->AddedMsgs())
	       {
		    m_type = XMC_NONE;
		    delete m_option.sbc;
		    m_option.sbc = (SyncBusCommand *)0;
	       }
	       else
	       {
		    m_type           = XMC_SYNCBUS_SYNC;
	       }
	       break;
	  }
	  case XMC_MODE:
	  {
	       m_option.ms = new ModeState(in, ml);
	       if (ml->AddedMsgs())
	       {
		    m_type = XMC_NONE;
		    delete m_option.ms;
		    m_option.ms = (ModeState *)0;
	       }
	       else
	       {
		    m_type           = XMC_MODE;
	       }
	       break;
	  }

	  case XMC_FLAG:
	  {
	       m_option.fs = new FlagState(in, ml);
	       if (ml->AddedMsgs())
	       {
		    m_type = XMC_NONE;
		    delete m_option.fs;
		    m_option.fs = (FlagState *)0;
	       }
	       else
	       {
		    m_type           = XMC_FLAG;
	       }
	       break;
	  }
	  case XMC_WTC:
	  {
	       m_option.wtc = new WaveTypeControl(in, ml);
	       if (ml->AddedMsgs())
	       {
		    m_type = XMC_NONE;
		    delete m_option.wtc;
		    m_option.wtc = (WaveTypeControl *)0;
	       }
	       else
	       {
		    m_type           = XMC_WTC;
	       }
	       break;
	  }
	  case XMC_WFC:
	  {
	       m_option.wfc = new WaveFormControl(in, ml);
	       if (ml->AddedMsgs())
	       {
		    m_type = XMC_NONE;
		    delete m_option.wfc;
		    m_option.wfc = (WaveFormControl *)0;
	       }
	       else
	       {
		    m_type           = XMC_WFC;
	       }
	       break;
	  }

      case XMC_DSPC:      // DSP Send Control;
      {
           m_option.dspc = new DSPSendControl(in, ml);

           if (ml->AddedMsgs())
           {
            delete m_option.dspc;
            m_option.dspc = (DSPSendControl *)0;
            m_type       = XMC_NONE;
           }
           else
           {
            m_type = XMC_DSPC;
           }
           break;
      }

	  default:
	  {
	       NewErrorMsg(msg, "extended microcode - ");
	       AddMsgType(msg);

	       msg += "illegal extended microcode type '";
	       msg += c;
	       msg += "'";
	       ml->AddMsg(msg);
	       return;
	  }
	  }
}

// parse from ascii;
ExtMicroCode::ExtMicroCode(char                 **line,
			   MsgList               *ml,
			   const PatternHeader   *ph,
			   const SourceFile      *sf,
			   const SourceLine      *sl)
{
     Init();

     assert(line && *line);
     assert(ml);
     assert(ph);

     char *s = *line;

     ml->ClearAddedCounters();

     while(*s && isspace(*s)) s++;
     if (TsetReference::IsStatement(s))
     {
	  m_option.tset = new TsetReference(&s, ml, ph, sf, sl);

	  if (ml->NumAddedMsgs(MSG_FATAL | MSG_ERROR))
	  {
	       delete m_option.tset;
	       m_option.tset = (TsetReference *)0;
	       m_type        = XMC_NONE;
	  }
	  else
	  {
	       m_type = XMC_TSET;
	  }
     }
     else if (WaveTypeControl::IsStatement(s, ph))
     {
	  m_option.wtc = new WaveTypeControl(&s, ml, ph, sf, sl);

	  if (ml->NumAddedMsgs(MSG_FATAL | MSG_ERROR))
	  {
	       delete m_option.wtc;
	       m_option.wtc = (WaveTypeControl *)0;
	       m_type       = XMC_NONE;
	  }
	  else
	  {
	       m_type = XMC_WTC;
	  }
     }
     else if (WaveFormControl::IsStatement(s, ph))
     {
	  m_option.wfc = new WaveFormControl(&s, ml, ph, sf, sl);

	  if (ml->NumAddedMsgs(MSG_FATAL | MSG_ERROR))
	  {
	       delete m_option.wfc;
	       m_option.wfc = (WaveFormControl *)0;
	       m_type       = XMC_NONE;
	  }
	  else
	  {
	       m_type = XMC_WFC;
	  }
     }
     else if (DataAcquireControl::IsStatement(s))
     {
	  m_option.dac = new DataAcquireControl(&s, ml, ph, sf, sl);

	  if (ml->NumAddedMsgs(MSG_FATAL | MSG_ERROR))
	  {
	       delete m_option.dac;
	       m_option.dac = (DataAcquireControl *)0;
	       m_type       = XMC_NONE;
	  }
	  else
	  {
	       m_type = XMC_DAC;
	  }
     }
     else if (DataSendControl::IsStatement(s))
     {
	  m_option.dsc = new DataSendControl(&s, ml, ph, sf, sl);

	  if (ml->NumAddedMsgs(MSG_FATAL | MSG_ERROR))
	  {
	       delete m_option.dsc;
	       m_option.dsc = (DataSendControl *)0;
	       m_type       = XMC_NONE;
	  }
	  else
	  {
	       m_type = XMC_DSC;
	  }
     }
     else if (DSPSendControl::IsStatement(s))
     {
      m_option.dspc = new DSPSendControl(&s, ml, ph, sf, sl);

      if (ml->NumAddedMsgs(MSG_FATAL | MSG_ERROR))
      {
           delete m_option.dspc;
           m_option.dspc = (DSPSendControl *)0;
           m_type       = XMC_NONE;
      }
      else
      {
           m_type = XMC_DSPC;
      }
     }
     else if (ControlFlags::IsStatement(s))
     {
	  m_option.control = new ControlFlags(&s, ml, ph, sf, sl);

	  if (ml->NumAddedMsgs(MSG_FATAL | MSG_ERROR))
	  {
	       delete m_option.control;
	       m_option.control = (ControlFlags *)0;
	       m_type            = XMC_NONE;
	  }
	  else
	  {
	       m_type = XMC_CFLAG;
	  }
     }
     else if (AsyncronousSendControl::IsStatement(s))

     {
	  m_option.asrm = new AsyncronousSendControl(&s, ml, ph, sf, sl);

	  if (ml->NumAddedMsgs(MSG_FATAL | MSG_ERROR))
	  {
	       delete m_option.asrm;
	       m_option.asrm = (AsyncronousSendControl *)0;
	       m_type            = XMC_NONE;
	  }
	  else
	  {
	       m_type = XMC_ASRM;
	  }
     }
     else if (_strnicmp(s, "pdmarm", 6) == 0)
     {
	  bool allowed = true;

	  if (DDType::GetDDType() != MTEST_DUTIO_DD1)
	  {
	       NewWarningMsg(msg, "pulse density modulation is not supported by the target dynamic digital subsystem - ignoring directive");
	       AddFileInfo(msg, sf, sl);
	       ml->AddMsg(msg);

	       allowed = false;
	  }

	  s += 6;

	  if (allowed)
	  {
	       m_type = XMC_PDMARM;
	  }
     }
     else if (InstTriggerCommand::IsStatement(s))
     {
	  m_option.itc = new InstTriggerCommand(&s, ml, ph, sf, sl);

	  if (ml->NumAddedMsgs(MSG_FATAL | MSG_ERROR))
	  {
	       delete m_option.itc;
	       m_option.itc = (InstTriggerCommand *)0;
	       m_type       = XMC_NONE;
	  }
	  else
	  {
	       m_type = XMC_INSTR_TRIG;
	  }
     }
     else if (SyncBusCommand::IsStatement(s))
     {
	  m_option.sbc = new SyncBusCommand(&s, ml, ph, sf, sl);

	  if (ml->NumAddedMsgs(MSG_FATAL | MSG_ERROR))
	  {
	       delete m_option.sbc;
	       m_option.sbc = (SyncBusCommand *)0;
	       m_type       = XMC_NONE;
	  }
	  else
	  {
	       m_type = XMC_SYNCBUS_SYNC;
	  }
     }
     else if (ModeState::IsStatement(s))
     {
	  m_option.ms = new ModeState(&s, ml, ph, sf, sl);

	  if (ml->NumAddedMsgs(MSG_FATAL | MSG_ERROR))
	  {
	       delete m_option.ms;
	       m_option.ms       = (ModeState *)0;
	       m_type            = XMC_NONE;
	  }
	  else
	  {
	       m_type = XMC_MODE;
	  }
     }
     else if (FlagState::IsStatement(s))
     {
	  m_option.fs = new FlagState(&s, ml, ph, sf, sl);

	  if (ml->NumAddedMsgs(MSG_FATAL | MSG_ERROR))
	  {
	       delete m_option.fs;
	       m_option.fs       = (FlagState *)0;
	       m_type            = XMC_NONE;
	  }
	  else
	  {
	       m_type = XMC_FLAG;
	  }
     }
     else if (*s)
     {
	  char buf[256];
	  unsigned int i = 0;
	  while(i < sizeof(buf)-1 && !isspace(*s) && *s) buf[i++] = *s++;
	  buf[i] = '\0';

	  NewErrorMsg(msg, "extended microcode - ");
	  AddFileInfo(msg, sf, sl);

	  msg += "illegal microcode extension field '";
	  msg += buf;
	  msg += "' - ignoring rest of vector";

	  ml->AddMsg(msg);
	  while(*s) s++;
     }

     *line = s;
     return;
}

ExtMicroCode::~ExtMicroCode()
{
     switch (m_type)
     {
     case XMC_NONE:
     {
	  break;
     }
     case XMC_TSET:     // TSET Selection;
     {
	  if (m_option.tset)
	  {
	       delete m_option.tset;
	       m_option.tset = (TsetReference *)0;
	  }
	  break;
     }
     case XMC_DSC:      // Digital Send Control;
     {
	  if (m_option.dsc)
	  {
	       delete m_option.dsc;
	       m_option.dsc = (DataSendControl *)0;
	  }
	  break;
     }
     case XMC_DSPC:      // DSP Send Control;
     {
      if (m_option.dspc)
      {
           delete m_option.dspc;
           m_option.dspc = (DSPSendControl *)0;
      }
      break;
     }
     case XMC_DAC:      // Digital Acquire Control;
     {
	  if (m_option.dac)
	  {
	       delete m_option.dac;
	       m_option.dac = (DataAcquireControl *)0;
	  }
	  break;
     }
     case XMC_CFLAG:    // Control Flag;
     {
	  if (m_option.control)
	  {
	       delete m_option.control;
	       m_option.control = (ControlFlags *)0;
	  }
	  break;
     }
     case XMC_ASRM:    // Asyncronous Receive Memory;
     {
	  if (m_option.asrm)
	  {
	       delete m_option.asrm;
	       m_option.asrm = (AsyncronousSendControl *)0;
	  }
	  break;
     }
     case XMC_PDMARM:
     {
	  break;
     }
     case XMC_INSTR_TRIG:    // INSTR_TRIG
     {
	  if (m_option.itc)
	  {
	       delete m_option.itc;
	       m_option.itc = (InstTriggerCommand *)0;
	  }
	  break;
     }
     case XMC_SYNCBUS_SYNC:
     {
	  if (m_option.sbc)
	  {
	       delete m_option.sbc;
	       m_option.sbc = (SyncBusCommand *)0;
	  }
	  break;
     }
     case XMC_MODE:
     {
	  if (m_option.ms)
	  {
	       delete m_option.ms;
	       m_option.ms = (ModeState *)0;
	  }
	  break;
     }
     case XMC_FLAG:
     {
	  if (m_option.fs)
	  {
	       delete m_option.fs;
	       m_option.fs = (FlagState *)0;
	  }
	  break;
     }
     case XMC_WTC:
     {
	  if (m_option.wtc)
	  {
	       delete m_option.wtc;
	       m_option.wtc = (WaveTypeControl *)0;
	  }
	  break;
     }
     case XMC_WFC:
     {
	  if (m_option.wfc)
	  {
	       delete m_option.wfc;
	       m_option.wfc = (WaveFormControl *)0;
	  }
	  break;
     }
     default:
     {
	  assert(0);
     }
     }
     m_type = XMC_NONE;
}

XMCType      
ExtMicroCode::Type       (void) const
{
     return m_type;
}


// if Type == XMC_CFLAG;
unsigned int
ExtMicroCode::GetControlBits(void) const
{
     return (m_type == XMC_CFLAG && m_option.control) ? m_option.control->GetControlFlags() : 0;
}


// if Type == XMC_TSET;
const char  *
ExtMicroCode::GetTsetName   (void) const
{
     return (m_type == XMC_TSET && m_option.tset) ?
	  m_option.tset->GetName() : (const char *)0;
}


// if Type == WMC_WTC;
WaveTypeOpcode  
ExtMicroCode::GetWaveTypeOpcode (void) const
{
     if (m_type == XMC_WTC)
     {
	  return m_option.wtc->GetWaveTypeOpcode();
     }
     return WTC_HOLD;
}


bool         
ExtMicroCode::SameExtMicroCode(const ExtMicroCode &xmc) const
{
     if (m_type == xmc.m_type)
     {
	  switch (m_type)
	  {
	  case XMC_NONE:
	  {
	       return 1;
	  }
	  case XMC_TSET:
	  {
	       return (m_option.tset && xmc.m_option.tset &&
		       *m_option.tset == *xmc.m_option.tset) ? 1 : 0;
	  }
	  case XMC_DSC:      // Digital Send Control;
	  {
	       return (m_option.dsc && xmc.m_option.dsc &&
		       *m_option.dsc == *xmc.m_option.dsc) ? 1 : 0;
	  }
	  case XMC_DAC:      // Digital Acquire Control;
	  {
	       return (m_option.dac && xmc.m_option.dac &&
		       *m_option.dac == *xmc.m_option.dac) ? 1 : 0;
	  }
	  case XMC_CFLAG:    // Control Flag;
	  {
	       return (m_option.control && xmc.m_option.control &&
		       *(m_option.control) == *(xmc.m_option.control))
		    ? 1 : 0;
	  }
	  case XMC_ASRM:      // Asyncronous Receive Memory
	  {
	       return (m_option.asrm && xmc.m_option.asrm &&
		       *m_option.asrm == *xmc.m_option.asrm) ? 1 : 0;
	  }
	  case XMC_PDMARM:
	  {
	       return 1;
	  }
	  case XMC_INSTR_TRIG:      // INSTR_TRIG
	  {
	       return (m_option.itc && xmc.m_option.itc &&
		       *m_option.itc == *xmc.m_option.itc) ? 1 : 0;
	  }
	  case XMC_SYNCBUS_SYNC:
	  {
	       return (m_option.sbc && xmc.m_option.sbc &&
		       *m_option.sbc == *xmc.m_option.sbc) ? 1 : 0;
	  }
	  case XMC_MODE:
	  {
	       return (m_option.ms && xmc.m_option.ms &&
		       *m_option.ms == *xmc.m_option.ms) ? 1 : 0;
	  }
	  case XMC_FLAG:
	  {
	       return (m_option.fs && xmc.m_option.fs &&
		       *m_option.fs == *xmc.m_option.fs) ? 1 : 0;
	  }
	  case XMC_WTC:
	  {
	       return (m_option.wtc && xmc.m_option.wtc &&
		       *m_option.wtc == *xmc.m_option.wtc) ? 1 : 0;
	  }
	  case XMC_WFC:
	  {
	       return (m_option.wfc && xmc.m_option.wfc &&
		       *m_option.wfc == *xmc.m_option.wfc) ? 1 : 0;
	  }
      case XMC_DSPC:      // DSP Send Control;
      {
           return (m_option.dspc && xmc.m_option.dspc &&
               *m_option.dspc == *xmc.m_option.dspc) ? 1 : 0;
      }
      default: 
          return 0;
	  }
     }
     return 0;
}

bool         
ExtMicroCode::operator==      (const ExtMicroCode &xmc) const
{
     return SameExtMicroCode(xmc);
}

bool         
ExtMicroCode::operator!=      (const ExtMicroCode &xmc) const
{
     return (*this == xmc) ? 0 : 1;
}

ExtMicroCode &
ExtMicroCode::operator=      (const ExtMicroCode &xmc)
{
	if (this==&xmc) return *this;
     switch (m_type)
     {
     case XMC_NONE:
     {
	  break;
     }
     case XMC_TSET:     // TSET Selection;
     {
	  if (m_option.tset)
	  {
	       delete m_option.tset;
	       m_option.tset = (TsetReference *)0;
	  }
	  break;
     }
     case XMC_DSC:      // Digital Send Control;
     {
	  if (m_option.dsc)
	  {
	       delete m_option.dsc;
	       m_option.dsc = (DataSendControl *)0;
	  }
	  break;
     }
     case XMC_DAC:      // Digital Acquire Control;
     {
	  if (m_option.dac)
	  {
	       delete m_option.dac;
	       m_option.dac = (DataAcquireControl *)0;
	  }
	  break;
     }
     case XMC_CFLAG:    // Control Flag;
     {
	  if (m_option.control)
	  {
	       delete m_option.control;
	       m_option.control = (ControlFlags *)0;
	  }
	  break;
     }
     case XMC_ASRM:      // Asyncronous Receive Memory;
     {
	  if (m_option.asrm)
	  {
	       delete m_option.asrm;
	       m_option.asrm = (AsyncronousSendControl *)0;
	  }
	  break;
     }
     case XMC_PDMARM:
     {
	  break;
     }
     case XMC_INSTR_TRIG:      
     {
	  if (m_option.itc)
	  {
	       delete m_option.itc;
	       m_option.itc = (InstTriggerCommand *)0;
	  }
	  break;
     }
     case XMC_SYNCBUS_SYNC:
     {
	  if (m_option.sbc)
	  {
	       delete m_option.sbc;
	       m_option.sbc = (SyncBusCommand *)0;
	  }
	  break;
     }
     case XMC_MODE:
     {
	  if (m_option.ms)
	  {
	       delete m_option.ms;
	       m_option.ms = (ModeState *)0;
	  }
	  break;
     }
     case XMC_FLAG:
     {
	  if (m_option.fs)
	  {
	       delete m_option.fs;
	       m_option.fs = (FlagState *)0;
	  }
	  break;
     }
     case XMC_WTC:
     {
	  if (m_option.wtc)
	  {
	       delete m_option.wtc;
	       m_option.wtc = (WaveTypeControl *)0;
	  }
	  break;
     }
     case XMC_WFC:
     {
	  if (m_option.wfc)
	  {
	       delete m_option.wfc;
	       m_option.wfc = (WaveFormControl *)0;
	  }
	  break;
     }
     case XMC_DSPC:      // Digital Send Control;
     {
      if (m_option.dspc)
      {
           delete m_option.dspc;
           m_option.dspc = (DSPSendControl *)0;
      }
      break;
     }
     default:
     {
	  assert(0);
     }
     }

     m_type = xmc.m_type;

     switch (xmc.m_type)
     {
     case XMC_NONE:
     {
	  break;
     }
     case XMC_TSET:
     {
	  if (xmc.m_option.tset)	
	  {
	       m_option.tset = new TsetReference(*xmc.m_option.tset);
	  }
	  break;
     }
     case XMC_DSC:      // Digital Send Control;
     {
	  if (xmc.m_option.dsc)
	  {
	       m_option.dsc = new DataSendControl(*xmc.m_option.dsc);
	  }
	  break;
     }
     case XMC_DAC:      // Digital Acquire Control;
     {
	  if (xmc.m_option.dac)
	  {
	       m_option.dac = new DataAcquireControl(*xmc.m_option.dac);
	  }
	  break;
     }
     case XMC_CFLAG:    // Control Flag;
     {
	  if (xmc.m_option.control)
	  {
	       m_option.control = new ControlFlags(*xmc.m_option.control);
	  }
	  break;
     }
     case XMC_ASRM:      // ASyncronous Receive Memory;
     {
	  if (xmc.m_option.asrm)
	  {
	       m_option.asrm = new AsyncronousSendControl(*xmc.m_option.asrm);
	  }
	  break;
     }
     case XMC_PDMARM:
     {
	  break;
     }
     case XMC_INSTR_TRIG:
     {
	  if (xmc.m_option.itc)
	  {
	       m_option.itc = new InstTriggerCommand(*xmc.m_option.itc);
	  }
	  break;
     }
     case XMC_SYNCBUS_SYNC:
     {
	  if (xmc.m_option.sbc)
	  {
	       m_option.sbc = new SyncBusCommand(*xmc.m_option.sbc);
	  }
	  break;
     }
     case XMC_MODE:
     {
	  if (xmc.m_option.ms)
	  {
	       m_option.ms = new ModeState(*xmc.m_option.ms);
	  }
	  break;
     }
     case XMC_FLAG:
     {
	  if (xmc.m_option.fs)
	  {
	       m_option.fs = new FlagState(*xmc.m_option.fs);
	  }
	  break;
     }
     case XMC_WTC:
     {
	  if (xmc.m_option.wtc)
	  {
	       m_option.wtc = new WaveTypeControl(*xmc.m_option.wtc);
	  }
	  break;
     }
     case XMC_WFC:
     {
	  if (xmc.m_option.wfc)
	  {
	       m_option.wfc = new WaveFormControl(*xmc.m_option.wfc);
	  }
	  break;
     }
     case XMC_DSPC:      // DSP Send Control;
     {
      if (xmc.m_option.dspc)
      {
           m_option.dspc = new DSPSendControl(*xmc.m_option.dspc);
      }
      break;
     }
     default:
     {
	  assert(0);
     }
     }

     return *this;
}

#ifdef TEST_ExtMicroCode

int
main(int argc, char **argv)
{
     ExtMicroCode xm1("tset1");
     ExtMicroCode xm2(1, ASRM_TRIGGER);
     ExtMicroCode xm3(1, DAC_HOLD);
     ExtMicroCode xm4(XMC_CFLAG, CF_MATCH | CF_SBSYNC);

     if (xm1.Type() != XMC_TSET)  return 1;
     if (!xm1.GetTsetName())      return 1;
     if (strcmp(xm1.GetTsetName(), "tset1") != 0) return 1;
     if (xm2.Type() != XMC_ASRM)  return 1;
     if (xm3.Type() != XMC_DAC)   return 1;
     if (xm4.Type() != XMC_CFLAG) return 1;

     ExtMicroCode *xm;

     xm = new ExtMicroCode(xm1);
     if (*xm != xm1) return 1;
     delete xm;

     xm = new ExtMicroCode(xm2);
     if (*xm != xm2) return 1;
     delete xm;

     xm = new ExtMicroCode(xm3);
     if (*xm != xm3) return 1;
     delete xm;

     xm = new ExtMicroCode(xm4);
     if (*xm != xm4) return 1;
     delete xm;

     char *line1 = "T=TSET1";
     char *line2 = "R1=TRIGGER";
     char *line3 = "A1=HOLD";
     char *line4 = "C={MATCH,T0TRIG}";

     MsgList ml;

     PinStateList  psl;
     TimingSet     ts("tset1", psl);
     TimingSetList tsl;
     tsl.AddTimingSet(ts);
     ChannelMapList cml;

     VectorLabel wave1("wave1", VL_WAVE);
     VectorLabelList vll;
     vll.AddVectorLabel(wave1);

     PatternHeader ph;
     ph.SetChannelMapList(&cml);
     ph.SetTimingSetList(&tsl);
     ph.SetVectorLabelList(&vll);

     xm = new ExtMicroCode(&line1, &ml, &ph);
     if (ml.NumMsgs() != 0) return 1;
     if (*xm != xm1)        return 1;
     delete xm;

     xm = new ExtMicroCode(&line2, &ml, &ph);
     if (ml.NumMsgs() != 0) return 1;
     if (*xm != xm2)        return 1;
     delete xm;

     xm = new ExtMicroCode(&line3, &ml, &ph);
     if (ml.NumMsgs() != 0) return 1;
     if (*xm != xm3)        return 1;
     delete xm;

     xm = new ExtMicroCode(&line4, &ml, &ph);
     if (ml.NumMsgs() != 0) return 1;
     if (*xm != xm4)        return 1;
     delete xm;

     char *fileName  = "ExtMicroCode.dat";
     char *asciiFile = "ExtMicroCode.txt";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     xm1.WriteBinary(&bout);
     xm2.WriteBinary(&bout);
     xm3.WriteBinary(&bout);
     xm4.WriteBinary(&bout);

     bout.close();

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     xm = new ExtMicroCode(&bin, &ml);
     if (*xm != xm1) return 1;
     delete xm;

     xm = new ExtMicroCode(&bin, &ml);
     if (*xm != xm2) return 1;
     delete xm;

     xm = new ExtMicroCode(&bin, &ml);
     if (*xm != xm3) return 1;
     delete xm;

     xm = new ExtMicroCode(&bin, &ml);
     if (*xm != xm4) return 1;
     delete xm;

     bin.close();

     ofstream aout(asciiFile, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << asciiFile << "' could not be opened\n";
	  return 1;
     }

     xm1.WriteASCII(&aout);
     aout.write("\r\n", 2);

     xm2.WriteASCII(&aout);
     aout.write("\r\n", 2);

     xm3.WriteASCII(&aout);
     aout.write("\r\n", 2);

     xm4.WriteASCII(&aout);
     aout.write("\r\n", 2);

     aout.close();

     return 0;
}

#endif


/** EMACS **
 * Local variables:
 * mode: c++
 * c-set-tyle: k&r
 * End:
 */
