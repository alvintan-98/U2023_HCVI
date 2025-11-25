#include "Pattern.h"
#include <assert.h>
#include <string>
#include <ctype.h>

const char DEFAULT_PATTERN_OBJ_EXT[] = ".do";

Pattern::Pattern()
{
    Init();
}

// copy;

Pattern::Pattern(const Pattern         &pattern) : Dlink()
{
    Init();
    *this = pattern;
}

// create;

Pattern::Pattern(const PTDI            &ptdi,
		 const ChannelMapList  &channelMapList,
		 const VectorLabelList &vectorLabelList,
		 const TimingSetList   &timingSetList,
		 const WaveTypeList    &waveTypeList,
		 const WaveFormList    &waveFormList,
         const PatternExecMode &execMode,
		 const PatternLabel    &patternLabel,
		 const VectorBlock     &vectorBlock,
		 const ScanPatternList &scanPatternList)
{
    Init();
	
    try
    {
	m_ptdiList        = new PTDIList;
	m_ptdi            = (PTDI *)m_ptdiList->AddPTDI(ptdi);

	// needed by lower level objects now that we truely 
	// support multiple DD hardware platforms
	// make sure your tools such as DDld check the non-global
	// values so that you don't mix and match DDTypes
	// or file versions

	DDType::SetBinaryFileVersion(FileVersion());
	DDType::SetDDType(m_ptdi->GetDDType());

	m_channelMapList  = new ChannelMapList (channelMapList);
	m_vectorLabelList = new VectorLabelList(vectorLabelList);
	m_timingSetList   = new TimingSetList  (timingSetList);
	m_waveTypeList    = new WaveTypeList   (waveTypeList);
	m_waveFormList    = new WaveFormList   (waveFormList);
    m_execMode        = new PatternExecMode(execMode);

	m_patternLabel    = new PatternLabel   (patternLabel);
	m_vectorBlock     = new VectorBlock    (vectorBlock);
	m_scanPatternList = new ScanPatternList(scanPatternList);
	m_lsmData = new LowSpeedModeData();
	
	UpdatePatternInfo();

	m_patternHeader.SetPTDI           (m_ptdi);
	m_patternHeader.SetPatternInfo    (m_patternInfo);
	m_patternHeader.SetChannelMapList (m_channelMapList);
	m_patternHeader.SetVectorLabelList(m_vectorLabelList);
	m_patternHeader.SetTimingSetList  (m_timingSetList);
	m_patternHeader.SetWaveTypeList   (m_waveTypeList);
	m_patternHeader.SetWaveFormList   (m_waveFormList);
    m_patternHeader.SetExecMode       (m_execMode);
	m_patternHeader.SetPatternLabel   (m_patternLabel);

    }
    catch(...)
    {
	Blank();
	throw;
    }
}

Pattern::Pattern(const PTDIList        &ptdiList,
		 const ChannelMapList  &channelMapList,
		 const VectorLabelList &vectorLabelList,
		 const TimingSetList   &timingSetList,
		 const WaveTypeList    &waveTypeList,
		 const WaveFormList    &waveFormList,
         const PatternExecMode &execMode,
		 const PatternLabel    &patternLabel,
		 const VectorBlock     &vectorBlock,
		 const ScanPatternList &scanPatternList)
{
    Init();
	
    try
    {
	m_ptdiList        = new PTDIList(ptdiList);
	m_ptdi            = (PTDI *)m_ptdiList->GetAtPTDI(0);
		
	if (!m_ptdi)
	{
	    // this is a saftey that should not happen;
	    PTDI ptdi;
	    m_ptdi = (PTDI *)m_ptdiList->AddPTDI(ptdi);
	}

	// needed by lower level objects now that we truely 
	// support multiple DD hardware platforms
	// make sure your tools such as DDld check the non-global
	// values so that you don't mix and match DDTypes
	// or file versions

	DDType::SetBinaryFileVersion(FileVersion());
	DDType::SetDDType(m_ptdi->GetDDType());
		
	m_channelMapList  = new ChannelMapList (channelMapList);
	m_vectorLabelList = new VectorLabelList(vectorLabelList);
	m_timingSetList   = new TimingSetList  (timingSetList);
	m_waveTypeList    = new WaveTypeList   (waveTypeList);
	m_waveFormList    = new WaveFormList   (waveFormList);
    m_execMode        = new PatternExecMode(execMode);
	m_patternLabel    = new PatternLabel   (patternLabel);
	m_vectorBlock     = new VectorBlock    (vectorBlock);
	m_scanPatternList = new ScanPatternList(scanPatternList);
	m_lsmData = new LowSpeedModeData();
	
	UpdatePatternInfo();

	m_patternHeader.SetPTDI           (m_ptdi);
	m_patternHeader.SetPatternInfo    (m_patternInfo);
	m_patternHeader.SetChannelMapList (m_channelMapList);
	m_patternHeader.SetVectorLabelList(m_vectorLabelList);
	m_patternHeader.SetTimingSetList  (m_timingSetList);
	m_patternHeader.SetWaveTypeList   (m_waveTypeList);
	m_patternHeader.SetWaveFormList   (m_waveFormList);
    m_patternHeader.SetExecMode       (m_execMode);
	m_patternHeader.SetPatternLabel   (m_patternLabel);

    }
    catch(...)
    {
	Blank();
	throw;
    }
}

// parse;

