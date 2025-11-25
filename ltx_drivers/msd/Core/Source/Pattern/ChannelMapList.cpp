#include "ChannelMapList.h"
#include "DDTypes.h"
#include <assert.h>

#include <string>

ChannelMapList *eva_groupList;
ChannelMapList *new_eva_groupList;


void ChannelMapList::Init()
{ 
     m_channelMapList = (ChannelMap *)0; 
     m_numPins = 0;
}

ChannelMapList::ChannelMapList(const ChannelMapList &cml)
{
     Init();

     *this = cml;
}

#define Abort ml->AddMsg(msg); *line = s; return;


void ChannelMapList::EvaParsePin (FILE *evaFile)
{
	char s[1024], name[256], pin[1024];

	//read opening "{"
	fscanf( evaFile, "%1023s", s );
	//read "Name"
	fscanf( evaFile, "%1023s", s );
	//read =
	fscanf( evaFile, "%1023s", s );
	//read name
	fscanf( evaFile, "%255s", name );
	//cut the ";"
	name[strlen(name)-1]='\0';

	while ( !feof( evaFile ) ) {
		fscanf( evaFile, "%1023s", s );
		//find channel information
		if ( strcmp (s, "TesterCh[1]") == 0) {
			//read =
			fscanf( evaFile, "%1023s", s );
			//read pin info
			fscanf( evaFile, "%255s", pin );
            if (DDType::GetDDType() == STEPTECH_DD1) {
    			if (strstr(pin, "DDP") != NULL) {
    				//DDP pin
    				Pin pn(atoi(&pin[3]));
    				PinList pl;
    				pl.AddPin(pn);
    				ChannelMap *chmap = new ChannelMap(name, pl, false);
    				AddChannelMap(chmap);
    				break;
    			} else if (strstr(pin, "CXHVDP") != NULL) {
    				//HVDP pin
    				Pin pn(atoi(&pin[6]));
    				PinList pl;
    				pl.AddPin(pn);
    				ChannelMap *chmap = new ChannelMap(name, pl, false);
    				AddChannelMap(chmap);
    				break;
    			} else {
    				// not a DDP pin
    				break;
    			}
            }
            else if (DDType::GetDDType() == LTXFX_DD1) {
                if (isdigit(*pin)) {
                    //FX digital pin
                    Pin pn(atoi(pin));
                    PinList pl;
                    pl.AddPin(pn);
                    ChannelMap *chmap = new ChannelMap(name, pl, false);
                    AddChannelMap(chmap);
                    break;
                }
                else {
                    // not FX digital pin
                    break;
                }
            }
            else {
                break;
            }
		}
	}

	//read two closing "}"
	while ( !feof( evaFile ) ) {
		fscanf( evaFile, "%1023s", s );
		if ( strcmp (s, "}") == 0) break;
	}
	while ( !feof( evaFile ) ) {
		fscanf( evaFile, "%1023s", s );
		if ( strcmp (s, "}") == 0) break;
	}
}

