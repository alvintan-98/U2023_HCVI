#include "VectorData.h"
#include <assert.h>

// copy;
VectorData::VectorData(const VectorData  &vectorData) : Dlink()
{
     Init();

     *this = vectorData;
}

// create;
VectorData::VectorData(unsigned int       numChannelMaps,
		       const ChannelData **channelData)
{
     Init();

     if (numChannelMaps)
     {
	  assert(channelData);

	  m_channelData    = new ChannelData *[numChannelMaps];
	  m_numChannelMaps = numChannelMaps;

	  memset(m_channelData, 0, m_numChannelMaps * sizeof(ChannelData *));

	  unsigned int i;
	  for(i=0; i < m_numChannelMaps; i++)
	  {
	       assert(channelData[i]);

	       m_channelData[i] = new ChannelData(*channelData[i]);
	  }
     }
}	

// parse;
VectorData::VectorData(char               **line,
		       MsgList             *ml,
		       const PatternLabel  *pl,
		       const VectorData    *previousVectorData,
		       const SourceFile    *sf,
		       const SourceLine    *sl)
{
     Init();

     assert(line && *line);
     assert(ml);
     assert(pl);

     if (previousVectorData)
     {
	  assert(previousVectorData->NumChannelMaps() == pl->NumChannelMaps());
     }

     unsigned int i;

     i = pl->NumChannelMaps();

     if (i)
     {
	  m_channelData    = new ChannelData *[i];
	  m_numChannelMaps = i;

	  memset(m_channelData, 0, m_numChannelMaps * sizeof(ChannelData *));

	  for(i=0; i < m_numChannelMaps; i++)
	  {
	       const ChannelData *previousChannelData;

	       if (previousVectorData)
	       {
		    previousChannelData = previousVectorData->GetAtChannelData(i);
	       }
	       else
	       {
		    previousChannelData = (const ChannelData *)0;
	       }

	       if (previousChannelData)
	       {
		    m_channelData[i] = new ChannelData(line,
						       ml,
						       previousChannelData,
						       sf,
						       sl);
	       }
	       else
	       {
		    const ChannelMap *chmap   = pl->GetAtChannelMap(i);
		    unsigned int     numPins = 0;
		    if (chmap)
		    {
			 numPins = chmap->NumPins();
		    }

		    m_channelData[i] = new ChannelData(line,
						       ml,
						       (const unsigned char *)0,
						       numPins,
						       sf,
						       sl);
	       }
	  }
     }
}

// load from binary file;
VectorData::VectorData(istream           *in,
		       MsgList           *ml,
		       unsigned int      nBlocks,
		       unsigned int     *nBlockSizes)
{
     Init();

     assert(in);
     assert(ml);

     uint32_t i = 0;

     try
     {
	  if (nBlocks == 0)
	  {
	       i = 0;

	       if (!BinaryFile::Read32BitLong(in, &i))
	       {
		    i = 0;
		
		    NewErrorMsg(msg, "vector data - ");
		    AddMsgType(msg);

		    msg += "unable to read number of channel data blocks - "
			 "setting to zero";
		    ml->AddMsg(msg);
	       }
	  }
	  else
	  {
	       i = nBlocks;
	  }

	  if (i)
	  {
	       m_channelData    = new ChannelData *[i];
	       m_numChannelMaps = i;

	       memset(m_channelData, 0, m_numChannelMaps * sizeof(ChannelData *));

	       for(i=0; i < m_numChannelMaps; i++)
	       {
		    unsigned int size = (nBlockSizes && nBlocks) ? nBlockSizes[i] : 0;
		    if (nBlockSizes && nBlocks) assert(size);
		    m_channelData[i]   = new ChannelData(in, ml, size);
	       }
	  }
     }
     catch(...)
     {
	  if (m_channelData)
	  {
	       for(i=0; i < m_numChannelMaps; i++)
	       {
		    if (m_channelData[i])
		    {
			 delete m_channelData[i];
			 m_channelData[i] = (ChannelData *)0;
		    }
		    delete[] m_channelData;
		    m_channelData    = (ChannelData **)0;
		    m_numChannelMaps = 0;
	       }
	  }

	  throw;
    }
}

VectorData::~VectorData()
{
     if (m_channelData)
     {
	  unsigned int i;

	  for(i=0; i < m_numChannelMaps; i++)
	  {
	       if (m_channelData[i])
	       {
		    delete m_channelData[i];
		    m_channelData[i] = (ChannelData *)0;
	       }
	  }
	  delete[] m_channelData;

	  m_channelData    = (ChannelData **)0;
	  m_numChannelMaps = 0;
     }
}

// save to file;
#ifdef TEST_VectorData
void               
VectorData::WriteBinary      (ostream     *out,
			      bool         compact) const
{
     assert(out);

     try
     {
	  unsigned int i;

	  if (!compact)
	  {
	       i = m_numChannelMaps;
	       BinaryFile::Write32BitLong(out, &i);
	  }
	 
	  if (m_numChannelMaps)
	  {
	       for(i=0; i < m_numChannelMaps; i++)
	       {
		    const ChannelData *cd;
		    cd = GetAtChannelData(i);
		    assert(cd);

		    cd->WriteBinary(out, compact);
	       }
	  }
     }
     catch(...)
     {
	  throw;
     }
}
#endif
// member access; 
   
unsigned int      
VectorData::NumChannelMaps (void)               const
{
     return m_numChannelMaps;
}