Pattern::Pattern(SourceFile *sf, const char *eva, bool w, MsgList *ml)
{
    bool evaPresent = false;

    Init();
	
    assert(sf);
    assert(ml);
	
    try
    {
	const SourceLine *sl;
		
	// parse the header;
	unsigned int header = 1;
		
	m_ptdiList        = new PTDIList;
	PTDI ptdi;
	m_ptdi            = (PTDI *)m_ptdiList->AddPTDI(ptdi);

	// needed by lower level objects now that we truely 
	// support multiple DD hardware platforms
	// make sure your tools such as DDld check the non-global
	// values so that you don't mix and match DDTypes
	// or file versions

	DDType::SetBinaryFileVersion(FileVersion());
	DDType::SetDDType(m_ptdi->GetDDType());

	m_patternInfo     = new PatternInfo;
	m_vectorLabelList = new VectorLabelList;
	m_timingSetList   = new TimingSetList;
	m_waveTypeList    = new WaveTypeList;
	m_waveFormList    = new WaveFormList;

    if (eva && strlen(eva) > 0) {
        FILE *evaFile = fopen(eva,"r");    
    
        if (evaFile ) {
            m_channelMapList  = new ChannelMapList (evaFile, w);
            evaPresent = true;
            fclose (evaFile);
        }
    }
    char* l;
    if ( !m_channelMapList )
        m_channelMapList  = new ChannelMapList;

    sl = sf->CurSourceLine();
    while(sl && header) {
        const char    *l_line = sl->Line();
        ml->ClearAddedCounters();

        //-e has the priority over .eva
        if (ChannelMap::IsEva(l_line)) 
        {
            if (evaPresent) {
                NewWarningMsg(msg, "Pin definitions already imported from .eva file. Ignoring duplicate directive.");
                AddFileInfo(msg, sf, sl);
                ml->AddMsg(msg);
            } 
            else {
        		//.eva is encountered
        		evaPresent = true;
                char seps[]   = " \t";
                char es[256], err[256];
                string eline;
    
        		eline = sl->Line();
        		strcpy(es, eline.c_str());
        		es[eline.size()] = '\0';
        
        		char * token = strtok_r( es, seps, &l );
        		token = strtok_r( NULL, seps, &l );
                if (token) {
                    FILE *evaFile = NULL;
    
            		if (strlen(token) > 0)
            		    evaFile = fopen(token,"r");
            				
            		if ( !evaFile ) {
            		    sprintf(err, "Can't open eva file: %s", token);
            		    NewErrorMsg(msg, err);
            		    AddFileInfo(msg, sf, sl);
            		    ml->AddMsg(msg);
            		    return;
            		} 
            		else {
						// save existing channel maps to preserve multiplex pin declarations
						ChannelMapList* savedChmaps = m_channelMapList;
						
            		    m_channelMapList  = new ChannelMapList (evaFile, false);

						const ChannelMap* chmap = savedChmaps->FirstChannelMap();
						ChannelMap* evaChmap = NULL;
						while (chmap) {
							if (chmap->IsMultiplex()) {
								evaChmap = (ChannelMap*) m_channelMapList->FindChannelMap(chmap->Name());
								if (evaChmap)
									evaChmap->SetMultiplex(true);
								else
									AddChannelMap(*chmap, ml, sf);								
							}
							else {
								NewWarningMsg(msg, "Pin definitions are imported from .eva file. Discarding previous \".chmap ");
								AddFileInfo(msg, sf, sl);
								msg += chmap->Name();
								msg += "\" definition.";
								ml->AddMsg(msg);
							}

							chmap = (const ChannelMap*) chmap->Next();
						}
						
            		    fclose (evaFile);
						delete savedChmaps;
            		}
                }
                else {
                    NewErrorMsg(msg, "Missing .eva file name");
                    AddFileInfo(msg, sf, sl);
                    ml->AddMsg(msg);
                    return;
                }
            }

	    } // end if IsEva

	    else if (ChannelMap::IsWEva(l_line)) 
	    {
            if (evaPresent) {
                NewWarningMsg(msg, "Pin definitions already imported from .eva file. Ignoring duplicate directive.");
                AddFileInfo(msg, sf, sl);
                ml->AddMsg(msg);
            }
            else {
        		//.weva is encountered
        		evaPresent = true;
                char seps[]   = " \t";
                char es[256], err[256];
                string eline;
        		eline = sl->Line();
        		strcpy(es, eline.c_str());
        		es[eline.size()] = '\0';
        
        		char * token = strtok_r( es, seps, &l );
        		token = strtok_r( NULL, seps, &l );
    
                if (token) {
                    FILE *evaFile = NULL;
    
            		if (strlen(token) > 0) {
            		    evaFile = fopen(token,"r");
            		}
            				
            		if ( !evaFile ) {
            		    sprintf(err, "Can't open eva file: %s", token);
            		    NewErrorMsg(msg, err);
            		    AddFileInfo(msg, sf, sl);
            		    ml->AddMsg(msg);
            		    return;
            		} 
            		else {
						// save existing channel maps to preserve multiplex pin declarations
						ChannelMapList* savedChmaps = m_channelMapList;
						
            		    m_channelMapList  = new ChannelMapList (evaFile, true);

						const ChannelMap* chmap = savedChmaps->FirstChannelMap();
						ChannelMap* evaChmap = NULL;
						while (chmap) {
							if (chmap->IsMultiplex()) {
								evaChmap = (ChannelMap*) m_channelMapList->FindChannelMap(chmap->Name());
								if (evaChmap)
									evaChmap->SetMultiplex(true);
								else
									AddChannelMap(*chmap, ml, sf);								
							}
							else {
								NewWarningMsg(msg, "Pin definitions are imported from .eva file. Discarding previous \".chmap ");
								AddFileInfo(msg, sf, sl);
								msg += chmap->Name();
								msg += "\" definition.";
								ml->AddMsg(msg);
							}
							chmap = (const ChannelMap*) chmap->Next();
						}
						
						fclose (evaFile);
						delete savedChmaps;
            		}
                }
                else {
                    NewErrorMsg(msg, "Missing .eva file name");
                    AddFileInfo(msg, sf, sl);
                    ml->AddMsg(msg);
                    return;
                }
            }
	    }
	    else if (ChannelMap::IsDirective(l_line)) 
	    {
            if (evaPresent) {
				// check for "dummy" channel maps marking pins as multiplex
                ChannelMap chmap(sf, ml);

				if (chmap.IsMultiplex()) {
					ChannelMap* evaChmap = (ChannelMap*) m_channelMapList->FindChannelMap(chmap.Name());
					if (evaChmap)
						evaChmap->SetMultiplex(true);
					else {
						NewWarningMsg(msg, "Can not find definition for pin or pin group \"");
						AddFileInfo(msg, sf, sl);
						msg += chmap.Name();
						msg += "\" in supplied .eva file. Ignoring .chmap directive.";
						ml->AddMsg(msg);
					}
				}
				else {
                NewWarningMsg(msg, "Pin definitions already imported from .eva file. Ignoring \".chmap\" directive.");
                AddFileInfo(msg, sf, sl);
                ml->AddMsg(msg);
				}
            }
            else {
                ChannelMap chmap(sf, ml);
                AddChannelMap(chmap, ml, sf);
            }
	    } 
	    else if (WaveType::IsDirective(l_line))
	    {
		string             line = sl->Line();
		unsigned int       x    = line.size();
		char               *s    = new char[x+1];
		strncpy(s, line.c_str(), x);
		s[x] = '\0';

		WaveType wt(&s, ml, m_channelMapList, sf, sl);

		if (ml->NumAddedMsgs(MSG_FATAL | MSG_ERROR) == 0)
		{
		    const WaveType *fwt = m_waveTypeList->FindWaveType(wt.Name());

		    if (!fwt)
		    {
			m_waveTypeList->AddWaveType(wt);
		    }
		    else
		    {
			if (*fwt == wt)
			{
			    NewWarningMsg(msg, 
					  "duplicate wave type definitions found - ignoring new directive");
			    AddMsgType(msg);
			    ml->AddMsg(msg);
			}
			else
			{
			    NewErrorMsg(msg,
					"different wave type definitions found for '");
			    AddMsgType(msg);
			    msg += wt.Name();
			    msg += "' - ignoring duplicate definition";
			    ml->AddMsg(msg);
			}
		    }
		}
	    }
	    else if (WaveForm::IsDirective(l_line))
	    {
		string             line = sl->Line();
		unsigned int       x    = line.size();
		char               *s    = new char[x+1];
		strncpy(s, line.c_str(), x);
		s[x] = '\0';

		WaveForm wf(&s, ml, m_waveTypeList, sf, sl);

		if (ml->NumAddedMsgs(MSG_FATAL | MSG_ERROR) == 0)
		{
		    const WaveForm *fwf = m_waveFormList->FindWaveForm(wf.Name());

		    if (!fwf)
		    {
			m_waveFormList->AddWaveForm(wf);
		    }
		    else
		    {
			if (*fwf == wf)
			{
			    NewWarningMsg(msg, 
					  "duplicate wave form definitions found - ignoring new directive");
			    AddMsgType(msg);
			    ml->AddMsg(msg);
			}
			else
			{
			    NewErrorMsg(msg,
					"different wave form definitions found for '");
			    AddMsgType(msg);
			    msg += wf.Name();
			    msg += "' - ignoring duplicate definition";
			    ml->AddMsg(msg);
			}
		    }
		}
	    }
	    else if (VectorLabel::IsDirective(l_line)) 
	    {
		bool cont = 0;
		string             line = sl->Line();
		unsigned int       x    = line.size();
		char               *s    = new char[x+1];
		strncpy(s, line.c_str(), x);
		s[x] = '\0';
				
		VectorLabel vl(&s, ml, 1, sf, sl, &cont);
		AddVectorLabel(vl, ml, sf);
				
		if (cont == 1 && ml->NumAddedMsgs(MSG_FATAL | MSG_ERROR) == 0)
		{
		    while (*s == ',' && ml->NumAddedMsgs(MSG_FATAL | MSG_ERROR) == 0)
		    {
			// find next label
			s++;
			while (*s && isspace(*s)) s++;
						
			if (*s)
			{
			    Label l(&s, ml, sf, sl);
							
			    if (ml->NumAddedMsgs(MSG_FATAL | MSG_ERROR) == 0)
			    {
				// create a new vector label of the same type as the first vector label
				// that we found in the list
				VectorLabel nvl(l.Name(), vl.Type(), vl.Offset());
				AddVectorLabel(nvl, ml, sf);
								
				// find the next ','
				while(*s && isspace(*s)) s++;
				if (*s && *s != ',') 
				{
				    NewErrorMsg(msg, (vl.IsWave()) ? ".wave directive - " : ".extern directive - ");
				    AddFileInfo(msg, sf, sl);
				    msg += "expected ',' not '";
				    msg += *s;
				    msg += "'";
				    ml->AddMsg(msg);
				    *s = '\0'; // stop processing
				}
			    }
			}
		    }
		}
	    }
	    else if (TimingSet::IsDirective(l_line))
	    {
		TimingSet tset(sf, ml, m_channelMapList);
		AddTimingSet(tset, ml, sf, sl);
	    }
        else if (PatternExecMode::IsDirective(l_line))
        {
            if (m_execMode) {
                NewErrorMsg(msg, PatternExecMode::DIRECTIVE_TOKEN.c_str());
                AddFileInfo(msg, sf, sl);
                msg += " directive - can not have more than one execution mode directive.";
                Blank();
                ml->AddMsg(msg);
                return;
            }

            m_execMode = new PatternExecMode(sf, ml);
        }
	    else if (PatternLabel::IsDirective(l_line))
	    {
		header = 0;
		m_patternLabel = new PatternLabel(sf, ml, m_channelMapList);
	    }
        else if (PatternHeader::IsDirective(l_line)) {
            const char *s = l_line;
            while (*s && isspace(*s)) s++;

            NewWarningMsg(msg, "unknown directive '");
            AddFileInfo(msg, sf, sl);
            msg += s;
            msg += "'. Skipping the line.";
            ml->AddMsg(msg);
        }
        else {
            NewWarningMsg(msg, "unknown syntax.");
            AddFileInfo(msg, sf, sl);
            msg += " Skipping the line.";
            ml->AddMsg(msg);
        }
	    sl = sf->NextSourceLine();
	}
		
	// check header - did we get pattern etc.;
	if (!m_patternLabel)
	{
	    NewErrorMsg(msg, "pattern - ");
	    AddFileInfo(msg, sf, sl);
	    msg += "missing pattern directive";
	    Blank();
	    ml->AddMsg(msg);
	    return;
	}
		
	if (!m_patternLabel->NumChannelMaps() ||
	    !m_patternLabel->NumPins())
	{
	    NewErrorMsg(msg, "pattern - ");
	    AddFileInfo(msg, sf, sl);
	    msg += "bad pattern directive - no channel maps defined";
	    Blank();
	    ml->AddMsg(msg);
	    return;
	}
		
	// if we do not have any timing set names;
	// add default;
	if (m_timingSetList->NumTimingSets() == 0)
	{
	    PinStateList psl;
	    TimingSet    ts("TSET1", psl);
	    m_timingSetList->AddTimingSet(ts);
			
	    if (DDType::Allowed(STEPTECH_DD1 || LTXFX_DD1))
	    {
				///Alex: add warning message in this case
				
		NewWarningMsg(msg, "pattern - ");
		AddFileInfo(msg, sf, sl);
		msg += "bad pattern directive - no timing sets defined, TSET1 added as default";
		ml->AddMsg(msg);
	    }
	}

    if (!m_execMode) {
        m_execMode = new PatternExecMode();
    }

	// load pattern header data

	m_patternHeader.SetPTDI           (m_ptdi);
	m_patternHeader.SetPatternInfo    (m_patternInfo);
	m_patternHeader.SetChannelMapList (m_channelMapList);
	m_patternHeader.SetVectorLabelList(m_vectorLabelList);
	m_patternHeader.SetTimingSetList  (m_timingSetList);
	m_patternHeader.SetWaveTypeList   (m_waveTypeList);
	m_patternHeader.SetWaveFormList   (m_waveFormList);
    m_patternHeader.SetExecMode       (m_execMode);
	m_patternHeader.SetPatternLabel   (m_patternLabel);

	Sect defSect;
	Sect curSect;

	unsigned int curOffset = 0;
		
	VectorBlock *vb = (VectorBlock *)0;
		
	sl = sf->CurSourceLine();
		
	while(sl)
	{
	    sl = m_patternLabel->ParsePatternContinue(sf, ml);
			
	    if (sl)
	    {
		if (ScanLabel::IsDirective(sl->Line()))
		{
		    curSect = defSect;

		    if (DDType::GetDDType() == MTEST_DUTIO_DD1)
		    {
			NewWarningMsg(msg, "pattern - ");
			AddFileInfo(msg, sf, sl);
			msg += "scan patterns are not supported by the target dynamic digital subsystem";
			ml->AddMsg(msg);
		    }
					
		    if (!m_scanPatternList)
		    {
			m_scanPatternList = 
			    new ScanPatternList(sf, 
						ml, 
						m_vectorLabelList,
						curOffset);
		    }
		    else
		    {
			m_scanPatternList->AddScanPattern(sf,
							  ml,
							  m_vectorLabelList,
							  curOffset);
		    }
		    sl = sf->CurSourceLine();
		}
		else if (Sect::IsDirective(sl->Line()))
		{
		    if (DDType::GetDDType() == MTEST_DUTIO_DD1)
		    {
			NewWarningMsg(msg, "pattern - ");
			AddFileInfo(msg, sf, sl);
			msg += "memory assignment is not supported by the target dynamic digital subsystem";
			ml->AddMsg(msg);
		    }
		    char *s = (char *)sl->Line();

		    Sect newSect(&s, ml, GetPatternHeader(), sf, sl);

		    if (m_ptdi->GetDDType() == LTXFX_DD1)
		    {
			VectorBlockType nType = newSect.GetSectType();

			// anything can be the first vector
			// KA and NOTSET (auto) can go with anything
			if (m_vectorBlock && 
			    (nType != VBT_NOTSET && nType != VBT_KA))
			{
			    const VectorBlock *vp = m_vectorBlock;

			    switch(nType)
			    {
			    case VBT_CPM:
			    case VBT_DPM:
			    {
				while(vp)
				{
				    VectorBlockType vType = vp->Type();
				    if (vType == VBT_CPMO ||
					vType == VBT_DPMO)
				    {
					NewWarningMsg(msg, "'");
					AddFileInfo(msg, sf, sl);
					msg += Sect::GetSectTypeName(nType);
					msg += "' block can not be mixed with '";
					msg += Sect::GetSectTypeName(vType);
					msg += "' blocks ";
					msg += "- setting block type to '";
					newSect.SetSectType((nType == VBT_DPM) 
							    ? VBT_DPMO : VBT_CPMO);
					msg += Sect::GetSectTypeName(newSect.GetSectType());
					msg += "'";
					ml->AddMsg(msg);

					break;
				    }
				    vp = (const VectorBlock *)vb->Next();
				}
				m_patternInfo->SuitableForVLSI(false);
				break;
			    }
			    case VBT_DPMO:
			    case VBT_CPMO:
			    {
				while(vp)
				{
				    VectorBlockType vType = vp->Type();
				    if (vType == VBT_CPM ||
					vType == VBT_DPM)
				    {
					NewWarningMsg(msg, "'");
					AddFileInfo(msg, sf, sl);
					msg += Sect::GetSectTypeName(nType);
					msg += "' block can not be mixed with '";
					msg += Sect::GetSectTypeName(vType);
					msg += "' blocks ";
					msg += "- setting block type to '";
					newSect.SetSectType((nType == VBT_DPMO) 
							    ? VBT_DPM : VBT_CPM);
					msg += Sect::GetSectTypeName(newSect.GetSectType());
					msg += "'";
					ml->AddMsg(msg);

					break;
				    }
				    vp = (const VectorBlock *)vb->Next();
				}
				break;
			    }
				default:
				{
					break;
				}
			    }
			}
		    }
		    curSect = newSect;
		    sl = sf->NextSourceLine();
		}
		else
		{
		    VectorBlock *nvb = 
			new VectorBlock(sf,
					ml,
					GetPatternHeader(),
					&curOffset,
					&curSect);
					
		    if (!vb)
		    {
			m_vectorBlock = vb = nvb;
		    }
		    else
		    {
			vb->Add((Dlink *)nvb, DLINK_ADD_AFTER_THIS);
			vb = nvb;
		    }
		    sl = sf->CurSourceLine();
		}	
		}
	} // while(sl);
		
	if (!m_scanPatternList)
	{
	    m_scanPatternList = new ScanPatternList;
	}
		
	if (m_vectorLabelList)
	{
	    m_vectorLabelList->ConvertToLocalName(m_patternLabel->Name());
	}
		
	m_vectorBlock->SetReferenceBit(ml, m_vectorLabelList);

	m_lsmData = new LowSpeedModeData();

	ValidateVectorBlocks(ml, sf->FileName());
	ValidateLocalLabels(sf, ml);
    ValidatePatternSize(ml);    
    UpdatePatternInfo();
    }
    catch(...)
    {
	Blank();
	throw;
    }
}

