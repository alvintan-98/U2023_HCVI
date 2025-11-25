//
// created by tasatrya, 11/19/2013, SPR143462
//

#include <string.h>
#include <regex.h>

#include "findTestGroupSubFlow.h"
#include "bfWindow.hxx"
#include <FlowSheet.hxx>
#include <CalibrationSheet.hxx>
#include <SpecSheet.hxx>
#include <include/regex.h>

#include "4gl/privacy_wrappers/Wrap_EVO_SubFlow.h"

extern bfWindow* graphicsObj;
extern int_resource *ViewState;

extern EVO_SubFlow *get_selected_subflow();
extern EVO_Flow *get_selected_flow();
extern bfNode *get_known_flownode();
extern void establish_context ( char *new_name );
extern void pan_to ( int xposition, int yposition );

extern SpreadSheet* spreadsheet;
extern ResultsSheet* resultsheet;
extern CalibrationSheet* calsheet;
extern SpecSheet* specsheet;

#define PORT_SHEET_INDENT	2
#define RESULT_SHEET_INDENT	1
#define CAL_SHEET_INDENT	1
#define SPEC_SHEET_INDENT	1

FindTestGroupSubFlow::FindTestGroupSubFlow() :
	 searchForward(true)
	,searchCurrentSubFlow(true)
	,searchCurrentFlow(false)
	,searchTestProgram(false)
	,searchWholeWord(false)

// SPR151543, tasatrya, 1/24/2014
	,searchWrap(false)

	,searchRegExpr(false)
	,findString(NULL)
	,firstPosPassed(false)
	,lastSubFlow(false)
	,passCheckLimits(true)
	,view(-1)
	,found(false)
	,wrapSearchFoundOnce(false)

// SPR151543, tasatrya, 1/24/2014
	,currentFlowNode(NULL)
	,currentSubFlows(NULL)

// privacy settings update (Bronze project)
	,subFlowIsPrivate(false)
{
	subFlowPath[0] = NULL;
	if (searchForward)
	{
		posEntryPoint = (int)EVOF_ON_START;
	}
	else
	{
		posEntryPoint = (int)EVOF_USR_DEF_9;
	}
}

FindTestGroupSubFlow::~FindTestGroupSubFlow()
{
    if (findString)
        delete findString;
	ClearSubFlowsArray();
}

void FindTestGroupSubFlow::SetForward(bool forward)
{
	if (searchForward != forward)
	{
		wrapSearchFoundOnce = false;
		currentSubFlows = NULL;
		currentFlowNode = NULL;
		searchForward = forward;
		firstPosPassed = false;
		XtSetSensitive(XmSelectionBoxGetChild(findTestGroupSubFlowSelectionBox, XmDIALOG_APPLY_BUTTON), IsValidSearchObject()); 
		findAllowed = true;
		CheckFindBtnSensitive();
		SetStatusText("");
		InitIterator();
	}
}

void FindTestGroupSubFlow::SetCurrentSubFlow(bool currentSubFlow)
{
	if (searchCurrentSubFlow != currentSubFlow)
	{
		wrapSearchFoundOnce = false;
		currentSubFlows = NULL;
		currentFlowNode = NULL;
		searchCurrentSubFlow = currentSubFlow;
		if (searchCurrentSubFlow)
		{
			LoadAllSubFlows();
			RefreshFindTestGroupSubFlow();
			InitIterator();
		}
	}
}

void FindTestGroupSubFlow::SetCurrentFlow(bool currentFlow)
{
	if (searchCurrentFlow != currentFlow)
	{
		wrapSearchFoundOnce = false;
		currentSubFlows = NULL;
		currentFlowNode = NULL;
		searchCurrentFlow = currentFlow;
		if (searchCurrentFlow)
		{
			LoadAllSubFlows();
			RefreshFindTestGroupSubFlow();
			InitIterator();
		}
	}
}

void FindTestGroupSubFlow::SetTestProgram(bool testProgram)
{
	if (searchTestProgram != testProgram)
	{
		wrapSearchFoundOnce = false;
		currentSubFlows = NULL;
		currentFlowNode = NULL;
		searchTestProgram = testProgram;
		if (searchTestProgram)
		{
			LoadAllSubFlows();
			RefreshFindTestGroupSubFlow();
			InitIterator();
		}
	}
}

void FindTestGroupSubFlow::SetWholeWord(bool wholeWord)
{
	searchWholeWord = wholeWord;
	wrapSearchFoundOnce = false;
	currentSubFlows = NULL;
	currentFlowNode = NULL;
}
// SPR151543, tasatrya, 1/24/2014
void FindTestGroupSubFlow::SetWrap(bool wrap)
{
	searchWrap = wrap;
	wrapSearchFoundOnce = false;
	if (searchWrap)
	{
		// tasatrya, SPR153579, 08/05/2015
		if (!TestProgSubFlowsArray.empty() && !searchCurrentSubFlow && currentSubFlows == NULL)
		{
			currentSubFlows = *m_itSubFlows;
		}

		XtSetSensitive(XmSelectionBoxGetChild(findTestGroupSubFlowSelectionBox, XmDIALOG_APPLY_BUTTON), IsValidSearchObject()); 
		XtSetSensitive(findTGSF_ForwardButton, true);
		XtSetSensitive(findTGSF_BackwardButton, true);
		SetStatusText("");
	}
	else
	{
		currentSubFlows = NULL;
		currentFlowNode = NULL;
		if (!searchCurrentSubFlow)
		{
			bool bFlowLimits = GetFlowLimits();
			if (lastSubFlow || !bFlowLimits)
			{
				lastSubFlow = false;
				if (searchForward)
				{
					SetStatusText("Search reached the end.");

					SetSens(false, true, false);
				}
				else
				{
					SetStatusText("Search reached the start.");

					SetSens(true, false, false);
				}
			}
		}
		CheckLimits();
	}
}

EVO_SubFlow* FindTestGroupSubFlow::GetFirstEntryPoint(EVO_Flow* pFlow)
{
	SharedMemory::lock shmLock;

	EVO_SubFlow *pTmpSubFlow = NULL;

	int starte = (int)EVOF_ON_START;
	int stope = (int)EVOF_USR_DEF_9;

	for ( int i = starte; i <= stope; i++ )
	{
		pTmpSubFlow = pFlow->GetEntryPoint((evo_flow_entry_point)i);
		if (pTmpSubFlow)
		{
			posEntryPoint = i;
			return pTmpSubFlow;
		}
	}
	return NULL;
}

EVO_SubFlow* FindTestGroupSubFlow::GetNextEntryPoint(EVO_Flow* pFlow)
{
	SharedMemory::lock shmLock;

	EVO_SubFlow *pTmpSubFlow = NULL;

	int starte = (int)EVOF_ON_START;
	int stope = (int)EVOF_USR_DEF_9;

	for ( int i = starte; i <= stope; i++ )
	{
		pTmpSubFlow = pFlow->GetEntryPoint((evo_flow_entry_point)i);

		if (pTmpSubFlow && i > posEntryPoint)
		{
			posEntryPoint = i;
			return pTmpSubFlow;
		}
	}
	return NULL;
}