void ChannelMapList::EvaParseWidePin (FILE *evaFile)
{
	char s[1024], name[256], pin[1024];
	PinList pl;
	PinList * plist;
	ChannelMap *chmap = NULL;

	//read opening "{"
	fscanf( evaFile, "%1023s", s );
	//read "Name"
	fscanf( evaFile, "%1023s", s );
	//read =
	fscanf( evaFile, "%1023s", s );
	//read name
	fscanf( evaFile, "%255s", name );
	//cut the ";"
	name[strlen(name)-1]='\0';
	
	while ( !feof( evaFile ) ) {
		fscanf( evaFile, "%1023s", s );
		//find channel information
		if ( strstr (s, "TesterCh") != NULL) {
			//read =
			fscanf( evaFile, "%1023s", s );
			//read pin info
			fscanf( evaFile, "%1023s", pin );
			if (DDType::GetDDType() == STEPTECH_DD1 && strstr(pin, "DDP") != NULL) {
				//DDP pin
				Pin pn(atoi(&pin[3]));
				pl.AddPin(pn);
				if (!chmap) {
					chmap = new ChannelMap(name, pl, false);
				} else {
					plist = (PinList *)chmap->GetPinList();
					plist->AddPin(pn);
				}
			} else if (DDType::GetDDType() == STEPTECH_DD1 && strstr(pin, "CXHVDP") != NULL) {
				//HVDP pin
				Pin pn(atoi(&pin[6]));
				pl.AddPin(pn);
				if (!chmap) {
					chmap = new ChannelMap(name, pl, false);
				} else {
					plist = (PinList *)chmap->GetPinList();
					plist->AddPin(pn);
				}
            }
            else if (DDType::GetDDType() == LTXFX_DD1) {
                if (isdigit(*pin)) {
                    //FX digital pin
                    Pin pn(atoi(pin));
                    pl.AddPin(pn);
                    if (!chmap) {
                        chmap = new ChannelMap(name, pl, false);
                    } else {
                        plist = (PinList *)chmap->GetPinList();
                        plist->AddPin(pn);
                    }
                }
            }
			else {
				// not a DDP pin
				continue;;
			}
		}
		if ( strcmp (s, "}") == 0) break;
	}

	if (chmap) AddChannelMap(chmap);
	//read closing "}"
	while ( !feof( evaFile ) ) {
		fscanf( evaFile, "%1023s", s );
		if ( strcmp (s, "}") == 0) break;
	}
}
// eva_groupList is used as a list to store pin group definitions
// where channelMap represents group name and Pin represents another group or pin 
// collection (name only) which is different from the real Pin usage. 
/*
	Pin A, B;
	A = {a1, a2, a3, a4}
	B = {b1, b2, b3, b4}
	A.Name = A
	B.Name = B
	ChannelMap X = {A, B}
	ChannelMap Y = {A, B, C}
	ChannelMap Z = {Y, A}

	eva_groupList = {X, Y, Z}
*/
void ChannelMapList::EvaReadPinGroup (FILE *evaFile)
{
	char s[1024], name[256], pin[1024];
	char seps[]   = "\";+";
	char * token;
	ChannelMap *chmap = NULL;
	PinList pl;

	//read name
	fscanf( evaFile, "%255s", name );
    char* l;
	while ( !feof( evaFile ) ) {
		fscanf( evaFile, "%1023s", s );
		//read until String
		if ( strcmp (s, "String") == 0) {
			//read =
			fscanf( evaFile, "%1023s", s );
			//read pins
			fscanf( evaFile, "%1023s", pin );
			//split by ", + and ; tokens

			token = strtok_r( pin, seps, &l );
			while( token != NULL ) {
				// While there are tokens (pin names) in "string" 
				Pin pn(1); //dummy pin
				pn.Name(token); //pin name (or group name) get recorded
				pl.AddPin(pn);
				// Get next token: 
				token = strtok_r( NULL, seps, &l );
			}

			chmap = new ChannelMap(name, pl, false);
			eva_groupList->AddChannelMap(chmap);
			break;
		}
	}
}