// load from binary file;

Pattern::Pattern(istream *in,
		 MsgList *ml,
		 bool     symbolsOnly)
{
    Init();
	
    assert(in);
    assert(ml);
	
    try
    {
	bool compact = 0;
		
	ml->ClearAddedCounters();
		
	m_ptdiList        = new PTDIList       (in, ml);
	if (ml->AddedMsgs())
	{
	    Blank();
	    return;
	}
		
	m_ptdi            = (PTDI *)m_ptdiList->GetAtPTDI(0);
	if (!m_ptdi)
	{
	    NewErrorMsg(msg, "pattern - ");
	    AddMsgType(msg);
			
	    msg += "pattern tracking block not found";
	    ml->AddMsg(msg);
	    Blank();
	    return;
	}

	// needed by lower level objects now that we truely 
	// support multiple DD hardware platforms
	// make sure your tools such as DDld check the non-global
	// values so that you don't mix and match DDTypes
	// or file versions

	DDType::SetBinaryFileVersion(FileVersion());
	DDType::SetDDType(m_ptdi->GetDDType());

	if (FileMagic() != FILE_MAGIC)
	{
	    NewErrorMsg(msg, "pattern - ");
	    AddMsgType(msg);
			
	    msg += "pattern tracking block has bad magic number '";
	    msg += FileMagic();
	    msg += "' expected '";
	    msg += FILE_MAGIC;
	    msg += "'";
	    ml->AddMsg(msg);
	    Blank();
	    return;
	}
		
	if (FileVersion() > FILE_VERSION)
	{
	    NewErrorMsg(msg, "pattern - ");
	    AddMsgType(msg);
			
	    msg += "pattern tracking block has bad file version number '";
	    msg += FileVersion();
	    msg += "' expected <= '";
	    msg += FILE_VERSION;
	    msg += "'";
	    ml->AddMsg(msg);
	    Blank();
	    return;
	}

	if (FileVersion() >= 2)
	{
	    compact = 1;
	    if (FileVersion() >= 4)
	    {
		m_patternInfo = new PatternInfo(in, ml);
		if (ml->AddedMsgs())
		{
		    Blank();
		    return;
		}
	    }
	}
		
	m_channelMapList  = new ChannelMapList (in, ml);
	if (ml->AddedMsgs())
	{
	    Blank();
	    return;
	}
		
	m_vectorLabelList = new VectorLabelList(in, ml);
	if (ml->AddedMsgs())
	{
	    Blank();
	    return;
	}
		
	m_timingSetList   = new TimingSetList  (in, ml);
	if (ml->AddedMsgs())
	{
	    Blank();
	    return;
	}
	
	if (FileVersion() >= 7)
	{
	    m_waveTypeList = new WaveTypeList(in, ml);
	    if (ml->AddedMsgs())
	    {
		Blank();
		return;
	    }
	    m_waveFormList = new WaveFormList(in, ml);
	    if (ml->AddedMsgs())
	    {
		Blank();
		return;
	    }
	}
	else
	{
	    m_waveTypeList = new WaveTypeList;
	    m_waveFormList = new WaveFormList;
	}
		    
    if (FileVersion() >= 10) {
        m_execMode = new PatternExecMode(in, ml);
        if (ml->AddedMsgs()) {
            Blank();
            return;
        }
    }
    else {
        m_execMode = new PatternExecMode();
    }

	m_patternLabel    = new PatternLabel   (in, ml);
	if (ml->AddedMsgs())
	{
	    Blank();
	    return;
	}
		
	m_patternHeader.SetPTDI           (m_ptdi);
	m_patternHeader.SetPatternInfo    (m_patternInfo);
	m_patternHeader.SetChannelMapList (m_channelMapList);
	m_patternHeader.SetVectorLabelList(m_vectorLabelList);
	m_patternHeader.SetTimingSetList  (m_timingSetList);
	m_patternHeader.SetWaveTypeList   (m_waveTypeList);
	m_patternHeader.SetWaveFormList   (m_waveFormList);
    m_patternHeader.SetExecMode       (m_execMode);
	m_patternHeader.SetPatternLabel   (m_patternLabel);

	if (!symbolsOnly) {
	    m_scanPatternList = new ScanPatternList(in, ml, compact);
	    if (ml->AddedMsgs()) {
    		Blank();
    		return;
	    }
			
	    if (FileVersion() >= 3) {
    		uint32_t n = 0;
    		if (!BinaryFile::Read32BitLong(in, &n))
    		{
    		    NewErrorMsg(msg, "pattern - ");
    		    AddMsgType(msg);
    		    msg += "unable to read number of vector list blocks "
    			"- aborting";
    					
    		    ml->AddMsg(msg);
    		    Blank();
    		    return;
    		}
    		else {
    		    if (n < 1) {
        			NewErrorMsg(msg, "pattern - ");
        			AddMsgType(msg);
        			msg += "invalid number of vector list blocks "
        			    "- aborting";
        						
        			ml->AddMsg(msg);
        			Blank();
        			return;
    		    }
    					
    		    VectorBlock *vb;
    		    unsigned int baseOffset = 0;
    					
    		    vb = m_vectorBlock = new VectorBlock (in, ml, GetPatternHeader(), baseOffset);
    		    baseOffset += vb->NumVectors();
    					
    		    if (!ml->AddedMsgs()) {
        			n--;
        			while(n)
        			{
        			    VectorBlock *nvb = new VectorBlock (in, ml, GetPatternHeader(), baseOffset);
        			    baseOffset += nvb->NumVectors();
        			    n--;
        							
        			    if (!ml->AddedMsgs()) {
            				vb->Add((Dlink *)nvb, DLINK_ADD_AFTER_THIS);
            				vb = nvb;
        			    }
        			    else {
            				delete nvb;
            				Blank();
            				return;
        			    }
        			}
    		    }
    		    else {
        			Blank();
        			return;
    		    }
    		}
	    }
	    else {
    		m_vectorBlock = new VectorBlock(in, ml, GetPatternHeader(), 0);
    		if (ml->AddedMsgs()) {
    		    Blank();
    		    return;
    		}
	    }
	}

	m_lsmData = new LowSpeedModeData();
    UpdateLowSpeedModeData(ml);
    }
    catch(...) {
    	Blank();    		
    	throw;
    }
}

Pattern::~Pattern()
{
    // delete anything that may have a refernece to PatternHeader first

    if (m_vectorBlock)
    {
    	VectorBlock *vb = m_vectorBlock;
    	while(vb)
    	{
    	    VectorBlock *nvb = (VectorBlock *)vb->Next();
    	    delete vb;
    	    vb = nvb;
    	}
    	m_vectorBlock = (VectorBlock          * )0;
    }
	
    if (m_scanPatternList)
    {
    	delete m_scanPatternList;
    	m_scanPatternList = (ScanPatternList *)0;
    }

    // okay delete all our stuff

    if (m_ptdiList)
    {
    	delete m_ptdiList;
    	m_ptdiList = (PTDIList        * )0;
    	m_ptdi     = (PTDI            * )0;
    	m_patternHeader.SetPTDI           ((const PTDI *)0);
    }
	
    if (m_patternInfo)
    {
    	delete m_patternInfo;
    	m_patternInfo = (PatternInfo *)0;
    	m_patternHeader.SetPatternInfo    ((const PatternInfo *)0);
    }
	
    if (m_channelMapList)
    {
    	delete m_channelMapList;
    	m_channelMapList = (ChannelMapList  * )0;
    	m_patternHeader.SetChannelMapList ((const ChannelMapList *)0);
    }
	
    if (m_vectorLabelList)
    {
    	delete m_vectorLabelList;
    	m_vectorLabelList = (VectorLabelList * )0;
    	m_patternHeader.SetVectorLabelList((const VectorLabelList *)0);
    }
	
    if (m_timingSetList)
    {
    	delete m_timingSetList;
    	m_timingSetList = (TimingSetList   * )0;
    	m_patternHeader.SetTimingSetList  ((const TimingSetList *)0);
    }
	
    if (m_waveTypeList)
    {
    	delete m_waveTypeList;
    	m_waveTypeList = (WaveTypeList *)0;
    	m_patternHeader.SetWaveTypeList   ((const WaveTypeList *)0);
    }

    if (m_waveFormList)
    {
    	delete m_waveFormList;
    	m_waveFormList = (WaveFormList *)0;
    	m_patternHeader.SetWaveFormList   ((const WaveFormList *)0);
    }

    if (m_patternLabel)
    {
    	delete m_patternLabel;
    	m_patternLabel = (PatternLabel    * )0;
    	m_patternHeader.SetPatternLabel((const PatternLabel *)0);
    }

    if (m_lsmData) {
        delete m_lsmData;
        m_lsmData = (LowSpeedModeData*) 0;
    }

    if (m_execMode) {
        delete m_execMode;
        m_execMode = (PatternExecMode*) 0;
        m_patternHeader.SetExecMode((PatternExecMode*) 0);
    }
}

