#include "WaveType.h"
#include "DDTypes.h"

#include <assert.h>

typedef struct
{
     const char     *name;
     unsigned int  min;
     unsigned int  ddType;
} WaveSourceTypes;

typedef struct
{
     const char     *name;
     unsigned int  min;
     unsigned int  ddType;
} WaveModeTypes;

WaveSourceTypes wst[] =
{
     { "dspsend",       7, LTXFX_DD1 },
     { "regsend",       7, LTXFX_DD1 },
     { "capture",       7, LTXFX_DD1 },
     { (const char *)0, 0, LTXFX_DD1 },
};

WaveModeTypes wmt[] =
{
     { "parallel",      8, LTXFX_DD1 },
     { "serial msb",   10, LTXFX_DD1 },
     { "serial lsb",   10, LTXFX_DD1 },
     { (const char *)0, 0, LTXFX_DD1 },
};

const unsigned int WaveType::UNDEFINED_VALUE = 0xFFFFFFFF;

#define STATEMENT ".wavetype"

// create default
WaveType::WaveType()
{
     Init();

     m_channelMapList      = new ChannelMapList;
     m_vectorReferenceList = new VectorReferenceList;
}

// create specific
WaveType::WaveType(const char            *name,
		   WaveSource             ws,
		   WaveMode               wm,
		   unsigned int          length,
		   unsigned int          width,
		   const ChannelMapList  *cml) 
     : Label(name)
{
     assert(name && *name);
     assert(ws >= WS_DSPSEND  && ws < WS_LAST);
     assert(wm >= WM_PARALLEL && wm < WM_LAST);
     assert(cml);

     Init();

     m_waveSource          = ws;
     m_waveMode            = wm;
     m_length              = length;
     m_width               = width;
     m_channelMapList      = new ChannelMapList(*cml);
     m_vectorReferenceList = new VectorReferenceList;
}

// copy;
WaveType::WaveType(const WaveType &wt)
     : Label(wt)
{
     Init();

     *this = wt;
}

// load from Binary
WaveType::WaveType(istream    *in,
		   MsgList    *ml)
     : Label(in, ml)
{
     assert(in);
     assert(ml);

     Init();

     try
     {
	  unsigned char c;

	  in->read((char *)&c, 1);

	  if ((WaveSource)c >= WS_LAST)
	  {
	       NewErrorMsg(msg, STATEMENT);
	       msg += " - undefined wave source '";
	       msg += c;
	       msg += "'";

	       ml->AddMsg(msg);
	  }
	  else
	  {
	       m_waveSource = (WaveSource)c;
	  }

	  in->read((char *)&c, 1);
	  if ((WaveMode)c >= WM_LAST)
	  {
	       NewErrorMsg(msg, STATEMENT);
	       msg += " - undefined wave mode '";
	       msg += c;
	       msg += "'";

	       ml->AddMsg(msg);
	  }
	  else
	  {
	       m_waveMode = (WaveMode)c;
	  }

	  if (!BinaryFile::Read32BitLong(in, &m_length))
	  {
	       NewErrorMsg(msg, STATEMENT);
	       msg += " - unable to read wave type length '";
	       msg += c;
	       msg += "'";

	       ml->AddMsg(msg);
	       m_length = 0;
	  }

	  if (!BinaryFile::Read32BitLong(in, &m_width))
	  {
	       NewErrorMsg(msg, STATEMENT);
	       msg += " - unable to read wave type width '";
	       msg += c;
	       msg += "'";

	       ml->AddMsg(msg);
	       m_length = 0;
	  }

	  m_channelMapList      = new ChannelMapList(in, ml);
	  m_vectorReferenceList = new VectorReferenceList(in, ml);
     }
     catch(...)
     {
	  throw;
     }
}

#define Abort ml->AddMsg(msg); *line = s; return;