int ChannelMapList::ResolveEvaPinGroupList()
{
	unsigned int i, j, k, r_val;;
	ChannelMap *chmap = NULL;
	ChannelMap *nchmap = NULL;
	const ChannelMap *grmap = NULL;
	const PinList *pl;
	const Pin * pn;

	r_val = 0;
	new_eva_groupList = new ChannelMapList();

	for (i=0; i < eva_groupList->NumChannelMaps(); i++) {
		PinList npl;
		grmap = eva_groupList->GetAtChannelMap(i);
		pl = grmap->GetPinList();
		for (j=0; j < pl->NumPins(); j++) {
			chmap = (ChannelMap *)FindChannelMap(pl->GetAtPin(j)->Name());
			if ( chmap != NULL) {
				Pin npn(1);
				npn.Name(pl->GetAtPin(j)->Name());
				npl.AddPin(npn);
			} else {
				chmap = (ChannelMap *)eva_groupList->FindChannelMap(pl->GetAtPin(j)->Name());
				if (chmap == NULL) {
					//cout << "WARNING! Unknown pin (group) " << pl->GetAtPin(j)->Name() << "\n"; 
					break; //error
				}
				for (k=0; k < chmap->NumPins(); k++) {
					pn = chmap->GetAtPin(k);
					Pin npn(1);
					npn.Name(pn->Name());
					npl.AddPin(npn);
				}
				r_val = 1;
			}
		}

		if (npl.NumPins() > 0) {
			nchmap = new ChannelMap(grmap->Name(), npl, false);
			new_eva_groupList->AddChannelMap(nchmap);
		}
	}
	
	delete eva_groupList;
	eva_groupList = new_eva_groupList;

	return r_val;
}

void ChannelMapList::EvaParsePinGroup (bool w)
{
	ChannelMap *chmap = NULL, *nchmap = NULL;
	const ChannelMap *grmap = NULL;
	const Pin *pn = NULL;
	unsigned int i,j,st, k;

	for (i=0; i < eva_groupList->NumChannelMaps(); i++) {
		PinList pl;
		grmap = eva_groupList->GetAtChannelMap(i);
		if (w) {
			chmap = (ChannelMap *)FindChannelMap(grmap->GetAtPin(0)->Name());
			st = chmap->NumPins();
			for (k=0; k < st; k++) {
				for (j=0; j < grmap->NumPins(); j++) {
					pn = grmap->GetAtPin(j);
					chmap = (ChannelMap *)FindChannelMap(pn->Name());
					pl.AddPin(chmap->GetAtPin(k)->Value());
				}
			}
		} else {
			for (j=0; j < grmap->NumPins(); j++) {
				pn = grmap->GetAtPin(j);
				chmap = (ChannelMap *)FindChannelMap(pn->Name());
				pl.AddPin(chmap->GetAtPin(0)->Value());
			}
		}

		if (pl.NumPins() > 0 ) {
			nchmap = new ChannelMap(grmap->Name(), pl, false);
			AddChannelMap(nchmap);
			//nchmap->WriteASCII(&cout);
		}
	}
}