#ifdef TEST_Pattern
// save to file;
void          
Pattern::WriteBinary    (ostream *out) const
{
    assert(out);
	
    assert(m_ptdiList);
    assert(m_patternInfo);
    assert(m_channelMapList);
    assert(m_vectorLabelList);
    assert(m_timingSetList);
    assert(m_waveTypeList);
    assert(m_waveFormList);
    assert(m_patternLabel);
    assert(m_vectorBlock);
    assert(m_scanPatternList);
	
	m_ptdiList->WriteBinary       (out);
	m_patternInfo->WriteBinary    (out);
	m_channelMapList->WriteBinary (out);
	m_vectorLabelList->WriteBinary(out);
	m_timingSetList->WriteBinary  (out);
	m_waveTypeList->WriteBinary   (out);
	m_waveFormList->WriteBinary   (out);
    m_execMode->WriteBinary(out);
	m_patternLabel->WriteBinary   (out);
	m_scanPatternList->WriteBinary(out, 1);
	const VectorBlock *vb = m_vectorBlock;
		
	unsigned int n = vb->Num();
	BinaryFile::Write32BitLong(out, &n);
		
	while(vb)
	{
	    vb->WriteBinary     (out);
	    vb = (const VectorBlock *)vb->Next();
	}
}

void          
Pattern::WriteASCII     (ostream *out, CommentBlock *) const
{
    assert(out);
	
    assert(m_ptdiList);
    assert(m_patternInfo);
    assert(m_channelMapList);
    assert(m_vectorLabelList);
    assert(m_timingSetList);
    assert(m_waveTypeList);
    assert(m_waveFormList);
    assert(m_execMode);
    assert(m_patternLabel);
    assert(m_vectorLabelList);
    assert(m_scanPatternList);
	
	m_ptdiList->WriteASCII       (out);
	m_patternInfo->WriteASCII    (out);

    (*out) << "; " << m_vectorBlock->Num() << "vector blocks in pattern" << endl;
		
	m_channelMapList->WriteASCII (out);
    (*out) << endl;

	m_vectorLabelList->WriteASCII(out);
    (*out) << endl;

	if (DDType::GetDDType() != MTEST_DUTIO_DD1)
	{
	    m_timingSetList->WriteASCII  (out);
        (*out) << endl;
	}
		
	m_waveTypeList->WriteASCII(out);
    (*out) << endl;

	m_waveFormList->WriteASCII(out);
    (*out) << endl;

    	m_execMode->WriteASCII(out);
    	(*out) << endl;

	m_patternLabel->WriteASCII   (out);
		
	const VectorBlock *vb         = m_vectorBlock;
	unsigned int      baseOffset = 0;
		
	while (vb)
	{
	    vb->WriteASCII(out, m_vectorLabelList, baseOffset);
	    baseOffset += vb->NumVectors();
	    vb = (const VectorBlock *)vb->Next();
	}
}
#endif
//**************************************************************
// PTDIList access;
bool          
Pattern::SamePTDIList(const Pattern &p)   const
{
    assert(m_ptdiList);
    assert(p.m_ptdiList);
	
    return (*m_ptdiList == *(p.m_ptdiList)) ? 1 : 0;
}

bool          
Pattern::SamePTDIList(const PTDIList &pl) const
{
    assert(m_ptdiList);
	
    return (*m_ptdiList == pl) ? 1 : 0;
}

bool          
Pattern::operator==  (const PTDIList &pl) const
{
    return SamePTDIList(pl);
}

bool          
Pattern::operator!=  (const PTDIList &pl) const
{
    return (*this == pl) ? 0 : 1;
}

//**************************************************************
// PTDI access;

unsigned int 
Pattern::FileMagic  (void)            const
{
    assert(m_ptdi);
    return m_ptdi->FileMagic();
}

unsigned int 
Pattern::FileVersion(void)            const
{
    assert(m_ptdi);
    return m_ptdi->FileVersion();
}

bool 
Pattern::operator==     (const PTDI   &ptdi)  const
{
    return (SamePTDI(ptdi)) ? 1 : 0;
}

bool 
Pattern::operator!=     (const PTDI   &ptdi)  const
{
    return (*this == ptdi) ? 0 : 1;
}

//**************************************************************
// Channel Map List Access;
const ChannelMap  *
Pattern::FindChannelMap (const char *name)   const
{
    assert(m_channelMapList);
    return m_channelMapList->FindChannelMap(name);
}


const ChannelMap  *
Pattern::AddChannelMap  (const ChannelMap &chmap,
			 MsgList          *,
			 const SourceFile *)
{
    assert(m_channelMapList);
    return m_channelMapList->AddChannelMap(chmap);
}

// comparision;
bool 
Pattern::SameChannelMapList(const ChannelMapList &channelMapList) const
{
    assert(m_channelMapList);
    return m_channelMapList->SameChannelMapList(channelMapList);
}


bool 
Pattern::operator==        (const ChannelMapList &channelMapList) const
{
    return (SameChannelMapList(channelMapList)) ? 1 : 0;
}

bool 
Pattern::operator!=        (const ChannelMapList &channelMapList) const
{
    return (*this == channelMapList) ? 0 : 1;
}


//**************************************************************
// Vector Label List Access;

unsigned int      
Pattern::NumVectorLabels (void)               const
{
    assert(m_vectorLabelList);
    return m_vectorLabelList->NumVectorLabels();
}

const VectorLabel *
Pattern::FirstVectorLabel(void)               const
{
    assert(m_vectorLabelList);
    return m_vectorLabelList->FirstVectorLabel();
}

const VectorLabel *
Pattern::FindVectorLabel (const char *name)   const
{
    assert(m_vectorLabelList);
    return m_vectorLabelList->FindVectorLabel(name);
}


const VectorLabel *
Pattern::AddVectorLabel  (const VectorLabel &label,
			  MsgList*,
			  const SourceFile*)
{
    assert(m_vectorLabelList);
    return m_vectorLabelList->AddVectorLabel(label);
}


// comparision;
bool 
Pattern::SameVectorLabelList(const VectorLabelList &vll) const
{
    assert(m_vectorLabelList);
    return m_vectorLabelList->SameVectorLabelList(vll);
}


bool 
Pattern::operator==         (const VectorLabelList &vll) const
{
    return (SameVectorLabelList(vll)) ? 1 : 0;
}

bool 
Pattern::operator!=         (const VectorLabelList &vll) const
{
    return (*this == vll) ? 0 : 1;
}

//**************************************************************
// Timing Set List Access;


unsigned int    
Pattern::NumTimingSets (void)                const
{
    assert(m_timingSetList);
    return m_timingSetList->NumTimingSets();
}

const TimingSet *
Pattern::GetAtTimingSet(unsigned int index) const
{
    assert(m_timingSetList);
    return m_timingSetList->GetAtTimingSet(index);
}


const TimingSet *
Pattern::AddTimingSet (const TimingSet &ts, 
		       MsgList          *ml, 
		       const SourceFile *sf, 
		       const SourceLine *sl)
{
    assert(m_timingSetList);
    return m_timingSetList->AddTimingSet(ts, ml, sf, sl);
}



bool             
Pattern::SameTimingSetList(const TimingSetList &tsl) const
{
    assert(m_timingSetList);
    return m_timingSetList->SameTimingSetList(tsl);
}


bool             
Pattern::operator==       (const TimingSetList &tsl) const
{
    return (SameTimingSetList(tsl)) ? 1 : 0;
}

bool             
Pattern::operator!=       (const TimingSetList &tsl) const
{
    return (*this == tsl) ? 0 : 1;
}

//**************************************************************
// Pattern Label Access;

const PatternLabel   *
Pattern::GetPatternLabel  (void)               const
{
    return m_patternLabel;
}

const char          *
Pattern::PatternName                  (void)             const
{
    assert(m_patternLabel);
	
    return m_patternLabel->Name();
}

unsigned int         
Pattern::NumPatternLabelChannelMaps   (void)               const
{
    assert(m_patternLabel);
    return m_patternLabel->NumChannelMaps();
}

const ChannelMap     *
Pattern::FirstPatternLabelChannelMap  (void)               const
{
    assert(m_patternLabel);
    return m_patternLabel->FirstChannelMap();
}

const ChannelMapList *
Pattern::GetPatternLabelChannelMapList(void)   const
{
    assert(m_patternLabel);
    return m_patternLabel->GetChannelMapList();
}


// comparision;
bool 
Pattern::SamePatternLabel  (const PatternLabel   &pl) const
{
    assert(m_patternLabel);
    return m_patternLabel->SamePatternLabel(pl);
}


bool 
Pattern::operator==        (const PatternLabel   &pl) const
{
    return (SamePatternLabel(pl)) ? 1 : 0;
}

bool 
Pattern::operator!=        (const PatternLabel   &pl) const
{
    return (*this == pl) ? 0 : 1;
}




//**************************************************************
// VectorBlock Access;

unsigned int 
Pattern::NumVectors          (void)                     const
{
    unsigned int numVectors = 0;
	
    const VectorBlock *vb = m_vectorBlock;
    while(vb)
    {
	numVectors += vb->NumVectors();
	vb = (const VectorBlock *)vb->Next();
    }
    return numVectors;
}


VectorInfo*
Pattern::GetAtVectorInfo     (unsigned int  offset, const VectorBlock  **vbp)
{
    assert(m_patternLabel);
    const VectorBlock *vb = GetVectorBlock(offset);
	if (vbp)
		*vbp = vb;
	
	if (vb)
		return vb->GetVectorInfo(offset - vb->BaseOffset());
    
    return (VectorInfo *)0;
}

const VectorBlock *Pattern::GetVectorBlock(unsigned int offset) const
{
    const VectorBlock *vb = m_vectorBlock;
	unsigned int numVectors = 0;
	unsigned int baseOffset = 0;
    while (vb) {
		if (vb->Type() == VBT_CPMBG) {
			vb = (const VectorBlock *)vb->Next();
			continue;
		}

        unsigned int n = vb->NumVectors();
        numVectors += n;

        if (offset < numVectors) {
			break;
        }

        baseOffset += n;
        vb = (const VectorBlock *)vb->Next();
    }

    return vb;	
}