// parse - used for .wavetype <name> <wavesource> <wavemode> <length> vectors <width> bits = { <channel map list> }
WaveType::WaveType(char                 **line, 
		   MsgList               *ml, 
		   const ChannelMapList  *cml,
		   const SourceFile      *sf,
		   const SourceLine      *sl)
{
	Init();
	assert(line && *line);
	assert(ml);
	char *s = *line;

	while(*s && isspace(*s)) s++;
	if (_strnicmp(s, STATEMENT, strlen(STATEMENT)) == 0)
	{
		s += strlen(STATEMENT);
		while(*s && isspace(*s)) s++;
		unsigned int n = ml->NumMsgs();

		Label l(&s, ml, sf, sl);
		if (ml->NumMsgs() != n)
		{
			NewErrorMsg(msg, STATEMENT);
			msg += " directive - ";
			AddFileInfo(msg, sf, sl);
			msg += "invalid label name";
			Abort;
		}

		// assign name
		Label::Name(l);

		unsigned int i;
		// Wave Source
		while(*s && isspace(*s)) s++;
		for(i=0; wst[i].name; i++) {
			if (_strnicmp(s, wst[i].name, wst[i].min) == 0)
				break;
		}

		if (wst[i].name)
		{
			if (!DDType::Allowed(wst[i].ddType))
			{
				NewWarningMsg(msg, "wave source - ");
				AddFileInfo(msg, sf, sl);
				msg += "'";
				msg += wst[i].name;
				msg += "' is not supported by the target dynamic digital subsystem - ignoring directive";
				ml->AddMsg(msg);
				Abort;
			}
			else
			{
				m_waveSource  = (WaveSource)i;
				s            += wst[i].min;
			}
		}
		else
		{
			NewErrorMsg(msg, "wave source - ");
			AddFileInfo(msg, sf, sl);

			if (*s)
			{
				msg += "unknown source '";
				while(*s && !isspace(*s)) 
				{
					msg += *s;
					s++;
				}
				msg += "'";
			}
			else
			{
				msg += "missing source type";
			}
			ml->AddMsg(msg);
			Abort;
		}

		// Wave Mode
		while(*s && isspace(*s)) s++;

		for(i=0; wmt[i].name; i++)
		{
			if (_strnicmp(s, wmt[i].name, wmt[i].min) == 0)
			{
				break;
			}
		}
		if (wmt[i].name) {
			if (!DDType::Allowed(wmt[i].ddType))
			{
				NewWarningMsg(msg, "wave mode - ");
				AddFileInfo(msg, sf, sl);
				msg += "'";
				msg += wmt[i].name;
				msg += "' is not supported by the target dynamic digital subsystem - ignoring directive";
				ml->AddMsg(msg);
				Abort;
			}
			else {
				m_waveMode  = (WaveMode)i;
				s            += wmt[i].min;
				// Length
				while(*s && isspace(*s)) s++;
				if (isdigit(*s)) {
					m_length = (unsigned int)atol(s);
					while(*s && isdigit(*s)) s++;
				}
				else
				{
					NewErrorMsg(msg, "wave length - ");
					AddFileInfo(msg, sf, sl);

					if (*s)	{
						msg += "expected wave length not '";
						while(*s && !isspace(*s)) {
							msg += *s;
							s++;
						}
						msg += "'";
					}
					else {
						msg += "missing wave length";
						ml->AddMsg(msg);
					}
					Abort;
				}

				while(*s && isspace(*s)) s++;
				if (_strnicmp(s, "VECTORS", 7) != 0) {
					NewWarningMsg(msg, "wave length - ");
					AddFileInfo(msg, sf, sl);
					msg += "expected 'vectors'";
					ml->AddMsg(msg);
				}
				else
					s += 7;

				// Width
				while(*s && isspace(*s)) s++;
				if (isdigit(*s))	{
					m_width = (unsigned int)atol(s);
					while(*s && isdigit(*s)) s++;
				}
				else {
					NewErrorMsg(msg, "wave width - ");
					AddFileInfo(msg, sf, sl);

					if (*s)	{
						msg += "expected wave width not '";
						while(*s && !isspace(*s)) {
							msg += *s;
							s++;
						}
						msg += "'";
					}
					else {
						msg += "missing wave width";
						ml->AddMsg(msg);
					}
					Abort;
				}

				while(*s && isspace(*s)) s++;
				if (_strnicmp(s, "BITS", 4) != 0) {
					NewWarningMsg(msg, "wave length - ");
					AddFileInfo(msg, sf, sl);
					msg += "expected 'vectors'";
					ml->AddMsg(msg);
				}
				else
					s += 4;
			}
		}
		else
		{
			// No wave mode specified
			m_waveMode = WM_UNDEFINED;
			m_length = UNDEFINED_VALUE;
			m_width = UNDEFINED_VALUE;
		}

		// skip optional "=" 
		while(*s && isspace(*s)) s++;
		if ('=' == *s)
			s++;

		// Channel Map List
		n = ml->NumMsgs();

		while(*s && isspace(*s)) s++;
		if (*s != '{')
		{
			NewWarningMsg(msg, STATEMENT);
			AddFileInfo(msg, sf, sl);
			msg += "- expected '{'";
			if (*s)
			{
				msg += " not '";
				msg += *s;
				msg += "'";
			}
		}
		else
			s++;

		ChannelMapList *ncml = new ChannelMapList(&s, ml, cml, sf, sl);

		if (s && *s && isspace(*s)) s++;
		if (*s != '}')
		{
			NewWarningMsg(msg, STATEMENT);
			AddFileInfo(msg, sf, sl);
			msg += "- expected '}'";
			if (*s)
			{
				msg += " not '";
				msg += *s;
				msg += "'";
			}
		}
		else 
		{
			s++;
		}

		m_channelMapList = ncml;

		if (m_channelMapList->NumPins() == 0)
		{
			NewErrorMsg(msg, STATEMENT);
			AddFileInfo(msg, sf, sl);
			msg += " directive - you must specify at least one pin for the waveform";
			ml->AddMsg(msg);
		}

		while(*s && isspace(*s)) s++;
		if (*s != '\0')
		{
			NewWarningMsg(msg, STATEMENT);
			AddFileInfo(msg, sf, sl);
			msg += " directive - unexpected extra characters '";
			msg += s;
			msg += "'";
			ml->AddMsg(msg);
		}
		m_vectorReferenceList = new VectorReferenceList;
	}
	*line = s;
}

