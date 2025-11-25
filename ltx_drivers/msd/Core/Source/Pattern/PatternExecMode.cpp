#include <assert.h>

#include <string>
#include <sstream>
#include "DDTypes.h"
#include "PatternExecMode.h"

const string PatternExecMode::DIRECTIVE_TOKEN = ".mode";

MsdPatternExecModeList PatternExecMode::m_execModeList[] = 
{
    { 
        MSD_PATTERN_EXEC_SVM, "svm", STEPTECH_DD1 | LTXFX_DD1
    },
    { 
        MSD_PATTERN_EXEC_DVM, "dvm", LTXFX_DD1
    },
    { 
        MSD_PATTERN_EXEC_LAST, "", 0
    }
};

PatternExecMode::PatternExecMode (const PatternExecMode &mode)
{
     *this = mode;
}

PatternExecMode::PatternExecMode (MsdPatternExecMode mode) : m_execMode(mode)
{

}

#define Abort ml->AddMsg(msg); return;

PatternExecMode::PatternExecMode (SourceFile *sf, MsgList *ml) : m_execMode(MSD_PATTERN_EXEC_SVM)
{
     assert(sf);
     assert(ml);

     const SourceLine *sl = sf->CurSourceLine(); 
     assert(sl);
     const char* line = sl->Line();
     std::istringstream ss(line);
     
     string directive;
     ss >> directive;
     for (size_t i = 0; i < directive.size(); i++)
         directive[i] = tolower(directive[i]);
     

     if (directive != DIRECTIVE_TOKEN) {
         NewErrorMsg(msg, DIRECTIVE_TOKEN.c_str());
         AddFileInfo(msg, sf, sl);
         if (!directive.empty()) {
             msg += " directive - expected '";
             msg += DIRECTIVE_TOKEN.c_str();
             msg += "' not '";
             msg += directive.c_str();
             msg += "'";
         }
         else {
             msg += "missing '";
             msg += DIRECTIVE_TOKEN.c_str();
             msg += "' directive";
         }
         Abort;
     }

     if (ss) {
         string modeOrig;
         ss >> modeOrig;
         string mode = modeOrig;

         size_t i;
         for (i = 0; i < modeOrig.size(); i++) 
             mode[i] = tolower(modeOrig[i]);

         
         i = 0;
         while (m_execModeList[i].execMode != MSD_PATTERN_EXEC_LAST) {
             if (m_execModeList[i].execModeString == mode && DDType::Allowed(m_execModeList[i].ddType))  {
                 m_execMode = m_execModeList[i].execMode;
                 return;
             }
             i++;
         }
         NewErrorMsg(msg, DIRECTIVE_TOKEN.c_str());
         AddFileInfo(msg, sf, sl);
         msg += " directive - invalid execution mode '";
         msg += modeOrig.c_str();
         msg += "'.";
         
         Abort;
     }
     else {
         NewErrorMsg(msg, DIRECTIVE_TOKEN.c_str());
         AddFileInfo(msg, sf, sl);
         msg += " directive - missing execution mode.";
         Abort;
     }
}

// create from binary file;
PatternExecMode::PatternExecMode(istream *in, MsgList *ml) : m_execMode(MSD_PATTERN_EXEC_SVM)
{
    assert(in);
    assert(ml);

    uint32_t tmp;
    if (BinaryFile::Read32BitLong(in, &tmp)) {
        m_execMode = MsdPatternExecMode(tmp);
    }
    else {
         NewErrorMsg(msg, DIRECTIVE_TOKEN.c_str());
         AddMsgType(msg);
         msg += " - unable to read pattern execution mode";
         ml->AddMsg(msg);
    }
}


bool    
PatternExecMode::IsDirective  (const char *line)
{
    if (!line || !*line) 
        return false;

    std::istringstream ss(line);
    string directive;

    ss >> directive;
    for (size_t i = 0; i < directive.size(); i++)
        directive[i] = tolower(directive[i]);

    return (directive == DIRECTIVE_TOKEN);
}

#ifdef TEST_ExecMode

/*
int
main(int argc, char **argv)
{
     const char *fileName  = "ChannelMapTest.dat";
     const char *asciiFile = "ChannelMapTest.txt";

     PinList pinList;

     unsigned int i;

     for(i=1; i < 10; i++)
     {
	  pinList.AddPin(i);
     }

     const char *name = "Pins1To9";

     ChannelMap *chmap = new ChannelMap(name, pinList);

     if (chmap->NumPins() != pinList.NumPins()) assert(0);

     const Pin *p1 = pinList.FirstPin();
     const Pin *p2 = chmap ->FirstPin();

     while(p1 && p2 && p1->Value() == p2->Value())
     {
	  p1 = (const Pin *)p1->Next();
	  p2 = (const Pin *)p2->Next();
     }
     if (p1 || p2) assert(0);


     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  assert(0);
     }

     chmap->WriteBinary(&bout);
     delete chmap;

     bout.close();

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  assert(0);
     }

     MsgList ml;
     chmap = new ChannelMap(&bin, &ml);

     bin.close();

     if (chmap->NumPins() != pinList.NumPins()) assert(0);

     p1 = pinList.FirstPin();
     p2 = chmap ->FirstPin();

     while(p1 && p2 && p1->Value() == p2->Value())
     {
	  p1 = (const Pin *)p1->Next();
	  p2 = (const Pin *)p2->Next();
     }
     if (p1 || p2) assert(0);

     if (strcmp(chmap->Name(), name) != 0) assert(0);

     ofstream aout(asciiFile, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << asciiFile << "' could not be opened\n";
	  assert(0);
     }

     chmap->WriteASCII(&aout);
     chmap->WriteASCII(&aout);

     aout.close();

     delete chmap;

     char *line = ".chmap foobar  =  { 1,2 ,5..3,}";

     SourceFile sf;

     sf.AddSourceLine(line, 1);

     chmap = new ChannelMap(&sf, &ml);

     if (chmap->NumPins()                != 5) assert(0);
     if (strcmp(chmap->Name(), "foobar") != 0) assert(0);
     if ((chmap->FirstPin())->Value()    != 1) assert(0);
     if (ml.NumMsgs()                    != 0) assert(0);

     delete chmap;

     line = ".chmap foobar_1={1..8,8..1}";
     sf.AddSourceLine(line, 2);
     sf.NextSourceLine();

     chmap = new ChannelMap(&sf, &ml);

     if (chmap->NumPins()                  != 16) assert(0);
     if (strcmp(chmap->Name(), "foobar_1") != 0) assert(0);
     if ((chmap->FirstPin())->Value()      != 1) assert(0);
     if (ml.NumMsgs()                      != 8) assert(0);

     const Pin *p = chmap->GetAtPin(9);
     if (!p)       assert(0);
     if (*p !=  7) assert(0);

     delete chmap;

     return 0;
}
*/
#endif