const VectorBlock *
Pattern::GetFirstVectorBlock(void) const
{
    return m_vectorBlock;
}


// ScanPatternList access;
unsigned int      
Pattern::NumScanPatterns     (void)                const
{
    assert(m_scanPatternList);
    return m_scanPatternList->NumScanPatterns();
}

unsigned int      
Pattern::NumTotalScanVectors (void)                const
{
    assert(m_scanPatternList);
    return m_scanPatternList->NumTotalScanVectors();
}

bool  
Pattern::SameScanPatternList   (const ScanPatternList &spl) const
{
    assert(m_scanPatternList);
    return m_scanPatternList->SameScanPatternList(spl);
}

bool  
Pattern::operator==            (const ScanPatternList &spl) const
{
    return SameScanPatternList(spl);
}

bool  
Pattern::operator!=            (const ScanPatternList &spl) const
{
    return (*this == spl) ? 0 : 1;
}


void               
Pattern::UpdatePatternInfo(void)
{
    if (!m_patternInfo)
    {
	try
	{
	    m_patternInfo = new PatternInfo;
	}
	catch(...)
	{
	    throw;
	}
    }
	
    UpdatePatternInfo(m_patternInfo);
}

void               
Pattern::UpdatePatternInfo(PatternInfo *pi) const
{
    unsigned int n = 0;
	
    const ChannelMap  *chmap = FirstPatternLabelChannelMap  ();
    while(chmap)
    {
	n += chmap->NumPins();
	chmap = (const ChannelMap *)chmap->Next();
    }
    pi->NumChannelsInPattern(n);
	
    unsigned int svm = 0;
    unsigned int lvm = 0;
	
    n = 0;
	
    const VectorBlock *vb = m_vectorBlock;
    while(vb)
    {
	switch (vb->Type())
	{
	case VBT_NOTSET:
	case VBT_SVM:
    case VBT_CPM:
    case VBT_CPMO:
    case VBT_CPMBG:
	default:
	{
	    unsigned int x = vb->NumVectors();
	    n   += x;
	    svm += x;
	    break;
	}
	case VBT_LVM:
    case VBT_DPM:
    case VBT_DPMO:
	{
	    unsigned int x = vb->NumVectors();
	    n   += x;
	    lvm += x;
	    break;
	}
	}
	vb = (VectorBlock *)vb->Next();
    }
	
    pi->NumTotalVectors(n);
    pi->NumSVMVectors(svm);
    pi->NumLVMVectors(lvm);
	
    n = NumScanPatterns();
    pi->NumScanPatterns(n);
	
    n = NumTotalScanVectors();
    pi->NumScanVectors(n);
}

void Pattern::UpdateLowSpeedModeData(MsgList *ml)
{
	m_lsmData->Clear();

    VectorBlock *vb = m_vectorBlock;
    while (vb) {
		m_lsmData->Append(vb->GetLowSpeedModeData(), ml);
        vb = (VectorBlock *)vb->Next();
    }

    vb = m_vectorBlock;
    while (vb) {
        vb->GetLowSpeedModeData()->UpdateFromPatternData(m_lsmData);
        vb = (VectorBlock *)vb->Next();
    }
}

// comparision;
bool 
Pattern::SamePattern(const Pattern &pattern) const
{
    return (SamePTDIList       (pattern) &&
	    SameChannelMapList (pattern) &&
	    SameVectorLabelList(pattern) &&
	    SamePatternLabel   (pattern) &&
	    SameVectorBlock    (pattern) &&
	    SameScanPatternList(pattern)) ? 1 : 0;
}

bool 
Pattern::operator== (const Pattern &pattern) const
{
    return (SamePattern(pattern)) ? 1 : 0;
}

bool 
Pattern::operator!= (const Pattern &pattern) const
{
    return (*this == pattern) ? 0 : 1;
}

bool     
Pattern::SamePTDI           (const PTDI    &ptdi)    const
{
    return (m_ptdi) ? m_ptdi->SamePTDI(ptdi) : 0;
}

bool     
Pattern::SameChannelMapList (const Pattern &pattern) const
{
    return ((!m_channelMapList && !pattern.m_channelMapList) ||
	    ( m_channelMapList &&  pattern.m_channelMapList &&
	      m_channelMapList->SameChannelMapList(*pattern.m_channelMapList)))
	? 1 : 0;
}

bool     
Pattern::SameVectorLabelList(const Pattern &pattern) const
{
    return ((!m_vectorLabelList && !pattern.m_vectorLabelList) ||
	    ( m_vectorLabelList &&  pattern.m_vectorLabelList &&
	      m_vectorLabelList->
	      SameVectorLabelList(*pattern.m_vectorLabelList)))
	? 1 : 0;
}


bool     
Pattern::SamePatternLabel   (const Pattern &pattern) const
{
    return ((!m_patternLabel && !pattern.m_patternLabel) ||
	    ( m_patternLabel &&  pattern.m_patternLabel &&
	      m_patternLabel->SamePatternLabel(*pattern.m_patternLabel)))
	? 1 : 0;
}

bool     
Pattern::SameVectorBlock     (const Pattern &pattern) const
{
    return ((!m_vectorBlock && !pattern.m_vectorBlock) ||
	    ( m_vectorBlock &&  pattern.m_vectorBlock &&
	      m_vectorBlock->SameVectorBlock(*pattern.m_vectorBlock)))
	? 1 : 0;
}

bool     
Pattern::SameScanPatternList(const Pattern &pattern) const
{
    return ((!m_scanPatternList && !pattern.m_scanPatternList) ||
	    ( m_scanPatternList &&  pattern.m_scanPatternList &&
	      m_scanPatternList
	      ->SameScanPatternList(*(pattern.m_scanPatternList))))
	? 1 : 0;
}


const Pattern &
Pattern::operator=(const Pattern &pattern)
{
	if (this==&pattern) return *this;
    if (m_ptdiList)
    {
    	delete m_ptdiList;
    	m_ptdiList = (PTDIList          * )0;
    	m_ptdi     = (PTDI              * )0;
    }
	
    if (m_patternInfo)
    {
    	delete m_patternInfo;
    	m_patternInfo = (PatternInfo *)0;
    }
	
    if (m_channelMapList)
    {
    	delete m_channelMapList;
    	m_channelMapList = (ChannelMapList  * )0;
    }
	
    if (m_vectorLabelList)
    {
    	delete m_vectorLabelList;
    	m_vectorLabelList = (VectorLabelList * )0;
    }
	
    if (m_timingSetList)
    {
    	delete m_timingSetList;
    	m_timingSetList = (TimingSetList   * )0;
    }
	
    if (m_waveTypeList)
    {
    	delete m_waveTypeList;
    	m_waveTypeList = (WaveTypeList *)0;
    }

    if (m_waveFormList)
    {
    	delete m_waveFormList;
    	m_waveFormList = (WaveFormList *)0;
    }

    if (m_patternLabel)
    {
    	delete m_patternLabel;
    	m_patternLabel = (PatternLabel    * )0;
    }
	
    if (m_vectorBlock)
    {
    	VectorBlock *vb = m_vectorBlock;
    	while(vb)
    	{
    	    VectorBlock *nvb = (VectorBlock *)vb->Next();
    	    delete vb;
    	    vb = nvb;
    	}
    	m_vectorBlock = (VectorBlock          * )0;
    }

	if (m_lsmData) {
		delete m_lsmData;
		m_lsmData = (LowSpeedModeData*) 0;
	}
	
    m_ptdiList        = new PTDIList       (*pattern.m_ptdiList);
    m_ptdi            = (PTDI *)m_ptdiList->GetAtPTDI(0);
    m_patternInfo     = new PatternInfo    (*pattern.m_patternInfo);
    m_channelMapList  = new ChannelMapList (*pattern.m_channelMapList);
    m_vectorLabelList = new VectorLabelList(*pattern.m_vectorLabelList);
    m_timingSetList   = new TimingSetList  (*pattern.m_timingSetList);
    m_waveTypeList    = new WaveTypeList   (*pattern.m_waveTypeList);
    m_waveFormList    = new WaveFormList   (*pattern.m_waveFormList);
    m_patternLabel    = new PatternLabel   (*pattern.m_patternLabel);
    m_scanPatternList = new ScanPatternList(*pattern.m_scanPatternList);
	m_lsmData = new LowSpeedModeData(*pattern.m_lsmData);

    // setup pattern header

    m_patternHeader.SetPTDI           (m_ptdi);
    m_patternHeader.SetPatternInfo    (m_patternInfo);
    m_patternHeader.SetChannelMapList (m_channelMapList);
    m_patternHeader.SetVectorLabelList(m_vectorLabelList);
    m_patternHeader.SetTimingSetList  (m_timingSetList);
    m_patternHeader.SetWaveTypeList   (m_waveTypeList);
    m_patternHeader.SetWaveFormList   (m_waveFormList);
    m_patternHeader.SetExecMode       (m_execMode);
    m_patternHeader.SetPatternLabel   (m_patternLabel);

    const VectorBlock *vbp  = pattern.m_vectorBlock;
    VectorBlock *nvb = (VectorBlock *)0;
    while(vbp)
    {
    	VectorBlock *vb = new VectorBlock(*vbp);
    	if (nvb)
    	{
    	    nvb->Add((Dlink *)vb, DLINK_ADD_AFTER_THIS);
    	    nvb = vb;
    	}
    	else 
    	{
    	    nvb = m_vectorBlock = vb;
    	}
    	vbp = (const VectorBlock *)vbp->Next();
    }

    return *this;
}