void FindTestGroupSubFlow::SetFindString(const char* findStr)
{
	if (!findStr || findStr[0] == '\0')
		return;

	if (findString)
	{
		if (strcasecmp(findStr, findString) != 0)
		{
			// the find string has been changed
			// delete the old one and save the new
			if (findString)
				delete findString;
		}
		else
			return;
	}

	wrapSearchFoundOnce = false;
	currentSubFlows = NULL;
	currentFlowNode = NULL;

	int len = strlen(findStr) + 1;
	findString = new char[len];
	memmove(findString, findStr, len);

	XmTextFieldSetString (findTGSF_FindString, findString);

	//SPR152704 04.04.2014 Lidia
	SetStatusText("");
	RemoveSelections();
	RefreshFindTestGroupSubFlow();
}

bfNode* FindTestGroupSubFlow::GetBfNode()
{
	bfNode* node;
	int i = 0;
	while (true)
	{
		node = graphicsObj->getNodeFromIndex(i++);
		if (!node) break;
		if ((*m_itFlowNodes) == node->flownode())
			return node;
	}
	return NULL;
}

void FindTestGroupSubFlow::GetFindString()
{
	char findStr[128] = {'\0'};
	int fromRow = 0;
	int fromCol = 0;
	int toRow = 0;
	int toCol = 0;

	SharedMemory::lock shmLock;

	int view = ViewState->GetValue();
	switch ( view )
	{   
		case GRAPHICS_FRAME:
		{
			bfNode* node = get_known_flownode();
			if (node)
			  strcpy(findStr, EV_NS(GetName(node->flownode())));
		}
		break;
	case PORT_FRAME:
		{
			if (spreadsheet->SelectedCells(fromRow, fromCol, toRow, toCol))
			{
				strcpy(findStr, spreadsheet->GetFlowNodeName(fromRow - PORT_SHEET_INDENT));
			}
		}
		break;
	case RESULTS_FRAME:
		{
			if (resultsheet->SelectedCells(fromRow, fromCol, toRow, toCol))
			{
				strcpy(findStr, resultsheet->GetFlowNodeName(fromRow - RESULT_SHEET_INDENT));
			}
		}
		break;
	case CALIBRATION_FRAME:
		{
			if (calsheet->SelectedCells(fromRow, fromCol, toRow, toCol))
			{
				strcpy(findStr, calsheet->GetFlowNodeName(fromRow - CAL_SHEET_INDENT));
			}
		}
		break;
	case SPEC_FRAME:
		{
			if (specsheet->SelectedCells(fromRow, fromCol, toRow, toCol))
			{
				strcpy(findStr, specsheet->GetFlowNodeName(fromRow - SPEC_SHEET_INDENT));
			}
		}
		break;
	}
	SetFindString(findStr);
}

void FindTestGroupSubFlow::RefreshFindTestGroupSubFlow(bfNode* selNode, bool synch)
{
	if (synch)
	{
		SyncronizeViews();
	}
	LoadTestGroupSubFlow();
	if (!selNode)
	{
		selNode = get_known_flownode();
	}
	CheckLimits();
	if (selNode)
	{
		CheckLimits(false, selNode);
	}
	CheckFindBtnSensitive();
}

void FindTestGroupSubFlow::OnCloseDlg()
{
	SetForward(true);
	XmToggleButtonSetState(findTGSF_ForwardButton, true, false );
	XmToggleButtonSetState(findTGSF_BackwardButton, false, false );
}

void FindTestGroupSubFlow::LoadTestGroupSubFlow()
{
	FlowNodesArray.clear();
	LoadSubFlow(FlowNodesArray);
	InitIterator();
}

const char* FindTestGroupSubFlow::GetName(EVO_FlowNode* pFlowNode)
{
	bool subFlow = CheckForSubFlow(pFlowNode);
	bool testGroup = CheckForTestGroup(pFlowNode);
	const char* name = NULL;
	if (subFlow)
	{
		name = pFlowNode->GetExecuteObjName();
	}
	else if (testGroup)
	{
		name = pFlowNode->GetDisplayName();
	}
	return name;
}

void FindTestGroupSubFlow::LoadSubFlow(FNArray& arrContainer, EVO_SubFlow* pSubFlow)
{
	SharedMemory::lock shmLock;

	if (!pSubFlow)
	{
		pSubFlow = get_selected_subflow();
		if (!pSubFlow)
		{
			return;
		}
	}

	firstPosPassed = false;

	EVO_FlowNode *childSubFlow = NULL;
	const EVO_FlowNodeArray* childrenArray = pSubFlow->GetFlowNodeArray();
	int compareResult = 0;
	bool bContinue = false;
	//const char* szName;
	for (int k = 0; k < childrenArray->GetSize(); k++)
	{
		childSubFlow = pSubFlow->GetFlowNode(k);
		if (!childSubFlow)
		{
			continue;
		}
		bool subFlow = false;
		if (searchCurrentSubFlow)
		{
			subFlow = CheckForSubFlow(childSubFlow);
		}
		bool testGroup = CheckForTestGroup(childSubFlow);
		if (!subFlow && !testGroup)
		{
			continue;
		}
		//szName = GetName(childSubFlow);

		for (std::vector<EVO_FlowNode*>::iterator it = arrContainer.begin(); it != arrContainer.end(); it++)
		{
			compareResult = strcasecmp(EV_NS(GetName(childSubFlow)), EV_NS(GetName((*it))));
			if (compareResult < 0)
			{
				arrContainer.insert(it, childSubFlow);
				bContinue = true;
				break;
			}
			else if (compareResult == 0)
			{
				bContinue = true;
				break;
			}
		}
		if (bContinue)
			bContinue = false;
		else
		{
			arrContainer.push_back(childSubFlow);
		}
	}
}

void FindTestGroupSubFlow::InitIterator()
{
	bool NotInit = true;
	bfNode* node = get_known_flownode();
	if (node)
	{
		for (m_itFlowNodes = FlowNodesArray.begin(); m_itFlowNodes != FlowNodesArray.end(); m_itFlowNodes++)
		{
			node = GetBfNode();
			if (node && get_known_flownode() == node)
			{
				NotInit = false;
				break;
			}
		}
	}
	if (NotInit)
	{
		if (searchForward)
			m_itFlowNodes = FlowNodesArray.begin();
		else
			m_itFlowNodes = FlowNodesArray.end();
	}
	EVO_SubFlow* selectedSubFlow = get_selected_subflow();
	for (m_itSubFlows = TestProgSubFlowsArray.begin(); m_itSubFlows != TestProgSubFlowsArray.end(); m_itSubFlows++)
	{
		if ((*m_itSubFlows)->subFlow == selectedSubFlow)
		{
			break;
		}
	}
}