const ChannelData *
VectorData::GetAtChannelData (unsigned int index) const
{
     if (index < m_numChannelMaps && m_channelData)
     {
	  return m_channelData[index];
     }
     return (const ChannelData *)0;
}

bool               
VectorData::SameVectorData   (const VectorData &vectorData) const
{
     if (m_numChannelMaps == vectorData.m_numChannelMaps)
     {
	  unsigned int i;
	  for(i = 0; i < m_numChannelMaps; i++)
	  {
	       const ChannelData *cd1, *cd2;
	       cd1 = GetAtChannelData(i);
	       cd2 = vectorData.GetAtChannelData(i);
	       if (!((!cd1 && !cd2) ||
		     (cd1 && cd2 && cd1->SameChannelData(*cd2))))
	       {
		    return 0;
	       }
	  }
	  return 1;
     }
     return 0;
}
    
bool               
VectorData::operator==       (const VectorData &vectorData) const
{
     return (SameVectorData(vectorData)) ? 1 : 0;
}

bool               
VectorData::operator!=       (const VectorData &vectorData) const
{
     return (*this == vectorData) ? 0 : 1;
}



const VectorData  &
VectorData::operator=        (const VectorData &vectorData)
{
	if (this==&vectorData) return *this;
     unsigned int i;

     if (m_channelData)
     {
	  for(i=0; i < m_numChannelMaps; i++)
	  {
	       if (m_channelData[i])
	       {
		    delete m_channelData[i];
		    m_channelData[i] = (ChannelData *)0;
	       }
	  }
	  delete[] m_channelData;

	  m_channelData    = (ChannelData **)0;
	  m_numChannelMaps = 0;
     }

     if (vectorData.m_numChannelMaps)
     {
	  assert(vectorData.m_channelData);

	  m_channelData    = new ChannelData *[vectorData.m_numChannelMaps];
	  m_numChannelMaps = vectorData.m_numChannelMaps;

	  memset(m_channelData, 0, m_numChannelMaps * sizeof(ChannelData *));

	  for(i=0; i < m_numChannelMaps; i++)
	  {
	       assert(vectorData.m_channelData[i]);

	       m_channelData[i] = new ChannelData(*vectorData.m_channelData[i]);
	  }
     }

     return *this;
}

#ifdef TEST_VectorData

int
main(int argc, char **argv)
{
     char *lines[] = 
     {
	  { ".chmap Data    = {1..8}"                 },
	  { ".chmap Address = {9..16}"                },
	  { ".chmap IO      = {17}"                   },
	  { ".pattern VectorDataTest Data Address IO" },
	  { (char *)0 },
     };
     char *line1 = "DxAF Dx5     1";
     char *line2 = "-    -       T";
    

     SourceFile    sf;
     unsigned int line;

     for (line = 0; lines[line]; line++)
     {
	  sf.AddSourceLine(lines[line], line+1);
     }

     MsgList        ml;
     ChannelMapList cml;

     ChannelMap data(&sf, &ml);
     cml.AddChannelMap(data);

     sf.NextSourceLine();
     ChannelMap address(&sf, &ml);
     cml.AddChannelMap(address);

     sf.NextSourceLine();
     ChannelMap io(&sf, &ml);
     cml.AddChannelMap(io);

     sf.NextSourceLine();
     PatternLabel vectorDataTest(&sf, &ml, &cml);

     VectorData  *vd1, *vd2;
     const ChannelData *cd;

     char *s;

     s = line1;
     vd1 = new VectorData(&s, &ml, &vectorDataTest, (const VectorData *)0);

     if (ml.NumMsgs() != 0)                return 1;
     if (vd1->NumChannelMaps() != 3)       return 1;
     cd = vd1->GetAtChannelData(2);
     if (!cd)                              return 1;
     if (cd->NumPins() != io.NumPins())    return 1;
     if (cd->GetAtChannelValue(0) != CV_1) return 1;

     s = line2;
     vd2 = new VectorData(&s, &ml, &vectorDataTest, vd1);
    
     if (ml.NumMsgs() != 0)                return 1;
     if (vd2->NumChannelMaps() != 3)       return 1;
     cd = vd2->GetAtChannelData(2);
     if (!cd)                              return 1;
     if (cd->NumPins() != io.NumPins())    return 1;
     if (cd->GetAtChannelValue(0) != CV_T) return 1;

     char *fileName  = "VectorData.dat";
     char *asciiFile = "VectorData.txt";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     vd1->WriteBinary(&bout);

     bout.close();
     delete vd1;

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     vd1 = new VectorData(&bin, &ml);
     bin.close();

     if (vd1->NumChannelMaps() != 3)       return 1;
     cd = vd1->GetAtChannelData(2);
     if (!cd)                              return 1;
     if (cd->NumPins() != io.NumPins())    return 1;
     if (cd->GetAtChannelValue(0) != CV_1) return 1;
   
     ofstream aout(asciiFile, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << asciiFile << "' could not be opened\n";
	  return 1;
     }

     vd1->WriteASCII(&aout);
     aout.write("\r\n", 2);

     vd2->WriteASCII(&aout);
     aout.write("\r\n", 2);

     aout.close();

     delete vd1;

     vd1 = new VectorData(*vd2);

     if (*vd1 != *vd2) return 1;

     delete vd1;
     delete vd2;

     return 0;
}

#endif