void 
Pattern::ValidateVectorBlocks   (MsgList *ml, const char* fileName)
{
    assert(ml);
    assert(m_ptdi);

    if (m_ptdi->GetDDType() == LTXFX_DD1)
    {
	UpdateLowSpeedModeData(ml);
	if (ml->AddedMsgs())
		return;
	
	VectorBlock *vb  = m_vectorBlock;

	// first make sure all blocks are valid
	// if its not a valid block type for the type of vectors
	// convert to a valid block type for the vectors
	while(vb)
	{
	    switch(vb->Type())
	    {
	    case VBT_NOTSET:
	    case VBT_CPM:
		if (!vb->ValidateBlock(ml))
		{
		    assert(0); // auto & cpm should always be good at this point
		}
		break;
	    case VBT_DPM:
		if (!vb->ValidateBlock(ml))
		{
            // attempt to fix the vector block by changing to "auto"
		    vb->GetSect()->SetSectType(VBT_NOTSET);

            // Clear "transition to DPM bit" in previous block
            VectorBlock* pvb = (VectorBlock*) vb->Prev();
            if (pvb) {
                unsigned int index = pvb->NumVectors() - 1; // start at last vector;
                VectorInfo *vi;
                while ( (vi = pvb->GetVectorInfo(index)) ) {
                    if (vi->m_state & VS_LVMTRANS) {
                        vi->m_state &= ~VS_LVMTRANS;
                        break;
                    }
					if (0 == index)
						break;
                    index--;
                }
            }
		}
		break;
	    case VBT_CPMO:
	    case VBT_DPMO:
		if (!vb->ValidateBlock(ml))
		{
		    NewWarningMsg(msg, "vector block '");
		    AddMsgType(msg);
		    const char *name = vb->GetSect()->Name();
		    if (!name || !*name)
		    {
			name = Sect::GetSectTypeName(vb->Type());
		    }
		    msg += name;
		    msg += "' changing block type to '";
		    vb->GetSect()->SetSectType(VBT_NOTSET);
		    msg += Sect::GetSectTypeName(vb->Type());
		    msg += "'";
		    ml->AddMsg(msg);
		}
		break;
	    case VBT_KA:
		if (!vb->ValidateBlock(ml))
		{
		    // nothing we can do - just return;
		    return;
		}
		break;
	    default:
		assert(0);
	    }
	    vb = (VectorBlock *)vb->Next();
	}

	// all blocks have been made good by changing them to auto

	// check suitablity for VLSI mode (no CPM calling DPM)
	vb        = m_vectorBlock;
	bool vlsi = true;
	while(vb && vlsi)
	{
	    switch(vb->Type())
	    {
	    case VBT_NOTSET:
	    {
		unsigned int n = vb->NumVectors();
		unsigned int i;
		for(i = 0; i < n; i++)
		{
		    if (vb->SuitableForCPMO(i) != 0)
		    {
			vlsi = false;
			break;
		    }
		}
		break;
	    }
	    case VBT_CPM:
	    case VBT_DPM:
		vlsi = false;
		break;
	    case VBT_CPMO:
	    case VBT_DPMO:
	    case VBT_KA:
		// stay in vlsi mode
		break;
	    default:
		assert(0);
	    }
	    vb = (VectorBlock *)vb->Next();
	}
	
	m_patternInfo->SuitableForVLSI(vlsi);

	// all blocks validated - sopme may be in vlsi when we should be msd mode
	// we know if we can enter VLSI mode - all auto blocks will work and all other blocks
	// are CPMO and DPMO
	// now split any auto blocks

	vb = m_vectorBlock;
    VectorBlockType prevBlockType = VBT_NOTSET;
	while(vb)
	{
	    if (*vb == VBT_NOTSET)
	    {
		VectorBlock *pvb = (VectorBlock *)vb->Prev();
        prevBlockType = pvb ? pvb->Type() : VBT_NOTSET;
		VectorBlock *nvb = vb->SplitIntoSVMandLVM(ml, prevBlockType);
		VectorBlock *n   = (VectorBlock *)vb->Next();

		assert(*nvb != VBT_NOTSET);

		// we get back a new block with sect set
		delete vb;
		vb = nvb;

		// join the new block(s) into the old
		if (pvb)
		{
		    pvb->Join(vb, DLINK_ADD_AFTER_THIS);
		}
		else
		{
		    m_vectorBlock = vb;
		    if (n)
		    {
			vb->Join(n, DLINK_ADD_TO_END);
		    }
		}
	    }
	    vb = (VectorBlock *)vb->Next();
	}

	// all blocks have a type set
	// now check block to block tranistions

	vb = m_vectorBlock;
	Sect        *sect;

	while(vb)
	{
	    sect = vb->GetSect();
	    assert(sect);

	    VectorBlock *nvb = (VectorBlock *)vb->Next();

	    // validate transition from this to that
	    if (nvb)
	    {
		Sect        *nsect = nvb->GetSect();
		assert(nsect);

		switch(sect->GetSectType())
		{
		case VBT_NOTSET:
		{
		    assert(0);
		    break;
		}

		case VBT_CPM:
		{
		    // is followed by ...
		    switch (nsect->GetSectType())
		    {
			// CPM -> CPM
		    case VBT_CPM:
		    {
			//this is okay;
			break;
		    }

		    // CPM -> CPMO
		    case VBT_CPMO:
		    {
			// this is not okay
			// make the next block CPM
			// CPMO can becaome CPM without issue
			// just warn user

			NewWarningMsg(msg, "vector block '");
			AddMsgType(msg);
			const char *name = nsect->Name();
			if (!name || !*name)
			{
			    name = Sect::GetSectTypeName(nsect->GetSectType());
			}
			msg += name;
			msg += "' at offset ";
			msg += nvb->BaseOffset();
			msg += " can not follow a '";
			msg += Sect::GetSectTypeName(sect->GetSectType());
			msg += "' block - changing section type to '";
			nsect->SetSectType(VBT_CPM);
			msg += Sect::GetSectTypeName(nsect->GetSectType());
			msg += "'";
			ml->AddMsg(msg);
			break;
		    }

		    // CPM -> DPMO
		    case VBT_DPMO:
		    {
			// this is not okay
			// make the next block DPM
			// DPMO can become DPM without issue
			// just warn user

			NewWarningMsg(msg, "vector block '");
			AddMsgType(msg);
			const char *name = nsect->Name();
			if (!name || !*name)
			{
			    name = Sect::GetSectTypeName(nsect->GetSectType());
			}
			msg += name;
			msg += "' at offset ";
			msg += nvb->BaseOffset();
			msg += " can not follow a '";
			msg += Sect::GetSectTypeName(sect->GetSectType());
			msg += "' block - changing section type to '";
			nsect->SetSectType(VBT_DPM);
			msg += Sect::GetSectTypeName(nsect->GetSectType());
			msg += "'";
			ml->AddMsg(msg);
			// now a DPM block
			// make sure its a valid DPM block
			/* FALLTHROUGH */
		    }

		    // CPM -> DPM
		    case VBT_DPM:
		    {
			// make sure we have avalid transition to DPM memory
			if (!vb->ValidateTransition())
			{
			    NewWarningMsg(msg, "vector block '");
			    AddMsgType(msg);
			    const char *name = nsect->Name();
			    if (!name || !*name)
			    {
				name = Sect::GetSectTypeName(nsect->GetSectType());
			    }
			    msg += name;
			    msg += "' at offset ";
			    msg += nvb->BaseOffset();
			    msg += " does not follow a valid transition block - setting block type to '";
			    nsect->SetSectType(VBT_CPM);
			    msg += Sect::GetSectTypeName(nsect->GetSectType());
			    msg += "'";
			    ml->AddMsg(msg);
			}
			break;
		    }

		    // CPM -> KA
		    case VBT_KA:
		    {
                VectorInfo* vi = vb->GetVectorInfo(vb->NumVectors() - 1);
                if (vi->m_opCodeType != OPCODE_HALT && vi->m_opCodeType != OPCODE_KA) {
                    VectorExtInfo* evi = vb->GetExtVectorInfo(vb->NumVectors() - 1);
                    NewErrorMsg(msg, "last opcode before keep alive block must be either \"stop\" or \"ka\".");
                    msg -= "' ";
                    msg -= evi->m_lineNum;
                    msg -= "line: '";

                    if (fileName) {
                        msg -= "' ";
                        msg -= fileName;
                        msg -= "file: '";
                    }

                    AddMsgType(msg);
                    ml->AddMsg(msg);
                }
			break;
		    }
		    // CPM -> unknown or VBT_NOTSET
		    default:
		    {
			assert(0);
		    }
		    } // switch (nset->GetSectType())
		    break;
		}   // end case VBT_CPM followed by ...

		case VBT_DPM:
		{
		    // is followed by ...
		    switch (nsect->GetSectType())
		    {
			// DPM -> DPMO
			// DPM -> CPMO
		    case VBT_CPMO:
		    case VBT_DPMO:
		    {
			// we can change DPMO to DPM
			// and CPMO to CPM wothout issue.
			// warn the user and go on

			NewWarningMsg(msg, "vector block '");
			AddMsgType(msg);
			const char *name = nsect->Name();
			if (!name || !*name)
			{
			    name = Sect::GetSectTypeName(nsect->GetSectType());
			}
			msg += name;
			msg += "' at offset ";
			msg += nvb->BaseOffset();
			msg += " can not follow a '";
			msg += Sect::GetSectTypeName(sect->GetSectType());
			msg += "' block - changing section type to '";
			nsect->SetSectType((nsect->GetSectType() == VBT_DPMO) ? VBT_DPM : VBT_CPM);
			msg += Sect::GetSectTypeName(nsect->GetSectType());
			msg += "'";
			ml->AddMsg(msg);
			// we are now a CPM or DPM block
			/* FALLTHROUGH */
		    }

		    // DPM -> CPM
		    // DPM -> DPM
		    case VBT_DPM:
		    case VBT_CPM:
		    {
			// all is fine;
			break;
		    }
            case VBT_KA:
		    {
                VectorInfo* vi = vb->GetVectorInfo(vb->NumVectors() - 1);
                if (vi->m_opCodeType != OPCODE_HALT && vi->m_opCodeType != OPCODE_KA) {
                    VectorExtInfo* evi = vb->GetExtVectorInfo(vb->NumVectors() - 1);
                    NewErrorMsg(msg, "last opcode before keep alive block must be either \"stop\" or \"ka\".");
                    msg -= "' ";
                    msg -= evi->m_lineNum;
                    msg -= "line: '";

                    if (fileName) {
                        msg -= "' ";
                        msg -= fileName;
                        msg -= "file: '";
                    }

                    AddMsgType(msg);
                    ml->AddMsg(msg);
                }
                break;
		    }
		    // DPM -> unknown
		    default:
		    {
			assert(0);
		    }
		    } // switch (nsect->GetSectType())
		    break;
		}   // end case sect == VBT_DPM

		case VBT_CPMO:
		case VBT_DPMO:
		{
		    // is followed by ...

		    switch (nsect->GetSectType())
		    {
			// CPMO | DPMO -> CPM
			// CPMO | DPMO -> DPM
		    case VBT_DPM:
		    {
			// this is not okay
			// generate error

			NewErrorMsg(msg, "vector block '");
			AddMsgType(msg);
			const char *name = nsect->Name();
			if (!name || !*name)
			{
			    name = Sect::GetSectTypeName(nsect->GetSectType());
			}
			msg += name;
			msg += "' at offset ";
			msg += nvb->BaseOffset();
			msg += " can not follow a '";
			msg += Sect::GetSectTypeName(sect->GetSectType());
			msg += "' block";
			ml->AddMsg(msg);
			break;
		    }
		    // CMPO | DPMO -> CMPO | DPMO | KA
		    case VBT_CPMO:
		    case VBT_DPMO:
		    case VBT_KA:
		    {
			// no problems
			break;
		    }
		    default:
		    {
			assert(0);
		    }
		    } // switch (nsect->GetSectType())
		    break;
		}   // end case sect == VBT_CMPO || VBT_DPMO

		case VBT_KA:
		{
            // is followed by ...
            if (nsect->GetSectType() != VBT_KA) {
    		    // can not be followed by anything except another keep alive block!
    		    // this is do to the way vector offset are calculated (GAA 10/12/05: ??? not aware of vector offset issues)
		    // ka messes up vector offset calculations

		    NewErrorMsg(msg, "nothing can follow a keep alive block");
		    AddMsgType(msg);
		    const char *name = nsect->Name();
    		    if (!name || !*name) {
			name = Sect::GetSectTypeName(nsect->GetSectType());
		    }
		    msg += " - vector block '";
		    msg += name;
		    msg += "' at offset ";
		    msg += nvb->BaseOffset();
		    msg += " can not follow a '";
		    msg += Sect::GetSectTypeName(sect->GetSectType());
		    msg += "' block";
		    ml->AddMsg(msg);
            }
		    break;
		}   // end case sect == VBT_KA

		default:
		{
		    // not a valid LTXFX_DD1 type!
		    assert(0);
		}
		} // switch (sect->GetSectType())
	    } // if (nvb)

	    vb = nvb;

	} // while (vb)

    vb = m_vectorBlock;
    while(vb) {
        vb->UpdateCycleCount();
        vb = (VectorBlock*) vb->Next();
    }

    } // if LTXFX_DD1
}

