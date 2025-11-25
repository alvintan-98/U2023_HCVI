#include "ScanVector.h"
#include <assert.h>

// copy;
ScanVector::ScanVector(const ScanVector  &sv)
     : ChannelData(sv)
{
     Init();

#ifdef DEBUG
     unsigned int n = NumPins();
     unsigned int i = 0;

     while(i < n)
     {
	  ChannelValue cv;
	  cv = GetAtChannelValue(i);
	  if (cv == CV_W || cv == CV_S)
	  {
	       assert(0);
	  }
	  i++;
     }
#endif

}

// parse;
ScanVector::ScanVector(char              **line,
		       MsgList            *ml,
		       unsigned int       numPins,
		       const SourceFile   *sf,
		       const SourceLine   *sl)
     : ChannelData(line, ml, (const unsigned char *)0, numPins, sf, sl, 1)
{
     Init();
}

// load from binary file;
ScanVector::ScanVector(istream         *in,
		       MsgList         *ml,
		       unsigned int    numPins)
     : ChannelData(in, ml, numPins)
{
     Init();
     const ChannelValueList* channelValueList = ChannelData::GetChannelValueList();

     unsigned int n = NumPins();
     unsigned int i = 0;

     while(i < n)
     {
	  ChannelValue cv;
	  cv = GetAtChannelValue(i);
	  if (cv == CV_W || cv == CV_S)
	  {
	       NewErrorMsg(msg, "channel value - ");
	       AddMsgType(msg);
	       msg += "invalid channel value '";
	       msg += channelValueList[cv].channelString;
	       msg += "' scan values can not be 'W' or 'S'";
	       msg += " bad file data";

	       ml->AddMsg(msg);
	       return;
	  }
	  i++;
     }
}


#ifdef TEST_ScanVector