bool FindTestGroupSubFlow::CheckForSubFlow(EVO_FlowNode* pFlowNode)
{
	assert(pFlowNode);

    SharedMemory::lock shmLock;
    ev_type xtype = EV_NOTHING;
    BaseSymbol *object = pFlowNode->GetExecuteObj();
    if ( object )
        xtype = object->GetType();

	if (xtype == EV_SHARED_SUBFLOW || xtype == EV_SUBFLOW)
	{
		return true;
	}
	return false;
}

bool FindTestGroupSubFlow::CheckForTestGroup(EVO_FlowNode* pFlowNode)
{
	assert(pFlowNode);

    SharedMemory::lock shmLock;
    ev_type xtype = EV_NOTHING;
    BaseSymbol *object = pFlowNode->GetExecuteObj();
    if ( object )
        xtype = object->GetType();

    if (xtype == EV_UTEST || xtype == EV_CTEST || xtype == EV_ETEST)
	{
		return true;
	}
	return false;
}

void FindTestGroupSubFlow::ClearSubFlowsArray()
{
	for (std::vector<SubFlows*>::iterator it = TestProgSubFlowsArray.begin(); it != TestProgSubFlowsArray.end(); it++)
	{
		delete (*it);
	}
	TestProgSubFlowsArray.clear();
}

EVO_Flow* FindTestGroupSubFlow::GetParentFlow(EVO_SubFlow* subFlow)
{
	EVO_Flow* flow = GetFirstFlow();
	while (flow)
	{
		for (int j = 0; j < subFlow->NumAncestors(); j++)
		{
			if ((EVO_Flow*)subFlow->GetAncestor(j) == flow)
			{
				return flow;
			}
		}
		flow = GetNextFlow(flow);
	}
	return NULL;
}

void FindTestGroupSubFlow::LoadAllSubFlows()
{
	if (searchCurrentSubFlow)
	{
		return;
	}

	SharedMemory::lock shmLock;

	int num = TR_GetNumOfNames ( EV_SUBFLOW, NULL, NULL );

	char_list_xt* flowsList = new char_list_xt(0, OBJECT_NAME_LENGTH );	
	flowsList->grow_list ( num );

	char** list_ptr = flowsList->get_list();

	TR_GetDisplayNameList ( &list_ptr[0], num, OBJECT_NAME_LENGTH, EV_SUBFLOW );

	EVO_Flow* parentFlow = get_selected_flow();
	EVO_SubFlow* subFlow;

	ClearSubFlowsArray();

	for (int i = 0; i < num; i++)
	{
		char* str = flowsList->get_entry(i);
		subFlow = (EVO_SubFlow*)TR_FindDisplaySymbol(str, EV_SUBFLOW);

		if (subFlow)
		{
			parentFlow = GetParentFlow(subFlow);

			if (searchCurrentFlow)
			{
				if (parentFlow == get_selected_flow())
				{
					AddToSearchList(subFlow, parentFlow);
					RemoveFromSubFlowPath();
					continue;
				}
			}
			else
			{
				if (!parentFlow)
				{
					parentFlow = get_selected_flow();
				}
				AddToSearchList(subFlow, parentFlow);
				RemoveFromSubFlowPath();
			}
		}
	}                
	delete flowsList; 

	EVO_Flow* flow = GetFirstFlow();
	if (searchTestProgram)
	{
		while (flow)
		{
			CollectOtherSubFlows(flow);
			flow = GetNextFlow(flow);
		}
	}
	else if (searchCurrentFlow)
	{
		EVO_Flow* flow = get_selected_flow();
		if (flow)
		{
			CollectOtherSubFlows(flow);
		}
	}
}

void FindTestGroupSubFlow::AddSubFlowPath(EVO_SubFlow* pSF, char* pSFPath)
{
	int i = 0;
	while(true)
	{
		if (subFlowPath[i] == NULL)
		{
			if (i > 0 && subFlowPath[i - 1] == pSF)
			{
				break;
			}
			subFlowPath[i] = pSF;
			if (i > 0)
			{
				strcat(pSFPath, "->");
			}
			strcat(pSFPath, subFlowPath[i]->GetDisplayName());
			if (i < FLOW_STACK_DEPTH - 1)
			{
				subFlowPath[i + 1] = NULL;
			}
			break;
		}
		else
		{
			if (i > 0)
			{
				strcat(pSFPath, "->");
			}
			strcat(pSFPath, subFlowPath[i]->GetDisplayName());
		}
		i++;
	}
}

void FindTestGroupSubFlow::RemoveFromSubFlowPath()
{
	int i = 0;
	while(true)
	{
		if (subFlowPath[i] == NULL)
		{
			if (i > 0)
			{
				subFlowPath[i - 1] = NULL;
			}
			break;
		}
		i++;
	}
}

void FindTestGroupSubFlow::AddToSearchList(EVO_SubFlow* pSubFlow, EVO_Flow* flow)
{
	int compareResult = 0;

	for (std::vector<SubFlows*>::iterator it = TestProgSubFlowsArray.begin(); it != TestProgSubFlowsArray.end(); it++)
	{
		compareResult = strcasecmp(EV_NS(pSubFlow->GetDisplayName()), EV_NS((*it)->subFlow->GetDisplayName()));
		if (compareResult < 0)
		{
			char strpath[2048] = {0};
			AddSubFlowPath(pSubFlow, strpath);

			SubFlows* pSubFlows = new SubFlows;
			pSubFlows->subFlow = pSubFlow;
			pSubFlows->flow = flow;
			strcpy(pSubFlows->path, strpath);
			TestProgSubFlowsArray.insert(it, pSubFlows);
			return;
		}
		else if (compareResult == 0)
		{
			return;
		}
	}
	char strpath[2048] = {0};
	AddSubFlowPath(pSubFlow, strpath);

	SubFlows* pSubFlows = new SubFlows;
	pSubFlows->subFlow = pSubFlow;
	pSubFlows->flow = flow;
	strcpy(pSubFlows->path, strpath);
	TestProgSubFlowsArray.push_back(pSubFlows);
}

void FindTestGroupSubFlow::CollectOtherSubFlows(EVO_Flow* flow)
{
	EVO_SubFlow* entryPt = GetFirstEntryPoint(flow);

	while (true)
	{
		if (entryPt)
		{
			CollectChildSubFlow(entryPt, flow);
		}
		else
		{
			break;
		}
		entryPt = GetNextEntryPoint(flow);
	}
}