ChannelMapList::ChannelMapList(FILE *evaFile, bool w)
{
	Init();

	char aBoard[256] = "";
	char tBoard[256];
	char fBoard[256];

	char tmpName[]   = "EvaTmpFle666";

	char refPath[256];
	char refName[256];
	char refFull[512];

	char seps[]   = "\";";
	char * token;
	char s[1024];
	int ch;
    char* l;

	FILE *tmpFile;
	FILE *refFile;

	tmpFile = fopen(tmpName, "w+");

	if( tmpFile == NULL ) {
         perror( "Could not open new temporary file\n" );
		 return;
	}
	while ( (ch = fgetc(evaFile)) != EOF) {
		fputc(ch, tmpFile);
	}

	rewind (evaFile);
	while ( !feof( evaFile ) ) {
		fscanf( evaFile, "%1023s", s );
		if (strcmp (s, "ExternalRef") == 0) {
			//read opening '{'
			fscanf( evaFile, "%1023s", s );
			//read "Path"
			fscanf( evaFile, "%1023s", s );
			//read =
			fscanf( evaFile, "%1023s", s );
			//read path
			fscanf( evaFile, "%1023s", s );

			//cut the ; and "
			token = strtok_r( s, seps, &l );
			sprintf(refPath, "%s", token);

			while( token != NULL ) {
				token = strtok_r( NULL, seps, &l );
			}

			//read "File"
			fscanf( evaFile, "%1023s", s );
			//read =
			fscanf( evaFile, "%1023s", s );
			//read file
			fscanf( evaFile, "%1023s", s );

			//cut the ; and "
			token = strtok_r( s, seps, &l );
			sprintf(refName, "%s",token);

			while( token != NULL ) {
				token = strtok_r( NULL, seps, &l );
			}

			sprintf(refFull, "%s/%s",refPath, refName);
			refFile = fopen(refFull,"r");
			if( refFile != NULL ) {
				while ( (ch = fgetc(refFile)) != EOF)
					fputc(ch, tmpFile);
				fclose (refFile);
			}
		}
	}

	fflush(tmpFile);
	rewind(tmpFile);

	//read the active adapter board information
	while ( !feof( tmpFile ) ) {
		fscanf( tmpFile, "%1023s", s );
		if (strcmp (s, "AdapterBoard") == 0) {
			fscanf( tmpFile, "%1023s", s );
			if (strcmp (s, "=") != 0) continue;
			fscanf( tmpFile, "%255s", aBoard );
			break;
		}
	}

	rewind(tmpFile);
	//find the active adapter board implementation
	while ( !feof( tmpFile ) ) {
		fscanf( tmpFile, "%1023s", s );
		if (strcmp (s, "AdapterBoard") == 0) {
			fscanf( tmpFile, "%255s", tBoard );
			snprintf(fBoard, 256, "%s;",tBoard);
			if (strcmp (fBoard, aBoard) == 0) { //board found
				break;
			}
		}
	}


	//read board opening '{'
	fscanf( tmpFile, "%1023s", s );
	//read pins until board closing '}'
	while ( !feof( tmpFile ) ) {
		fscanf( tmpFile, "%1023s", s );
		if (strcmp (s, "Pin") == 0) {
			if (w)
				EvaParseWidePin(tmpFile);
			else
				EvaParsePin(tmpFile);
		}

		if (strcmp (s, "}") == 0) break;
	}

	//parse pin groups

	//pin groups might be defined anywhere in the file
	rewind (tmpFile);
	eva_groupList = new ChannelMapList();
	//first, read pin group definitions
	while ( !feof( tmpFile ) ) {
		fscanf( tmpFile, "%1023s", s );
		if (strcmp (s, "PinGroup") == 0) {
			EvaReadPinGroup(tmpFile);
		}
	}

	while (ResolveEvaPinGroupList() > 0) {
	//
	}

	EvaParsePinGroup(w);
	delete eva_groupList;
	fclose(tmpFile);
	remove(tmpName);
}


// parse;
// [[ \t]*<channel map name> | <pin list>]*
ChannelMapList::ChannelMapList(char                **line,
                               MsgList              *ml,
                               const ChannelMapList *cml, 
                               const SourceFile     *sf,
                               const SourceLine     *sl)
{
     Init();

     assert(line && *line);
     assert(ml);
     assert(cml);

     char *s = *line;
     while(*s && isspace(*s)) s++;
     while(*s && isalnum(*s))
     {
	  if (isdigit(*s))
	  {
	       PinList       pl(&s, ml, sf, sl, 1);
	       ChannelMap chmap("", pl, false);
	       AddChannelMap(chmap);
	  }
	  else
	  {
	       // channel map;
	       unsigned int n = ml->NumMsgs();
	       Label l(&s, ml, sf, sl);
	       if (n != ml->NumMsgs())
	       {
		    NewErrorMsg(msg, "channel map list - ");
		    AddFileInfo(msg, sf, sl);
		    msg += "illegal channel map name";
		    Abort;
	       }

	       const ChannelMap *chmap = cml->FindChannelMap(l.Name());
	       if (!chmap)
	       {
		    NewErrorMsg(msg, "channel map list - ");
		    AddFileInfo(msg, sf, sl);
		    msg += "undefined channel map name '";
		    msg += l.Name();
		    msg += "' - the channel map name must be defined prior to use";
		    Abort;
	       }
	       else
	       {
		    AddChannelMap(*chmap);
	       }
	  }
	  while(*s && isspace(*s)) s++;
	  if (*s == ',')
	  {
	       s++;
	       while(*s && isspace(*s)) s++;
	  }
     }

     if (NumChannelMaps() == 0)
     {
	  NewErrorMsg(msg, "channel map list - ");
	  AddFileInfo(msg, sf, sl);
	  msg += "expected channel map name or pin list";
	  Abort;
     }

     *line = s;
}

    