void Pattern::ValidateLocalLabels   (SourceFile *sf, MsgList *ml)
{
    const VectorLabel *vl;
    vl = FirstVectorLabel();
    while(vl)
    {
        if (!vl->IsDefined() && vl->IsLocal()) {
            NewErrorMsg(msg, "undefined local label '");
            if (sf && sf->FileName() && *(sf->FileName())) {                             
                msg -= "' ";
                msg -= sf->FileName();    
                msg -= "file: '";         
            }
            msg += vl->Name();
            msg += "'";
            AddMsgType(msg);
            ml->AddMsg(msg);
        }
        vl = (const VectorLabel*) vl->Next();
    }
}

void Pattern::ValidatePatternSize   (MsgList *ml)
{
    VectorBlock *vb  = m_vectorBlock;
    bool hadCPMBGBlock = false;
    unsigned int shortMemorySize = 0;
    unsigned int longMemorySize = 0;
    unsigned int unknownMemorySize = 0;

    while(vb)
    {
        switch(vb->Type())
        {
        case VBT_CPM:
        case VBT_SVM:
        case VBT_CPMO:
            shortMemorySize += vb->NumVectors();
            hadCPMBGBlock = false;
            break;
        case VBT_CPMBG:
            hadCPMBGBlock = true;
            shortMemorySize += vb->NumVectors();
            break;
        case VBT_DPM:
            longMemorySize += vb->NumVectors();
            if (!hadCPMBGBlock) 
                // account for background vectors
                shortMemorySize += ((vb->NumVectors() / 1024 / 64) + 1);
            break;
        case VBT_LVM:
            longMemorySize += vb->NumVectors();
            shortMemorySize++;
            break;
        case VBT_DPMO:
        case VBT_KA:
            longMemorySize += vb->NumVectors();
            break;
        case VBT_NOTSET:
            unknownMemorySize += vb->NumVectors();
            break;
        default:
            ;
        }
        vb = (VectorBlock *)vb->Next();
    }

    if (shortMemorySize > DDType::GetShortMemorySize()){
        NewWarningMsg(msg, "pattern too large to fit in ");
        AddMsgType(msg);
		msg += DDType::GetShortMemoryName();
        msg += " memory - ";
        msg += shortMemorySize;
        msg += " vectors requested, available memory size is ";
        msg += DDType::GetShortMemorySize();
        msg += " vectors.";
        ml->AddMsg(msg);
    } else if (longMemorySize > DDType::GetLongMemorySize()){
        NewWarningMsg(msg, "pattern too large to fit in ");
        AddMsgType(msg);
		msg += DDType::GetLongMemoryName();
        msg += " memory - ";
        msg += longMemorySize;
        msg += " vectors requested, available memory size is ";
        msg += DDType::GetLongMemorySize();
        msg += " vectors.";
        ml->AddMsg(msg);
    } else if (longMemorySize + shortMemorySize + unknownMemorySize > DDType::GetLongMemorySize() + DDType::GetShortMemorySize()) {
        NewWarningMsg(msg, "pattern too large to fit in");
        AddMsgType(msg);
        msg += " memory - ";
        msg += longMemorySize + shortMemorySize + unknownMemorySize;
        msg += " vectors requested, total available memory is ";
        msg += DDType::GetShortMemorySize() + DDType::GetLongMemorySize();
        msg += " vectors.";
        ml->AddMsg(msg);
    }
}

const PatternHeader *
Pattern::GetPatternHeader(void) const
{
    return &m_patternHeader;
}

void 
Pattern::Blank(void)
{
    // delete anything that may have a reference to PatternHeader first

    if (m_vectorBlock)
    {
    	VectorBlock *vb = m_vectorBlock;
    	while(vb)
    	{
    	    VectorBlock *nvb = (VectorBlock *)vb->Next();
    	    delete vb;
    	    vb = nvb;
    	}
    	m_vectorBlock = (VectorBlock          * )0;
    }
	
    if (m_scanPatternList)
    {
    	delete m_scanPatternList;
    	m_scanPatternList = (ScanPatternList *)0;
    }

    // okay clean up everything else

    if (m_ptdiList)
    {
    	delete m_ptdiList;
    	m_ptdiList = (PTDIList        * )0;
    	m_ptdi     = (PTDI            * )0;
    }
	
    if (m_patternInfo)
    {
    	delete m_patternInfo;
    	m_patternInfo = (PatternInfo *)0;
    }
	
    if (m_channelMapList)
    {
    	delete m_channelMapList;
    	m_channelMapList = (ChannelMapList  * )0;
    }
	
    if (m_vectorLabelList)
    {
    	delete m_vectorLabelList;
    	m_vectorLabelList = (VectorLabelList * )0;
    }
	
    if (m_timingSetList)
    {
    	delete m_timingSetList;
    	m_timingSetList = (TimingSetList   * )0;
    }
	
    if (m_waveTypeList)
    {
    	delete m_waveTypeList;
    	m_waveTypeList = (WaveTypeList *)0;
    }

    if (m_waveFormList)
    {
    	delete m_waveFormList;
    	m_waveFormList = (WaveFormList *)0;
    }

    if (m_execMode) {
        delete m_execMode;
        m_execMode = (PatternExecMode *) 0;
    }

    if (m_patternLabel)
    {
    	delete m_patternLabel;
    	m_patternLabel = (PatternLabel    * )0;
    }

	if (m_lsmData) {
		delete m_lsmData;
		m_lsmData = (LowSpeedModeData*) 0;
	}
	
    m_ptdiList        = new PTDIList;
    PTDI ptdi;
    m_ptdi            = (PTDI *)m_ptdiList->AddPTDI(ptdi);
	
    m_patternInfo     = new PatternInfo;
    m_channelMapList  = new ChannelMapList;
    m_vectorLabelList = new VectorLabelList;
    m_timingSetList   = new TimingSetList;
    m_waveTypeList    = new WaveTypeList;
    m_waveFormList    = new WaveFormList;
    m_execMode        = new PatternExecMode();
    m_patternLabel    = new PatternLabel("APattern", *m_channelMapList);
	m_lsmData = new LowSpeedModeData;
	
    // setup pattern header
    m_patternHeader.SetPTDI           (m_ptdi);
    m_patternHeader.SetPatternInfo    (m_patternInfo);
    m_patternHeader.SetChannelMapList (m_channelMapList);
    m_patternHeader.SetVectorLabelList(m_vectorLabelList);
    m_patternHeader.SetTimingSetList  (m_timingSetList);
    m_patternHeader.SetWaveTypeList   (m_waveTypeList);
    m_patternHeader.SetWaveFormList   (m_waveFormList);
    m_patternHeader.SetExecMode       (m_execMode);
    m_patternHeader.SetPatternLabel   (m_patternLabel);

    m_vectorBlock     = new VectorBlock(GetPatternHeader());
    m_scanPatternList = new ScanPatternList;
	
    UpdatePatternInfo();
}


#ifdef TEST_Pattern