int
main(int argc, char **argv)
{
     char *line1 = "LLLLLHLH";
     char *line2 = "--------";
     char *line3 = "TTTTTTTT";
     char *line4 = "-1HL0VMT";

     unsigned int numPins = 8;

    
     char *fileName  = "ScanVector.dat";
     char *asciiFile = "ScanVector.txt";

     MsgList ml;

     char *s;

     ofstream aout(asciiFile, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << asciiFile << "' could not be opened\n";
	  return 1;
     }


     ScanVector  *c1;
     ScanVector  *c2;

     s = line1;

     c1 = new ScanVector(&s, &ml, numPins);

     if (ml.NumMsgs()           != 0)             return 1;
     if (c1->GetAtChannelValue(0) != CV_L)          return 1;
     if (c1->GetAtChannelValue(1) != CV_L)          return 1;
     if (c1->GetAtChannelValue(2) != CV_L)          return 1;
     if (c1->GetAtChannelValue(3) != CV_L)          return 1;
     if (c1->GetAtChannelValue(4) != CV_L)          return 1;
     if (c1->GetAtChannelValue(5) != CV_H)          return 1;
     if (c1->GetAtChannelValue(6) != CV_L)          return 1;
     if (c1->GetAtChannelValue(7) != CV_H)          return 1;
     if (c1->GetAtChannelValue(8) != CV_BADCHANNEL) return 1;
     if (c1->NumPins()          != numPins)       return 1;

     c1->WriteASCII(&aout);
     aout.write("\r\n", 2);

     s = line2;

     c2 = new ScanVector(&s, &ml, numPins);

     if (ml.NumMsgs()           != 0)             return 1;
     if (c2->GetAtChannelValue(0) != CV_REP)      return 1;
     if (c2->GetAtChannelValue(1) != CV_REP)      return 1;
     if (c2->GetAtChannelValue(2) != CV_REP)      return 1;
     if (c2->GetAtChannelValue(3) != CV_REP)      return 1;
     if (c2->GetAtChannelValue(4) != CV_REP)      return 1;
     if (c2->GetAtChannelValue(5) != CV_REP)      return 1;
     if (c2->GetAtChannelValue(6) != CV_REP)      return 1;
     if (c2->GetAtChannelValue(7) != CV_REP)      return 1;
     if (c2->GetAtChannelValue(8) != CV_BADCHANNEL) return 1;
     if (c2->NumPins()          != numPins)       return 1;

     c2->WriteASCII(&aout);
     aout.write("\r\n", 2);
     delete c2;

     s = line3;

     c2 = new ScanVector(&s, &ml, numPins);

     if (ml.NumMsgs()           != 0)             return 1;
     if (c2->GetAtChannelValue(0) != CV_T)        return 1;
     if (c2->GetAtChannelValue(1) != CV_T)        return 1;
     if (c2->GetAtChannelValue(2) != CV_T)        return 1;
     if (c2->GetAtChannelValue(3) != CV_T)        return 1;
     if (c2->GetAtChannelValue(4) != CV_T)        return 1;
     if (c2->GetAtChannelValue(5) != CV_T)        return 1;
     if (c2->GetAtChannelValue(6) != CV_T)        return 1;
     if (c2->GetAtChannelValue(7) != CV_T)        return 1;
     if (c2->GetAtChannelValue(8) != CV_BADCHANNEL) return 1;
     if (c2->NumPins()          != numPins)       return 1;

     c2->WriteASCII(&aout);
     aout.write("\r\n", 2);
     delete c2;

     s = line4;

     c2 = new ScanVector(&s, &ml, numPins);

     if (ml.NumMsgs()           != 0)             return 1;
     if (c2->GetAtChannelValue(0) != CV_REP)      return 1;
     if (c2->GetAtChannelValue(1) != CV_1)        return 1;
     if (c2->GetAtChannelValue(2) != CV_H)        return 1;
     if (c2->GetAtChannelValue(3) != CV_L)        return 1;
     if (c2->GetAtChannelValue(4) != CV_0)        return 1;
     if (c2->GetAtChannelValue(5) != CV_V)        return 1;
     if (c2->GetAtChannelValue(6) != CV_M)        return 1;
     if (c2->GetAtChannelValue(7) != CV_T)        return 1;
     if (c2->GetAtChannelValue(8) != CV_BADCHANNEL) return 1;
     if (c2->NumPins()          != numPins)       return 1;

     c2->WriteASCII(&aout);
     aout.write("\r\n", 2);
     delete c2;

     aout.close();

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     c1->WriteBinary(&bout);
     bout.close();

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     c2 = new ScanVector(&bin, &ml);
     bin.close();

     if (*c1 != *c2)                              return 1;
     if (c2->GetAtChannelValue(0) != CV_L)          return 1;
     if (c2->GetAtChannelValue(1) != CV_L)          return 1;
     if (c2->GetAtChannelValue(2) != CV_L)          return 1;
     if (c2->GetAtChannelValue(3) != CV_L)          return 1;
     if (c2->GetAtChannelValue(4) != CV_L)          return 1;
     if (c2->GetAtChannelValue(5) != CV_H)          return 1;
     if (c2->GetAtChannelValue(6) != CV_L)          return 1;
     if (c2->GetAtChannelValue(7) != CV_H)          return 1;
     if (c2->GetAtChannelValue(8) != CV_BADCHANNEL) return 1;
     if (c2->NumPins()          != numPins)       return 1;

     delete c2;

     c2 = new ScanVector(*c1);

     if (*c1 != *c2)                              return 1;
     if (c2->GetAtChannelValue(0) != CV_L)          return 1;
     if (c2->GetAtChannelValue(1) != CV_L)          return 1;
     if (c2->GetAtChannelValue(2) != CV_L)          return 1;
     if (c2->GetAtChannelValue(3) != CV_L)          return 1;
     if (c2->GetAtChannelValue(4) != CV_L)          return 1;
     if (c2->GetAtChannelValue(5) != CV_H)          return 1;
     if (c2->GetAtChannelValue(6) != CV_L)          return 1;
     if (c2->GetAtChannelValue(7) != CV_H)          return 1;
     if (c2->GetAtChannelValue(8) != CV_BADCHANNEL) return 1;
     if (c2->NumPins()          != numPins)       return 1;

     delete c2;

     c2 = new ScanVector(0x5, CHANNELSTATE_DRIVE, numPins);
			 
     if (*c1 == *c2)                              return 1;
     if (c2->GetAtChannelValue(0) != CV_0)          return 1;
     if (c2->GetAtChannelValue(1) != CV_0)          return 1;
     if (c2->GetAtChannelValue(2) != CV_0)          return 1;
     if (c2->GetAtChannelValue(3) != CV_0)          return 1;
     if (c2->GetAtChannelValue(4) != CV_0)          return 1;
     if (c2->GetAtChannelValue(5) != CV_1)          return 1;
     if (c2->GetAtChannelValue(6) != CV_0)          return 1;
     if (c2->GetAtChannelValue(7) != CV_1)          return 1;
     if (c2->GetAtChannelValue(8) != CV_BADCHANNEL) return 1;
     if (c2->NumPins()          != numPins)       return 1;

     delete c2;

     c2 = new ScanVector(CV_M, numPins);
     if (c2->GetAtChannelValue(0) != CV_M)          return 1;
     if (c2->GetAtChannelValue(1) != CV_M)          return 1;
     if (c2->GetAtChannelValue(2) != CV_M)          return 1;
     if (c2->GetAtChannelValue(3) != CV_M)          return 1;
     if (c2->GetAtChannelValue(4) != CV_M)          return 1;
     if (c2->GetAtChannelValue(5) != CV_M)          return 1;
     if (c2->GetAtChannelValue(6) != CV_M)          return 1;
     if (c2->GetAtChannelValue(7) != CV_M)          return 1;
     if (c2->GetAtChannelValue(8) != CV_BADCHANNEL) return 1;
     if (c2->NumPins()          != numPins)       return 1;

     delete c2;

     c2 = new ScanVector(c1->GetChannelData(), c1->NumPins());
     if (*c1 != *c2)                              return 1;
     if (c2->GetAtChannelValue(0) != CV_L)          return 1;
     if (c2->GetAtChannelValue(1) != CV_L)          return 1;
     if (c2->GetAtChannelValue(2) != CV_L)          return 1;
     if (c2->GetAtChannelValue(3) != CV_L)          return 1;
     if (c2->GetAtChannelValue(4) != CV_L)          return 1;
     if (c2->GetAtChannelValue(5) != CV_H)          return 1;
     if (c2->GetAtChannelValue(6) != CV_L)          return 1;
     if (c2->GetAtChannelValue(7) != CV_H)          return 1;
     if (c2->GetAtChannelValue(8) != CV_BADCHANNEL) return 1;
     if (c2->NumPins()          != numPins)       return 1;

     delete c2;
     delete c1;

     return 0;
} 
#endif