ChannelMapList::ChannelMapList(istream *in,
                               MsgList *ml)
{
     Init();

     assert(in);
     assert(ml);

     uint32_t n   = 0;
     ChannelMap *chmap = (ChannelMap *)0;
     try
     {
	  if (!BinaryFile::Read32BitLong(in, &n))
	  {
	       n = 0;
	       NewErrorMsg(msg, "channel map list - ");
	       AddMsgType(msg);
	       msg += "unable to read number of channel maps - setting to zero";
	       ml->AddMsg(msg);
	  }

	  while(n)
	  {
	       chmap = new ChannelMap(in, ml);
	       if (!ml->AddedMsgs())
	       {
		    AddChannelMap(chmap);
		    chmap = (ChannelMap *)0;
		    n--;
	       }
	       else
	       {
		    delete chmap;
		    return;
	       }
	  }
     }
     catch(...)
     {
	  if (chmap) delete chmap;
	  chmap = m_channelMapList;
	  while(chmap)
	  {
	       ChannelMap *nn = (ChannelMap *)chmap->Next();
	       delete chmap;
	       chmap = nn;
	  }
	  m_channelMapList = (ChannelMap *)0;
	  throw;
     }
}

ChannelMapList::~ChannelMapList()
{ 
     ChannelMap *chmap = m_channelMapList;
     while(chmap)
     {
	  ChannelMap *n=(ChannelMap *)chmap->Next();
	  delete chmap;
	  chmap = n;
     }
     m_channelMapList = (ChannelMap *)0;
     m_numPins        = 0;
     //free(m_evaObj); MSVC dies here ... ???
}



const ChannelMap  *
ChannelMapList::GetAtChannelMap(unsigned int index) const
{
     if (m_channelMapList) 
     {
	  return (const ChannelMap *) m_channelMapList->GetAt(index);
     }
     return (const ChannelMap *)0;
}

unsigned int      
ChannelMapList::NumChannelMaps(void) const
{ 
     if (m_channelMapList) 
     {
	  return m_channelMapList->Num();
     }
     return 0;
}

unsigned int      
ChannelMapList::NumPins        (void)               const
{
     return m_numPins;
}

const ChannelMap *
ChannelMapList::FindChannelMap(const char *name) const
{ 
     const ChannelMap *chmap = m_channelMapList;
     while(chmap && name && *name)
     {
	  if (_stricmp(chmap->Name(), name) == 0)
	       return chmap;
	  chmap = (const ChannelMap *)chmap->Next();
     }
     return (const ChannelMap *)0;
}

const ChannelMap  *
ChannelMapList::FirstChannelMap(void)               const
{
     return m_channelMapList;
}

const ChannelMap *
ChannelMapList::AddChannelMap(const ChannelMap &chmap)
{ 
     ChannelMap *nchmap = new ChannelMap(chmap);
     return AddChannelMap(nchmap);
}

const ChannelMap *
ChannelMapList::AddChannelMap(ChannelMap *chmap)
{ 
     if (m_channelMapList)
     {
	  m_channelMapList->Add((Dlink *)chmap);
     }
     else
     {
	  m_channelMapList = chmap;
     }
     m_numPins += chmap->NumPins();
     return (const ChannelMap *)chmap;
}

// comparision;
bool 
ChannelMapList::SameChannelMapList(const ChannelMapList &channelMapList) const
{
     const ChannelMap *c1;
     const ChannelMap *c2;

     c1 = m_channelMapList;
     c2 = channelMapList.m_channelMapList;

     while(c1 && c2 && *c1 == *c2)
     {
	  c1 = (const ChannelMap *)c1->Next();
	  c2 = (const ChannelMap *)c2->Next();
     }
     return (!c1 && !c2) ? 1 : 0;
}