WaveType::~WaveType()
{
     if (m_channelMapList)
     {
	  delete m_channelMapList;
	  m_channelMapList = (ChannelMapList *)0;
     }
     if (m_vectorReferenceList)
     {
	  delete m_vectorReferenceList;
	  m_vectorReferenceList = (VectorReferenceList *)0;
     }
}


// returns true if .wavetype statement
bool 
WaveType::IsDirective(const char *s)
{
     assert(s);

     while(*s && isspace(*s)) s++;
     return (_strnicmp(s, STATEMENT, strlen(STATEMENT)) == 0) ? true : false;
}

bool          
WaveType::SameWaveType   (const WaveType &wt)  const
{
     return (SameLabel(wt) &&
	     m_waveSource == wt.m_waveSource &&
	     m_waveMode   == wt.m_waveMode   &&
	     m_length     == wt.m_length     &&
	     m_channelMapList->SameChannelMapList(*wt.m_channelMapList))
	  ? true : false;
}

bool          
WaveType::operator==     (const WaveType &wt)  const
{
     return SameWaveType(wt) ? true : false;
}

bool          
WaveType::operator!=     (const WaveType &wt)  const
{
     return SameWaveType(wt) ? false : true;
}

bool 
WaveType::operator==(const Label &l2) const
{
     return (SameLabel(l2)) ? 1 : 0;
}

bool 
WaveType::operator==(const char  *l2) const
{
     return (SameLabel(l2)) ? 1 : 0;
}

bool 
WaveType::operator!=(const Label &l2) const
{
     return (*this == l2) ? 0 : 1;
}

bool 
WaveType::operator!=(const char  *l2) const
{
     return (*this == l2) ? 0 : 1;
}

const WaveType &
WaveType::operator=     (const WaveType &wt)
{
	if (this==&wt) return *this;
     assert(wt.m_channelMapList);
     assert(wt.m_vectorReferenceList);

     if (m_channelMapList)
     {
	  delete m_channelMapList;
	  m_channelMapList = (ChannelMapList *)0;
     }
     if (m_vectorReferenceList)
     {
	  delete m_vectorReferenceList;
	  m_vectorReferenceList = (VectorReferenceList *)0;
     }

     m_waveSource          = wt.m_waveSource;
     m_waveMode            = wt.m_waveMode;
     m_length              = wt.m_length;
     m_width               = wt.m_width;
     m_channelMapList      = new ChannelMapList     (*wt.m_channelMapList);
     m_vectorReferenceList = new VectorReferenceList(*wt.m_vectorReferenceList);

     return *this;
}