void FindTestGroupSubFlow::CollectChildSubFlow(EVO_SubFlow* flowNode, EVO_Flow* flow)
{
	EVO_FlowNode *childSubFlow = NULL;
	const char* szName;
	const EVO_FlowNodeArray* childrenArray = flowNode->GetFlowNodeArray();
	for (int k = 0; k < childrenArray->GetSize(); k++)
	{
		childSubFlow = flowNode->GetFlowNode(k);
		if (!childSubFlow)
		{
			continue;
		}
		if (CheckForSubFlow(childSubFlow))
		{
			szName = childSubFlow->GetExecuteObjName();
			EVO_SubFlow *xsub = establish_subflow (szName);
			AddToSearchList(xsub, flow);
			CollectChildSubFlow(xsub, flow);
			RemoveFromSubFlowPath();
		}
	}
}

void FindTestGroupSubFlow::Find()
{
	if (findString == NULL || findString[0] == '\0')
	{
		SetStatusText("The find string is not specified.");
		return;
	}
	if (subFlowIsPrivate)
	{
        subFlowIsPrivate = false;
        return;
	}
	SharedMemory::lock shmLock;

	if (searchWrap && !searchCurrentSubFlow && currentSubFlows == NULL)
	{
		currentSubFlows = *m_itSubFlows;
	}
	bool bFlowLimits = false;
	bool bInLimits = IsInLimits();
	bool bFindResult = false;
	bool checkLim = CheckLimits();
	if (bInLimits)
	{
		bFindResult = FindCurrentSubFlow();
		if (!found)
		{
			bFindResult = false;
			//SPR152704 04.04.2013 Lidia
			if (searchWrap && FlowNodesArray.size() == 1 && firstPosPassed)
			{
				SetStatusText("The string was not found.");
				SetSens(!searchForward, searchForward, false);
				return;
			}
			PressFindButton();
		}
		else
		{
			//SPR152704 04.04.2013 Lidia
			if (searchWrap && firstPosPassed)
			{
				SetStatusText("");
				
			}

			// SPR151543, tasatrya, 1/24/2014
			if (searchWrap && !searchCurrentSubFlow)
			{
				currentSubFlows = NULL;
			}
			found = false;
		}
	}
	if (!bInLimits || bFindResult)
	{
		if (searchCurrentFlow || searchTestProgram)
		{
			bFlowLimits = GetFlowLimits();
			if (!lastSubFlow && bFlowLimits)
			{
				if (searchForward)
				{
					// SPR151543, tasatrya, 1/24/2014
					if (searchWrap && !searchCurrentSubFlow && m_itSubFlows == TestProgSubFlowsArray.end() - 1)
					{
						m_itSubFlows = TestProgSubFlowsArray.begin();
					}
					else
					{
						m_itSubFlows++;
					}
				}
				else
				{
					// SPR151543, tasatrya, 1/24/2014
					if (searchWrap && !searchCurrentSubFlow && m_itSubFlows == TestProgSubFlowsArray.begin())
					{
						m_itSubFlows = TestProgSubFlowsArray.end() - 1;
					}
					else
					{
						m_itSubFlows--;
					}
				}
				while (true)
				{
					bFlowLimits = GetFlowLimits();

					bool bQuickResult = QuickFindCurrentSubFlow();
					if (bQuickResult)
					{
// backtrace button
						std::vector <SubFlows*>::iterator m_TmpIt = m_itSubFlows;
						if (get_selected_flow() != (*m_itSubFlows)->flow)
						{
							establish_context (const_cast<char*>((*m_itSubFlows)->flow->GetDisplayName()));
						}
						m_itSubFlows = m_TmpIt;
						PrivacyWrapper<EVO_SubFlow> subFlow = (EVO_SubFlow *)(*m_itSubFlows)->subFlow;
						if (subFlow && !subFlow->IsDisplayAccessAllowed())
						{
							subFlowIsPrivate = true;
                            SetStatusText("SubFlow is private and inaccessible.");
							return;
						}
						subflow_holder->object_change_tool_own ( (BaseSymbol *)subFlow->GetBasePointer() ); 

						RemoveSelections();
						LoadTestGroupSubFlow();

						set_motif_text( commandText,(*m_itSubFlows)->path);

						// SPR151543, tasatrya, 1/24/2014
						if (searchWrap && !searchCurrentSubFlow)
						{
							currentSubFlows = NULL;
						}
						break;
					}
					// SPR151543, tasatrya, 1/24/2014
					if (searchWrap && !wrapSearchFoundOnce && !searchCurrentSubFlow && *m_itSubFlows == currentSubFlows)
					{
						wrapSearchFoundOnce = false;
						currentSubFlows = NULL;
						currentFlowNode = NULL;
						SetStatusText("The string was not found.");
						XtSetSensitive(XmSelectionBoxGetChild(findTestGroupSubFlowSelectionBox, XmDIALOG_APPLY_BUTTON), false); 
						return;
					}
					if (!lastSubFlow && bFlowLimits)
					{
						if (searchForward)
						{
							// SPR151543, tasatrya, 1/24/2014
							if (searchWrap && !searchCurrentSubFlow && m_itSubFlows == TestProgSubFlowsArray.end() - 1)
							{
								m_itSubFlows = TestProgSubFlowsArray.begin();
								if (!searchWrap || wrapSearchFoundOnce)
								{
									break;
								}
							}
							else
							{
								m_itSubFlows++;
							}
						}
						else
						{
							// SPR151543, tasatrya, 1/24/2014
							if (searchWrap && !searchCurrentSubFlow && m_itSubFlows == TestProgSubFlowsArray.begin())
							{
								if (!searchWrap || wrapSearchFoundOnce)
								{
									m_itSubFlows = TestProgSubFlowsArray.end();
									break;
								}
								else
								{
									m_itSubFlows = TestProgSubFlowsArray.end() - 1;
								}
							}
							else
							{
								m_itSubFlows--;
							}
						}
					}
					else
					{
						lastSubFlow = false;
						if (searchForward)
						{
							SetStatusText("Search reached the end.");

							SetSens(false, true, false);
						}
						else
						{
							SetStatusText("Search reached the start.");

							SetSens(true, false, false);
						}
						break;
					}
				}
				PressFindButton();
			}
			else
			{
				lastSubFlow = false;
				if (searchForward)
				{
					SetStatusText("Search reached the end.");

					SetSens(false, true, false);
				}
				else
				{
					if (!checkLim)
					{
						SetStatusText("Search reached the start.");

						SetSens(true, false, false);
					}
				}
			}
		}
	}
}