bool 
ChannelMapList::operator==        (const ChannelMapList &channelMapList) const
{
     return (SameChannelMapList(channelMapList)) ? 1 : 0;
}

bool 
ChannelMapList::operator!=        (const ChannelMapList &channelMapList) const
{
     return (*this == channelMapList) ? 0 : 1;
}

const ChannelMapList &
ChannelMapList::operator=(const ChannelMapList &cml)
{
     ChannelMap *chmap = m_channelMapList;
     while(chmap)
     {
	  ChannelMap *n=(ChannelMap *)chmap->Next();
	  delete chmap;
	  chmap = n;
     }
     m_channelMapList = (ChannelMap *)0;
     chmap = cml.m_channelMapList;
     while(chmap)
     {
	  AddChannelMap(*chmap);
	  chmap = (ChannelMap *)chmap->Next();
     }
     return *this;
}

#ifdef TEST_ChannelMapList

int
main(int argc, char **argcv)
{
     char *line1 = ".chmap Line1 = {1..8}";
     char *line2 = ".chmap Line2 = {9}";

     MsgList ml;

     SourceFile sf;
     sf.AddSourceLine(line1, 1);
     sf.AddSourceLine(line2, 1);

     ChannelMap chmap1(&sf, &ml);
     sf.NextSourceLine();
     ChannelMap chmap2(&sf, &ml);

     ChannelMapList *cml = new ChannelMapList;

     cml->AddChannelMap(chmap1);
     cml->AddChannelMap(chmap2);


     if (cml->NumChannelMaps() != 2) return 1;
     if (cml->FindChannelMap("line1") == (const ChannelMap *)0) return 1;
     if (cml->FindChannelMap("line2") == (const ChannelMap *)0) return 1;

     char *fileName      = "ChannelMapList.dat";
     char *asciiFile     = "ChannelMapList.txt";

     ofstream bout(fileName, ios::out | ios::binary);
     if (!bout)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     cml->WriteBinary(&bout);
     bout.close();

     delete cml;

     ifstream bin(fileName, ios::in | ios::binary);
     if (!bin)
     {
	  cout << "File '" << fileName << "' could not be opened\n";
	  return 1;
     }

     cml = new ChannelMapList(&bin, &ml);
     bin.close();

     if (cml->NumChannelMaps() != 2) return 1;
     if (cml->FindChannelMap("line1") == (const ChannelMap *)0) return 1;
     if (cml->FindChannelMap("line2") == (const ChannelMap *)0) return 1;

     const ChannelMap *chmap = cml->FindChannelMap("line1");
     if (!chmap) return 1;
     if (chmap->NumPins() != 8) return 1;
     chmap = cml->FindChannelMap("line2");
     if (!chmap) return 1;
     if (chmap->NumPins() != 1) return 1;

     ofstream aout(asciiFile, ios::out | ios::binary);
     if (!aout)
     {
	  cout << "File '" << asciiFile << "' could not be opened\n";
	  return 1;
     }

     cml->WriteASCII(&aout);
     aout.close();

     char *line3 = "line1 16..17 line2, 18,19";
     ChannelMapList patList(&line3, &ml, cml);
     delete cml;

     if (patList.NumChannelMaps() != 5)     return 1;
     chmap = patList.GetAtChannelMap(1);
     if (!chmap)                            return 1;
     if (chmap->NumPins() != 2)             return 1;

     chmap = patList.GetAtChannelMap(3);
     if (!chmap)                            return 1;
     if (chmap->NumPins() != 1)             return 1;
     if ((chmap->FirstPin())->Value() != 18) return 1;
    
     chmap = patList.GetAtChannelMap(4);
     if (!chmap)                            return 1;
     if (chmap->NumPins() != 1)             return 1;
     if ((chmap->FirstPin())->Value() != 19) return 1;
    
     return 0;
}


#endif


