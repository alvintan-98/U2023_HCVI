//
// created by tasatrya, 11/19/2013, SPR143462
//

#pragma once

#include <vector>
#include "CalObjectDlog.hxx"

#define FLOW_STACK_DEPTH 512

class bfNode;
class EVO_SubFlow;

class FindTestGroupSubFlow
{
public:
	FindTestGroupSubFlow();
	~FindTestGroupSubFlow();

	void SetForward(bool forward);
	void SetCurrentSubFlow(bool currentSubFlow);
	void SetCurrentFlow(bool currentFlow);
	void SetTestProgram(bool testProgram);
	void SetWholeWord(bool wholeWord);

	// SPR151543, tasatrya, 1/24/2014
	void SetWrap(bool wrap);

	void SetRegExpr(bool regExpr){searchRegExpr = regExpr;}
	void RefreshFindTestGroupSubFlow(bfNode* selNode=NULL, bool synch=false);
	void LoadTestGroupSubFlow();
	void Find();
	bool FindCurrentSubFlow(); // finds in the current loaded SubFlow (FlowNodesArray) 
	void OnCloseDlg();
	void SetFindString(const char* findStr);
	void GetFindString();
	bool GetFindAllowed(){ return findAllowed; }
	void CheckFindBtnSensitive(bool noCheckLimit=false);
private:
	typedef std::vector <EVO_FlowNode*> FNArray;

protected:
	void LoadSubFlow(FNArray& arrContainer, EVO_SubFlow* pSubFlow=NULL);
	bool CheckForSubFlow(EVO_FlowNode* pFlowNode);
	bool CheckForTestGroup(EVO_FlowNode* pFlowNode);
	void InitIterator();
	void SetStatusText(const char* statusText);
	int searchRegularExpression(const char* what, const char* where);
	bool UpdateView();	// selects the current flow node and scrolls the screen
	void ScrollGraphicWindow(bfNode* node);
	bfNode* GetBfNode();	// returns the bfNode* of the current FlowNode (see iterator m_itFlowNodes)

	EVO_SubFlow* GetNextEntryPoint(EVO_Flow* pFlow);
	EVO_Flow* GetNextFlow(EVO_Flow* pCurFlow);
	EVO_SubFlow* GetFirstEntryPoint(EVO_Flow* pFlow);

	void LoadAllSubFlows();
	void AddToSearchList(EVO_SubFlow* pSubFlow, EVO_Flow* flow); // adds the SubFlow to the TestProgSubFlowsArray
	void CollectOtherSubFlows(EVO_Flow* flow);
	void CollectChildSubFlow(EVO_SubFlow* flowNode, EVO_Flow* flow);
	bool CheckLimits(bool lastSF=false, bfNode* selNode=NULL);	// checks the positions of the iterators, enables/disables the widgets and puts/removes the message on the dialog
	bool GetFlowLimits();
	bool IsInLimits();	// returns true if the iterators (m_itFlowNodes and m_itSubFlows) are not in the edge positions together
	EVO_Flow* GetFirstFlow();
	bool IsSelected();			// returns true if current (see iterator m_itFlowNodes) FlowNode is selected
	void RemoveSelections();	// removes the selection of FlowNodes either in graphical mode or spreadsheet mode  
	void SetSens(bool forward, bool backward, bool findbtn, bool direc=false);
	void SyncronizeViews();
	bool QuickFindCurrentSubFlow();
	bool QuickFind(FNArray& arrContainer);
	bool QuickFindSpreadsheet(StringList& content_provider);
	const char* GetName(EVO_FlowNode* pFlowNode);
	void ClearSubFlowsArray();
	void AddSubFlowPath(EVO_SubFlow* pSF, char* pSFPath);
	void RemoveFromSubFlowPath();
	EVO_Flow* GetParentFlow(EVO_SubFlow* subFlow);
	void PressFindButton();
	bool IsValidSearchObject();
private:
	bool searchForward;	// true - forward,  false - backward
	bool searchCurrentSubFlow;
	bool searchCurrentFlow;
	bool searchTestProgram;
	bool searchWholeWord;
	bool subFlowIsPrivate;

	// SPR151543, tasatrya, 1/24/2014
	bool searchWrap;

	bool searchRegExpr;
	char* findString;
	int posEntryPoint;	// this variable points to the entry point that took part last in the find 
	bool firstPosPassed;	// this variable is true when the find began in the loaded subflow and actual for
							// the the sublows with one FlowNode

	bool lastSubFlow;
	bool passCheckLimits;
	bool findAllowed;
	int view;
	bool found;
	bool wrapSearchFoundOnce;

	FNArray FlowNodesArray;	// an indexed array of FlowNodes of the currentrly loaded SubFlow
	std::vector <EVO_FlowNode*>::iterator m_itFlowNodes;

	struct SubFlows
	{
		EVO_SubFlow* subFlow;
		EVO_Flow* flow;		//parent
		char path[2048];
	};
	std::vector <SubFlows*> TestProgSubFlowsArray;	// an indexed array of the all SubFlows currently existing in the Test Program (searchTestProgram == true)
														// or in the current flow (searchCurrentFlow == true)
	std::vector <SubFlows*>::iterator m_itSubFlows;

	EVO_SubFlow* subFlowPath[FLOW_STACK_DEPTH];

	EVO_FlowNode* currentFlowNode;
	SubFlows* currentSubFlows;
};