bool FindTestGroupSubFlow::FindCurrentSubFlow()
{
	SharedMemory::lock shmLock;

	bool iterated = false;
	int sz = FlowNodesArray.size();
	bool sel = false;
	sel = IsSelected();
	if (sz == 1 && sel)
	{
		firstPosPassed = true;
		return true;
	}
	if (searchForward)
	{
		if (sel)
		{
			// SPR151543, tasatrya, 1/24/2014
			if (searchWrap && searchCurrentSubFlow && m_itFlowNodes == FlowNodesArray.end() - 1)
			{
				m_itFlowNodes = FlowNodesArray.begin();
			}
			else
			{
				m_itFlowNodes++;
			}
			iterated = true;
		}
	}
	else
	{
		if (sel || (!searchForward && m_itFlowNodes == FlowNodesArray.end()))
		{
			// SPR151543, tasatrya, 1/24/2014
			if (searchWrap && searchCurrentSubFlow && m_itFlowNodes == FlowNodesArray.begin())
			{
				m_itFlowNodes = FlowNodesArray.end() - 1;
			}
			else
			{
				m_itFlowNodes--;
			}
			iterated = true;
		}
	}

	int iCompareResult = 0;
	const char* tmp;

	// SPR151543, tasatrya, 1/24/2014
	if (searchWrap && currentFlowNode == NULL)
	{
		currentFlowNode = *m_itFlowNodes;
	}

	while (true)
	{
		if (sz == 0 || sz == 1 && firstPosPassed)
		{
			return false;
		}
		bool check = CheckLimits(true);
		if (!check && !iterated && passCheckLimits)
		{
			return false;
		}
		passCheckLimits = true;

		RemoveSelections();
		firstPosPassed = true;
		tmp = EV_NS(GetName(*m_itFlowNodes));

		if (tmp)
		{
			if (searchRegExpr)
			{
				iCompareResult = searchRegularExpression(findString, tmp);
			}
			else
			{
				if (searchWholeWord)
					iCompareResult = strcasecmp(findString, tmp);
				else
					iCompareResult = strstr(tmp, findString) == NULL ? 1 : 0;
			}
			if (iCompareResult == 0)
			{
				if (searchWrap)
				{
					wrapSearchFoundOnce = true;
					currentSubFlows = NULL;
					currentFlowNode = NULL;
				}
				// string found
				EVO_SubFlow* subFlow = (*m_itFlowNodes)->GetSubFlowParent();

				assert(subFlow);

				// select and scroll
				if (UpdateView())
				{
					found = true;
					break;
				}
			}
			if (!check)
			{
				return false;
			}
		}
		if (!iterated)
		{
			if (searchForward)
			{
				// SPR151543, tasatrya, 1/24/2014
				if (searchWrap && searchCurrentSubFlow && m_itFlowNodes == FlowNodesArray.end() - 1)
				{
					m_itFlowNodes = FlowNodesArray.begin();
				}
				else
				{
					if (CheckLimits())
					{
						m_itFlowNodes++;
					}
				}
			}
			else
			{
				// SPR151543, tasatrya, 1/24/2014
				if (searchWrap && searchCurrentSubFlow && m_itFlowNodes == FlowNodesArray.begin())
				{
					m_itFlowNodes = FlowNodesArray.end() - 1;
				}
				else
				{
					if (CheckLimits())
					{
						m_itFlowNodes--;
					}
				}
			}
			// SPR151543, tasatrya, 1/24/2014
			if (searchWrap && !wrapSearchFoundOnce && searchCurrentSubFlow && *m_itFlowNodes == currentFlowNode)
			{
				currentSubFlows = NULL;
				currentFlowNode = NULL;
				SetStatusText("The string was not found.");
				XtSetSensitive(XmSelectionBoxGetChild(findTestGroupSubFlowSelectionBox, XmDIALOG_APPLY_BUTTON), false); 
				found = true;
				break;
			}
			iterated = true;
		}
		else
			iterated = false;

	}
	return false;
}

bool FindTestGroupSubFlow::QuickFindCurrentSubFlow()
{
	StringList content_provider;
	bool bQuickResult = false;
	FNArray tmpArray;
	if (ViewState->GetValue() == GRAPHICS_FRAME) 
	{
		LoadSubFlow(tmpArray, (*m_itSubFlows)->subFlow);
		bQuickResult = QuickFind(tmpArray);
	}
	else if ( ViewState->GetValue() == PORT_FRAME || ViewState->GetValue() == RESULTS_FRAME)
	{
		if ( (*m_itSubFlows)->subFlow )
		{
			SharedMemory::lock shmLock;
			int count = 0;
			EVO_FlowNode *x1 = NULL;
			const EVO_FlowNodeArray* fred = (*m_itSubFlows)->subFlow->GetFlowNodeArray();
			int node_count = fred->GetSize();
			for ( int i = 0; i<node_count; i++ )
			{
				x1 = (*m_itSubFlows)->subFlow->GetFlowNode(i);
				if ( x1 )
				{
					content_provider.set_flow_row ( count++, x1 );
				}
			}    
		}
		bQuickResult = QuickFindSpreadsheet(content_provider);
	}
	else if (ViewState->GetValue() == CALIBRATION_FRAME) 
	{
		if ( (*m_itSubFlows)->subFlow )
		{
			SharedMemory::lock shmLock;
			int count = 0;
			EVO_FlowNode *x1 = NULL;
			const EVO_FlowNodeArray* fred = (*m_itSubFlows)->subFlow->GetFlowNodeArray();
			int node_count = fred->GetSize();
			for ( int i = 0; i<node_count; i++ )
			{
				x1 = (*m_itSubFlows)->subFlow->GetFlowNode(i);
				if ( x1 )
				{
					BaseSymbol *exec_obj = x1->GetExecuteObj();
					if (exec_obj && EVT_OBJ_IS_TEST(exec_obj))
						content_provider.set_flow_row ( count++, x1 );  
				}
			}     
		}
		bQuickResult = QuickFindSpreadsheet(content_provider);
	}
	else if (ViewState->GetValue() == SPEC_FRAME) 
	{
		if ( (*m_itSubFlows)->subFlow )
		{
			SharedMemory::lock shmLock;
			int count = 0;
			EVO_FlowNode *x1 = NULL;
			const EVO_FlowNodeArray* fred = (*m_itSubFlows)->subFlow->GetFlowNodeArray();
			int node_count = fred->GetSize();
			for ( int i = 0; i<node_count; i++ )
			{
				x1 = (*m_itSubFlows)->subFlow->GetFlowNode(i);
				if ( x1 )
				{
					BaseSymbol *exec_obj = x1->GetExecuteObj();
					if (exec_obj && EVT_OBJ_IS_TEST(exec_obj))
						content_provider.set_flow_row ( count++, x1 );  
				}
			}     
		}
		bQuickResult = QuickFindSpreadsheet(content_provider);
	}
	return bQuickResult;
}

bool FindTestGroupSubFlow::QuickFind(FNArray& arrContainer)
{
	const char* tmp;
	int iCompareResult;
	for (std::vector <EVO_FlowNode*>::iterator it = arrContainer.begin(); it != arrContainer.end(); it++)
	{
		tmp = EV_NS(GetName(*it));

		if (searchRegExpr)
		{
			iCompareResult = searchRegularExpression(findString, tmp);
		}
		else
		{
			if (searchWholeWord)
				iCompareResult = strcasecmp(findString, tmp);
			else
				iCompareResult = strstr(tmp, findString) == NULL ? 1 : 0;
		}
		if (iCompareResult == 0)
		{
			return true;
		}
	}
	return false;
}