int
main(int argc, char **argv)
{
    char *lines1[] = 
    {
	{ ".chmap Data    = {1..8}"                 },
	{ ".chmap Address = {9..16}"                },
	{ ".chmap IO      = {17}"                   },
	{ ".extern begin"                           },
	{ ".pattern VectorDataTest1 Data Address IO" },
	{ "begin:"                                  },
	{ "       lcnt 10          Cx5  Dx5     T A1=shift"  }, //0;
	{ "                        Cx5  Dx5     S"  }, //1;
	{ "       jmp end          Cx5  Dx5     S"  }, //2;
	{ "end:"                                    }, 
	{ "endl:  endl begin       CxA  DxA     1"  }, //3;
	{ ".scan scan1"},
	{ " 1 2 3 4" },
	{ "10HL" },
	{" - - - -" },
	{ "MVT0" },
	{ ".scan scan2" },
	{ " 1 2 3 4" },
	{ "10HL" },
	{ " - - - -" },
	{ "MVT0" },
	{ (char *)0 },
    };
	
    char *lines2[] = 
    {
	{ ".chmap Data    = {1..8}"                 },
	{ ".chmap Address = {9..16}"                },
	{ ".chmap IO      = {17}"                   },
	{ ".extern begin"                           },
	{ ".pattern VectorDataTest2 Data Address IO" },     // after Link;
	{ "       nop              Cx5  Dx5     T"  }, //0; //4;
	{ "                        Cx5  Dx5     S"  }, //1; //5;
	{ "       jmp end          Cx5  Dx5     S"  }, //2; //6;
	{ "end:"                                    }, 
	{ "       cjmp C1 begin    CxA  DxA     1"  }, //3; //7;
	{ "       halt             Dx0  Dx0     0 A1=HOLD"  }, //4; //8;
	{ (char *)0 },
    };
	
    SourceFile    sf1;
    SourceFile    sf2;
	
    unsigned int line;
	
    for (line = 0; lines1[line]; line++)
    {
	sf1.AddSourceLine(lines1[line], line+1);
    }
    for (line = 0; lines2[line]; line++)
    {
	sf2.AddSourceLine(lines2[line], line+1);
    }
	
    MsgList ml;
	
    const NumericArg  *na;
    const VectorLabel *vl;
	
    
    //************
    //************
    //************
	
    Pattern p1(&sf1, "", false, &ml);
	
    if (ml.NumMsgs(MSG_ERROR | MSG_FATAL))                   return 1;
    if (p1.NumVectors() != 4)           return 1;
	
    Vector v = p1.GetAtVector(0);
    if ( v.RefCount() != 1)             return 1;
    if ( v != NUMERICARG_ABSNUMBER)     return 1;
	
    v = p1.GetAtVector(1);
    if ( v.RefCount() != 0)             return 1;
    if ( v != NUMERICARG_NONE)          return 1;
	
    v = p1.GetAtVector(2);
    if ( v.RefCount() != 0)             return 1;
    if ( v != NUMERICARG_VECTORLABEL)   return 1;
    na = v.GetNumericArg();
    if (!na)                            return 1;
	
    v = p1.GetAtVector(3);
    if ( v.RefCount() != 1)             return 1;
    if ( v != NUMERICARG_VECTORLABEL)   return 1;
    na = v.GetNumericArg();
    if (!na)                             return 1;
	
    if ( p1.NumVectorLabels() != 6)      return 1;
	
    vl = p1.FindVectorLabel("begin");
    if (!vl->IsDefined())                return 1;
    if ( vl->Offset() != 0)              return 1;
	
    vl = p1.FindVectorLabel("VECTORDATATEST1");
    if (!vl)                             return 1;
    if (!vl->IsDefined())                return 1;
    if ( vl->Offset() != 0)              return 1;
	
    vl = p1.FindVectorLabel("VECTORDATATEST1/END");
    if (!vl)                             return 1;
    if (!vl->IsDefined())                return 1;
    if ( vl->Offset() != 3)              return 1;
    
    vl = p1.FindVectorLabel("VECTORDATATEST1/ENDL");
    if (!vl)                             return 1;
    if (!vl->IsDefined())                return 1;
    if ( vl->Offset() != 3)              return 1;
	
    
    //************
    //************
    //************
    p1.UpdatePatternInfo();
    const VectorBlock *vbO = p1.GetFirstVectorBlock ();
	
    Pattern *patternN = new Pattern (p1);
    const VectorBlock *vbN = patternN->GetFirstVectorBlock ();
	
    assert(vbO && vbN);
    assert(*vbO == *vbN);
    assert(vbO->NumVectors() != 0);
    assert(vbN->NumVectors() != 0);
	
    delete patternN;
	
    //************
    //************
    //************
	
    Pattern p2(&sf2, "", false, &ml);
	
    if (ml.NumMsgs(MSG_ERROR | MSG_FATAL))                    return 1;
    if (p2.NumVectors() != 5)            return 1;
	
    v = p2.GetAtVector(0);
    if ( v.RefCount() != 0)             return 1;
    if ( v != NUMERICARG_NONE)           return 1;
	
    v = p2.GetAtVector(1);
    if ( v.RefCount() != 0)             return 1;
    if ( v != NUMERICARG_NONE)           return 1;
	
    v = p2.GetAtVector(2);
    if ( v.RefCount() != 0)             return 1;
    if ( v != NUMERICARG_VECTORLABEL)   return 1;
    na = v.GetNumericArg();
    if (!na)                             return 1;
	
    v = p2.GetAtVector(3);
    if ( v.RefCount() != 1)             return 1;
    if ( v != NUMERICARG_VECTORLABEL)    return 1;
    na = v.GetNumericArg();
    if (!na)                             return 1;
	
    v = p2.GetAtVector(4);
    if ( v.RefCount() != 0)             return 1;
    if ( v != NUMERICARG_NONE)           return 1;
	
    if ( p2.NumVectorLabels() != 3)      return 1;
	
    vl = p2.FindVectorLabel("begin");
    if (!vl)                             return 1;
    if ( vl->IsDefined())                return 1;
	
    vl = p2.FindVectorLabel("VECTORDATATEST2");
    if (!vl)                             return 1;
    if (!vl->IsDefined())                return 1;
    if ( vl->Offset() != 0)              return 1;
	
    vl = p2.FindVectorLabel("VECTORDATATEST2/END");
    if (!vl)                             return 1;
    if (!vl->IsDefined())                return 1;
    if ( vl->Offset() != 3)              return 1;
    
    //************
    //************
    //************
	
    p1.Link(&p2, &ml);
    if (ml.NumMsgs(MSG_ERROR | MSG_FATAL))                    return 1;
    if (p1.NumVectors() != 9)            return 1;
	
    v = p1.GetAtVector(0);
    if ( v.RefCount() != 1)             return 1;
    if ( v != NUMERICARG_ABSNUMBER)      return 1;
	
    v = p1.GetAtVector(1);
    if ( v.RefCount() != 0)             return 1;
    if ( v != NUMERICARG_NONE)           return 1;
	
    v = p1.GetAtVector(2);
    if ( v.RefCount() != 0)             return 1;
    if ( v != NUMERICARG_VECTORLABEL)      return 1;
    na = v.GetNumericArg();
    if (!na)                             return 1;
	
    v = p1.GetAtVector(3);
    if ( v.RefCount() != 1)             return 1;
    if ( v != NUMERICARG_VECTORLABEL)      return 1;
    na = v.GetNumericArg();
    if (!na)                             return 1;
	
    v = p1.GetAtVector(0+4);
    if ( v.RefCount() != 0)             return 1;
    if ( v != NUMERICARG_NONE)           return 1;
	
    v = p1.GetAtVector(1+4);
    if ( v.RefCount() != 0)             return 1;
    if ( v != NUMERICARG_NONE)           return 1;
	
    v = p1.GetAtVector(2+4);
    if ( v.RefCount() != 0)             return 1;
    if ( v != NUMERICARG_VECTORLABEL)      return 1;
    na = v.GetNumericArg();
    if (!na)                             return 1;
	
    v = p1.GetAtVector(3+4);
    if ( v.RefCount() != 1)             return 1;
    if ( v != NUMERICARG_VECTORLABEL)      return 1;
    na = v.GetNumericArg();
    if (!na)                             return 1;
	
    v = p1.GetAtVector(4+4);
    if ( v.RefCount() != 0)             return 1;
    if ( v != NUMERICARG_NONE)           return 1;
	
    if ( p1.NumVectorLabels() != 8)      return 1;
	
    vl = p1.FindVectorLabel("begin");
    if (!vl)                             return 1;
    if (!vl->IsDefined())                return 1;
    if ( vl->Offset() != 0)              return 1;
	
    vl = p1.FindVectorLabel("VECTORDATATEST1");
    if (!vl)                             return 1;
    if (!vl->IsDefined())                return 1;
    if ( vl->Offset() != 0)              return 1;
	
    vl = p1.FindVectorLabel("VECTORDATATEST1/END");
    if (!vl)                             return 1;
    if (!vl->IsDefined())                return 1;
    if ( vl->Offset() != 3)              return 1;
    
    vl = p1.FindVectorLabel("VECTORDATATEST1/ENDL");
    if (!vl)                             return 1;
    if (!vl->IsDefined())                return 1;
    if ( vl->Offset() != 3)              return 1;
	
    vl = p1.FindVectorLabel("VECTORDATATEST2/END");
    if (!vl)                             return 1;
    if (!vl->IsDefined())                return 1;
    if ( vl->Offset() != 4+3)            return 1;
	
    vl = p1.FindVectorLabel("VECTORDATATEST2");
    if (!vl)                             return 1;
    if (!vl->IsDefined())                return 1;
    if ( vl->Offset() != 4)              return 1;
    
    //************
    //************
    //************
	
    char *fileName  = "Pattern.dat";
    char *asciiFile = "Pattern.txt";
	
    ofstream bout(fileName, ios::out | ios::binary);
    if (!bout)
    {
	cout << "File '" << fileName << "' could not be opened\n";
	return 1;
    }
	
    p1.WriteBinary(&bout);
    bout.close();
	
    ifstream bin(fileName, ios::in | ios::binary);
    if (!bin)
    {
	cout << "File '" << fileName << "' could not be opened\n";
	return 1;
    }
	
    Pattern *p3;
	
    p3 = new Pattern(&bin, &ml);
    bin.close();
	
    if (ml.NumMsgs(MSG_ERROR | MSG_FATAL) != 0) return 1;
    if (p1 != *p3)         return 1;
	
#ifdef LINK_FIXED
    if (p3->NumVectors() != 9)            return 1;
	
    v = p3->GetAtVector(0);
    if ( v.RefCount() != 1)             return 1;
    if ( v != NUMERICARG_ABSNUMBER)      return 1;
	
    v = p3->GetAtVector(1);
    if ( v.RefCount() != 0)             return 1;
    if ( v != NUMERICARG_NONE)           return 1;
	
    v = p3->GetAtVector(2);
    if ( v.RefCount() != 0)             return 1;
    if ( v != NUMERICARG_VECTORLABEL)      return 1;
    na = v.GetNumericArg();
    if (!na)                             return 1;
	
    v = p3->GetAtVector(3);
    if ( v.RefCount() != 1)             return 1;
    if ( v != NUMERICARG_VECTORLABEL)      return 1;
    na = v.GetNumericArg();
    if (!na)                             return 1;
	
    v = p3->GetAtVector(0+4);
    if ( v.RefCount() != 0)             return 1;
    if ( v != NUMERICARG_NONE)           return 1;
	
    v = p3->GetAtVector(1+4);
    if ( v.RefCount() != 0)             return 1;
    if ( v != NUMERICARG_NONE)           return 1;
	
    v = p3->GetAtVector(2+4);
    if ( v.RefCount() != 0)             return 1;
    if ( v != NUMERICARG_VECTORLABEL)      return 1;
    na = v.GetNumericArg();
    if (!na)                             return 1;
	
    v = p3->GetAtVector(3+4);
    if ( v.RefCount() != 1)             return 1;
    if ( v != NUMERICARG_VECTORLABEL)      return 1;
    na = v.GetNumericArg();
    if (!na)                             return 1;
	
    v = p3->GetAtVector(4+4);
    if ( v.RefCount() != 0)             return 1;
    if ( v != NUMERICARG_NONE)           return 1;
	
    if ( p3->NumVectorLabels() != 8)      return 1;
	
    vl = p3->FindVectorLabel("begin");
    if (!vl)                             return 1;
    if (!vl->IsDefined())                return 1;
    if ( vl->Offset() != 0)              return 1;
	
    vl = p3->FindVectorLabel("VECTORDATATEST1");
    if (!vl)                             return 1;
    if (!vl->IsDefined())                return 1;
    if ( vl->Offset() != 0)              return 1;
	
    vl = p3->FindVectorLabel("VECTORDATATEST1/END");
    if (!vl)                             return 1;
    if (!vl->IsDefined())                return 1;
    if ( vl->Offset() != 3)              return 1;
    
    vl = p3->FindVectorLabel("VECTORDATATEST1/ENDL");
    if (!vl)                             return 1;
    if (!vl->IsDefined())                return 1;
    if ( vl->Offset() != 3)              return 1;
	
    vl = p3->FindVectorLabel("VECTORDATATEST2/END");
    if (!vl)                             return 1;
    if (!vl->IsDefined())                return 1;
    if ( vl->Offset() != 4+3)            return 1;
	
    vl = p3->FindVectorLabel("VECTORDATATEST2");
    if (!vl)                             return 1;
    if (!vl->IsDefined())                return 1;
    if ( vl->Offset() != 4)              return 1;
#endif
	
    ofstream aout(asciiFile, ios::out | ios::binary);
    if (!aout)
    {
	cout << "File '" << asciiFile << "' could not be opened\n";
	return 1;
    }
	
    p1.WriteASCII(&aout);
    p3->WriteASCII(&aout);
	
    aout.close();
	
    delete p3;
    return 0;
}


#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-basic-offset: 4
 * End:
 */