bool FindTestGroupSubFlow::QuickFindSpreadsheet(StringList& content_provider)
{
	int iCompareResult;
	const char* name;
	for (int i = 0; i < content_provider.NumStrings(); ++i)
	{
		name = GetName(content_provider.get_row_flownode(i));

		if (name)
		{
			if (searchRegExpr)
			{
				iCompareResult = searchRegularExpression(findString, name);
			}
			else
			{
				if (searchWholeWord)
					iCompareResult = strcasecmp(findString, name);
				else
					iCompareResult = strstr(name, findString) == NULL ? 1 : 0;
			}
		}
		if (iCompareResult == 0)
		{
			return true;
		}
	}
	return false;
}

bool FindTestGroupSubFlow::IsSelected()
{
	int nodeRow = -1;
	int fromRow = -1;
	int fromCol = -1;
	int toRow = -1;
	int toCol = -1;
	if (ViewState->GetValue() == GRAPHICS_FRAME) 
	{
		bfNode* node = GetBfNode();
		if (node)
		{
			return (node->selected());
		}
	}
	else if ( ViewState->GetValue() == PORT_FRAME)
	{
		for (int i = 0; i < spreadsheet->GetNumOfDisplayRows() - PORT_SHEET_INDENT; i++)
		{
			if (spreadsheet->GetFlowNode(i) == (*m_itFlowNodes))
			{
				nodeRow = i + PORT_SHEET_INDENT;
				break;
			}
		}
		if (nodeRow != -1)
		{
			spreadsheet->SelectedCells(fromRow, fromCol, toRow, toCol);
			if (nodeRow >= fromRow && nodeRow <= toRow ||
				nodeRow >= toRow && nodeRow <= fromRow)
			{
				return true;
			}
		}
	}
	else if ( ViewState->GetValue() == RESULTS_FRAME) 
	{
		for (int i = 0; i < resultsheet->GetNumOfDisplayRows() - RESULT_SHEET_INDENT; i++)
		{
			if (resultsheet->GetFlowNode(i) == (*m_itFlowNodes))
			{
				nodeRow = i + RESULT_SHEET_INDENT;
				break;
			}
		}
		if (nodeRow != -1)
		{
			resultsheet->SelectedCells(fromRow, fromCol, toRow, toCol);
			if (nodeRow >= fromRow && nodeRow <= toRow ||
				nodeRow >= toRow && nodeRow <= fromRow)
			{
				return true;
			}
		}
	}
	else if (ViewState->GetValue() == CALIBRATION_FRAME) 
	{
		for (int i = 0; i < calsheet->GetNumOfDisplayRows() - CAL_SHEET_INDENT; i++)
		{
			if (calsheet->GetFlowNode(i) == (*m_itFlowNodes))
			{
				nodeRow = i + CAL_SHEET_INDENT;
				break;
			}
		}
		if (nodeRow != -1)
		{
			calsheet->SelectedCells(fromRow, fromCol, toRow, toCol);
			if (nodeRow >= fromRow && nodeRow <= toRow ||
				nodeRow >= toRow && nodeRow <= fromRow)
			{
				return true;
			}
		}
	}
	else if (ViewState->GetValue() == SPEC_FRAME) 
	{
		for (int i = 0; i < specsheet->GetNumOfDisplayRows() - SPEC_SHEET_INDENT; i++)
		{
			if (specsheet->GetFlowNode(i) == (*m_itFlowNodes))
			{
				nodeRow = i + SPEC_SHEET_INDENT;
				break;
			}
		}
		if (nodeRow != -1)
		{
			specsheet->SelectedCells(fromRow, fromCol, toRow, toCol);
			if (nodeRow >= fromRow && nodeRow <= toRow ||
				nodeRow >= toRow && nodeRow <= fromRow)
			{
				return true;
			}
		}
	}
	return false;
}

bool FindTestGroupSubFlow::CheckLimits(bool lastSF, bfNode* selNode)
{
	// SPR151543, tasatrya, 1/24/2014
	if (searchWrap && searchCurrentSubFlow)
	{
		return true;
	}

	if (selNode)
	{
		bool bStart = false;
		bool bEnd = false;
		bfNode* node = GetBfNode();
		if (node)
		{
			if (FlowNodesArray.size() == 1)
			{
				bStart = true;
				bEnd = true;
			}
			else
			{
				if (node == selNode && m_itFlowNodes == FlowNodesArray.begin())
				{
					bStart = true;
				}
				else if (node == selNode && m_itFlowNodes == FlowNodesArray.end() - 1)
				{
					bEnd = true;
				}
			}
		}
		else
		{
			SetSens(true, true, true);
		}
		if (searchCurrentSubFlow)
		{
			if (bStart)
			{
				SetSens(true, false, true, true);
			}
			else if (bEnd)
			{
				SetSens(false, true, true, true);
			}
			else
			{
				SetSens(true, true, true);
			}
		}
		else
		{
			bool bStartSF = false;
			bool bEndSF = false;
			if (m_itSubFlows == TestProgSubFlowsArray.begin())
			{
				bStartSF = true;
			}
			else if (m_itSubFlows == TestProgSubFlowsArray.end() - 1)
			{
				bEndSF = true;
			}

			if (bStartSF && bStart)
			{
				SetSens(true, false, true, true);
			}
			else if (bEndSF && bEnd)
			{
				SetSens(false, true, true, true);
			}
			else
			{
				SetSens(true, true, true);
			}
		}
		return false;
	}
	if (FlowNodesArray.size() == 0)
	{
		bool flowLimits = false;
		if (!searchCurrentSubFlow)
		{
			flowLimits = GetFlowLimits();
		}
		if (!flowLimits)
		{
			if (searchForward)
			{
				SetStatusText("Search reached the end.");

				SetSens(false, true, false);
			}
			else
			{
				SetStatusText("Search reached the start.");

				SetSens(true, false, false);
			}
			return false;
		}
		return true;
	}
	else if (FlowNodesArray.size() == 1)
	{
		if (searchForward && m_itFlowNodes == FlowNodesArray.end() - 1)
		{
			bool flowLimits = false;
			if (lastSubFlow && lastSF)
			{
				passCheckLimits = false;
				SetStatusText("Search reached the end.");

				SetSens(false, true, false);
				return false;
			}
			if (!searchCurrentSubFlow)
			{
				flowLimits = GetFlowLimits();
			}
			if (!flowLimits)
			{
				SetStatusText("Search reached the end.");

				SetSens(false, true, false);
			}
			if (!firstPosPassed)
			{
				XtSetSensitive(XmSelectionBoxGetChild(findTestGroupSubFlowSelectionBox, XmDIALOG_APPLY_BUTTON), IsValidSearchObject());
				findAllowed = true;
				return true;
			}
			else
			{
				return false;
			}
		}
		if (!searchForward && m_itFlowNodes <= FlowNodesArray.begin())
		{
			bool flowLimits = false;
			if (!searchCurrentSubFlow)
			{
				flowLimits = GetFlowLimits();
			}
			if (!flowLimits)
			{
				SetStatusText("Search reached the start.");

				SetSens(true, false, false);
			}
			if (!firstPosPassed)
			{
				return true;
			}
			else
			{
				return false;
			}
		}
	}
	else
	{
		if (searchForward && m_itFlowNodes == FlowNodesArray.end() - 1)
		{
			bool flowLimits = false;
			if (lastSubFlow && lastSF)
			{
				passCheckLimits = false;
				SetStatusText("Search reached the end.");

				SetSens(false, true, false);
				return false;
			}
			if (!searchCurrentSubFlow)
			{
				flowLimits = GetFlowLimits();
			}
			if (!flowLimits)
			{
				SetStatusText("Search reached the end.");

				SetSens(false, true, false);
			}
			return false;
		}
		if (!searchForward && m_itFlowNodes == FlowNodesArray.begin())
		{
			bool flowLimits = false;
			if (!searchCurrentSubFlow)
			{
				flowLimits = GetFlowLimits();
			}
			if (!flowLimits)
			{
				passCheckLimits = false;
				SetStatusText("Search reached the start.");

				SetSens(true, false, false);
			}
			return false;
		}
	}

	SetStatusText("");

	SetSens(true, true, true);
	return true;
}

void FindTestGroupSubFlow::CheckFindBtnSensitive(bool noCheckLimit)
{
    char* text = XmTextFieldGetString (findTGSF_FindString);

    if (text[0] != '\0')
    {
        XtSetSensitive(XmSelectionBoxGetChild(findTestGroupSubFlowSelectionBox, XmDIALOG_APPLY_BUTTON), IsValidSearchObject()); 
    }
    else
    {
        XtSetSensitive(XmSelectionBoxGetChild(findTestGroupSubFlowSelectionBox, XmDIALOG_APPLY_BUTTON), false); 
    }
	if (noCheckLimit)
	{
		CheckLimits();
	}
}

bool FindTestGroupSubFlow::GetFlowLimits()
{
	// SPR151543, tasatrya, 1/24/2014
	if (searchWrap && !searchCurrentSubFlow)
	{
		return true;
	}

	if (searchForward && m_itSubFlows == TestProgSubFlowsArray.end() - 1)
	{
		lastSubFlow = true;
	}
	else
	{
		lastSubFlow = false;
	}

	if (!searchForward && m_itSubFlows == TestProgSubFlowsArray.begin())
		return false;

	return true;
}

bool FindTestGroupSubFlow::IsInLimits()
{
	// SPR151543, tasatrya, 1/24/2014
	if (searchWrap && searchCurrentSubFlow)
	{
		return true;
	}

	if (FlowNodesArray.size() == 1 && !firstPosPassed)
	{
		return true;
	}
	else if (FlowNodesArray.size() == 1 && firstPosPassed)
	{
		return false;
	}
	else if (searchForward && m_itFlowNodes >= FlowNodesArray.end() - 1 || 
		!searchForward && m_itFlowNodes <= FlowNodesArray.begin())
	{
		return false;
	}
	return true;
}

void FindTestGroupSubFlow::SetStatusText(const char* statusText)
{
	XmString msg[64];
	XtVaSetValues(findTGSF_StatusTextLabel, XmNlabelString, 
				  msg[0]=XmStringCreateLtoR((char*)statusText, XmSTRING_DEFAULT_CHARSET), 
				  NULL);

	XmStringFree(msg[0]);
}

void FindTestGroupSubFlow::SetSens(bool forward, bool backward, bool findbtn, bool direc)
{
	XtSetSensitive(findTGSF_ForwardButton, forward);
	XtSetSensitive(findTGSF_BackwardButton, backward);

	bool bDirec = false;
	if (direc)
	{
		if (backward)
			bDirec = !searchForward;
		else
			bDirec = searchForward;
	}
	else
	{
		bDirec = true;
	}
	if (bDirec)
	{
		XtSetSensitive(XmSelectionBoxGetChild(findTestGroupSubFlowSelectionBox, XmDIALOG_APPLY_BUTTON), findbtn && IsValidSearchObject()); 
		findAllowed = findbtn;
	}
}

bool FindTestGroupSubFlow::IsValidSearchObject()
{
	bool validIterators = false;
	if (searchCurrentSubFlow)
	{
		validIterators |= (FlowNodesArray.size() != 0 ? true : false);
	}
	else
	{
		validIterators |= ((TestProgSubFlowsArray.size() != 0) && (FlowNodesArray.size() != 0 ? true : false));	
	}
	return validIterators;
}

int FindTestGroupSubFlow::searchRegularExpression(const char* what, const char* where)
{
	regex_t preg;
	int flags = REG_EXTENDED|REG_ICASE;
	if (searchWholeWord)
	{
		flags |= REG_NOSUB;
	}
	int err = regcomp(&preg, what, flags);
	if (0 != err)
	{
		char err_buf[128];
		regerror(err, &preg, err_buf, 128);

		SetStatusText(err_buf);

		// error
		return -1;
	}
	int subStrings = 10;
	regmatch_t matchArray[subStrings];
	err = regexec(&preg, where, subStrings, matchArray, flags);
	if (0 != err)
	{
		// error
		char err_buf[128];
		regerror(err, &preg, err_buf, 128);

		regfree(&preg);
		return -1;
	}
	// found match
	regfree(&preg);
	return 0;
}

void FindTestGroupSubFlow::SyncronizeViews()
{
	if (view == -1)
	{
		view = ViewState->GetValue();
		return;
	}
	if (view != GRAPHICS_FRAME && ViewState->GetValue() == GRAPHICS_FRAME)
	{
		bfNode* node = GetBfNode();
		if (!node)
		{
			return;
		}
		if (ViewState->GetValue() == GRAPHICS_FRAME) 
		{
			if (node)
			{
				ScrollGraphicWindow(node);
			}
		}
	}
	view = ViewState->GetValue();
}

bool FindTestGroupSubFlow::UpdateView()
{
	bfNode* node = GetBfNode();
	if (!node)
	{
		return false;
	}
	const char* nodeName = GetName(node->flownode());
	if (ViewState->GetValue() == GRAPHICS_FRAME) 
	{
		if (node)
		{
			ScrollGraphicWindow(node);
			return true;
		}
	}
	else if ( ViewState->GetValue() == PORT_FRAME)
	{
		for (int i = 0; i < spreadsheet->GetNumOfDisplayRows() - PORT_SHEET_INDENT; ++i)
		{
			const char* nodeNameSS = spreadsheet->GetFlowNodeName(i);
			if (nodeNameSS && nodeName && strcmp(nodeName, nodeNameSS) == 0)
			{
				spreadsheet->SelectRows(i + PORT_SHEET_INDENT, i + PORT_SHEET_INDENT);
				spreadsheet->ScrollVertically(i + PORT_SHEET_INDENT);
				return true;
			}
		}
	}
	else if ( ViewState->GetValue() == RESULTS_FRAME) 
	{
		for (int i = 0; i < resultsheet->GetNumOfDisplayRows() - RESULT_SHEET_INDENT; ++i)
		{
			const char* nodeNameSS = resultsheet->GetFlowNodeName(i);
			if (nodeNameSS && nodeName && strcmp(nodeName, nodeNameSS) == 0)
			{
				resultsheet->SelectRows(i + RESULT_SHEET_INDENT, i + RESULT_SHEET_INDENT);
				resultsheet->ScrollVertically(i + RESULT_SHEET_INDENT);
				return true;
			}
		}
	}
	else if (ViewState->GetValue() == CALIBRATION_FRAME) 
	{
		for (int i = 0; i < calsheet->GetNumOfDisplayRows() - CAL_SHEET_INDENT; ++i)
		{
			const char* nodeNameSS = calsheet->GetFlowNodeName(i);
			if (nodeNameSS && nodeName && strcmp(nodeName, nodeNameSS) == 0)
			{
				calsheet->SelectRows(i + CAL_SHEET_INDENT, i + CAL_SHEET_INDENT);
				calsheet->ScrollVertically(i + CAL_SHEET_INDENT);
				return true;
			}
		}
	}
	else if (ViewState->GetValue() == SPEC_FRAME) 
	{
		for (int i = 0; i < specsheet->GetNumOfDisplayRows() - SPEC_SHEET_INDENT; ++i)
		{
			const char* nodeNameSS = specsheet->GetFlowNodeName(i);
			if (nodeNameSS && nodeName && strcmp(nodeName, nodeNameSS) == 0)
			{
				specsheet->SelectRows(i + SPEC_SHEET_INDENT, i + SPEC_SHEET_INDENT);
				specsheet->ScrollVertically(i + SPEC_SHEET_INDENT);
				return true;
			}
		}
	}
	return false;
}

void FindTestGroupSubFlow::ScrollGraphicWindow(bfNode* node)
{
	graphicsObj->canvas()->delSelectGroup();
	graphicsObj->canvas()->selectObj(node->group(), true);

	// Get min and max coordinates of the node

	bool bNeedScroll = false;
	baseGraphicBounds bounds;
	bounds = node->bbox();

	// Get dimensions of drawing area
	Dimension  da_width = 0, da_height = 0;
	XtVaGetValues(mainGraphicsWindow, XmNwidth, &da_width, XmNheight, &da_height, NULL);

	Widget horz_sb, vert_sb; 
	int xpos = 0, ypos = 0;

	XtVaGetValues ( mainGraphicsWindow, XmNhorizontalScrollBar, &horz_sb, XmNverticalScrollBar, &vert_sb, NULL );
	XtVaGetValues ( horz_sb, XmNvalue, &xpos, NULL );
	XtVaGetValues ( vert_sb, XmNvalue, &ypos, NULL );


	// calculate scroll delta
	int xDelta = 0, yDelta = 0;
	basePoint ptNode = bounds.origin();

	if (xpos > ptNode.x() || xpos + da_width < ptNode.x() + bounds.width() ||
		ypos > ptNode.y() || ypos + da_height < ptNode.y() + bounds.height())
	{
		bNeedScroll = true;
	}
	if (!bNeedScroll)
		return;

	if (bounds.width() > da_width)
		xDelta = ptNode.x() - xpos;
	else
		xDelta = ptNode.x() - xpos - (da_width - bounds.width()) / 2;

	if (bounds.height() > da_height)
		yDelta = ptNode.y() - ypos;
	else
		yDelta = ptNode.y() - ypos - (da_height - bounds.height()) / 2;


	xpos += xDelta; 
	ypos += yDelta;

	pan_to (xpos, ypos);
}

EVO_Flow* FindTestGroupSubFlow::GetFirstFlow()
{
	SharedMemory::lock shmLock;

	int num = TR_GetNumOfNames ( EV_NEW_FLOW, NULL, NULL );

	char_list_xt* flowsList = new char_list_xt(0, OBJECT_NAME_LENGTH );	
	flowsList->grow_list ( num );

	char** list_ptr = flowsList->get_list();

	TR_GetDisplayNameList ( &list_ptr[0], num, OBJECT_NAME_LENGTH, EV_NEW_FLOW );

	EVO_Flow* flow;
	for (int i = 0; i < num; i++)
	{
		char* str = flowsList->get_entry(i);
		flow = (EVO_Flow*)TR_FindDisplaySymbol(str, EV_NEW_FLOW);

		if (flow)
		{
			delete flowsList;
			return flow;
		}
	}                
	delete flowsList; 
	return NULL;
}

EVO_Flow* FindTestGroupSubFlow::GetNextFlow(EVO_Flow* pCurFlow)
{
	SharedMemory::lock shmLock;

	if (!pCurFlow)
	{
		pCurFlow = get_selected_flow();
		if (pCurFlow == NULL)
		{
			return NULL;
		}
	}
	int num = TR_GetNumOfNames ( EV_NEW_FLOW, NULL, NULL );

	char_list_xt* flowsList = new char_list_xt(0, OBJECT_NAME_LENGTH );	
	flowsList->grow_list ( num );

	char** list_ptr = flowsList->get_list();

	TR_GetDisplayNameList ( &list_ptr[0], num, OBJECT_NAME_LENGTH, EV_NEW_FLOW );

	bool bFound = false;
	EVO_Flow* flow;
	for (int i = 0; i < num; i++)
	{
		char* str = flowsList->get_entry(i);
		flow = (EVO_Flow*)TR_FindDisplaySymbol(str, EV_NEW_FLOW);

		if (bFound && flow)
		{
			delete flowsList;
			return flow;
		}

		if (flow == pCurFlow)
		{
			bFound = true;
		}
	}                
	delete flowsList; 
	return NULL;
}

void FindTestGroupSubFlow::RemoveSelections()
{
	if (ViewState->GetValue() == GRAPHICS_FRAME) 
	{
		graphicsObj->canvas()->delSelectGroup();
	}
	else if ( ViewState->GetValue() == PORT_FRAME)
	{
		spreadsheet->Unselect();
	}
	else if ( ViewState->GetValue() == RESULTS_FRAME) 
	{
		resultsheet->Unselect();
	}
	else if (ViewState->GetValue() == CALIBRATION_FRAME) 
	{
		calsheet->Unselect();
	}
	else if (ViewState->GetValue() == SPEC_FRAME) 
	{
		specsheet->Unselect();
	}
}

void FindTestGroupSubFlow::PressFindButton()
{
	XmAnyCallbackStruct find_event;
	find_event.reason = XmCR_ACTIVATE;
	find_event.event = (XEvent *) NULL;
	XtCallCallbacks(findTestGroupSubFlowSelectionBox, XmNapplyCallback, (XtPointer) &find_event);
}


