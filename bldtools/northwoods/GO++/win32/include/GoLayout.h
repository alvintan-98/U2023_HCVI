/*
 *  Copyright © Northwoods Software Corporation, 1995-2002. All Rights
 *  Reserved.
 *
 *  Restricted Rights: Use, duplication, or disclosure by the U.S.
 *  Government is subject to restrictions as set forth in subparagraph
 *  (c) (1) (ii) of DFARS 252.227-7013, or in FAR 52.227-19, or in FAR
 *  52.227-14 Alt. III, as applicable.
 *
 *  This software is proprietary to and embodies the confidential
 *  technology of Northwoods Software Corporation. Possession, use, or
 *  copying of this software and media is authorized only pursuant to a
 *  valid written license from Northwoods or an authorized sublicensor.
 */

#ifndef _GOLAYOUT_H_
#define _GOLAYOUT_H_

#include "godll.h"
#include "goobject.h"

const int LAYOUT_HORIZ = 0;
const int LAYOUT_VERT = 1;

class CGoPort;
class CGoLayoutNode;

class CLASS_DECL_GODLL CGoLayout : public CObject
{
    friend class CGoLayoutNode;
public:
    CGoLayout();
    ~CGoLayout();

    void LayoutDiagram(CGoDocument* pGoDoc,
        int nDirection = LAYOUT_HORIZ,
        int nNodeHeight = 300,
        int nNodeWidth = 300,
        int nSpacePrcnt = 30,
        BOOL bBalanceLayout = TRUE,
        BOOL bResizeNodes = FALSE,
        int nHorizOffset = 0,
        int nVertOffset = 0);

private:
    CObArray m_ColLayout;
    CObList m_LayoutNodes;
    int m_nNodesToLayout;
protected:
    virtual CGoLayoutNode* FromNode(CGoPort* pPort1, CGoPort* pPort2);
    virtual CGoLayoutNode* ToNode(CGoPort* pPort1, CGoPort* pPort2);
    void SetRowCol(int nRow, int nCol, CGoLayoutNode* pNode);
    CGoLayoutNode* GetRowCol(int nRow, int nCol);
    int FindNextBlankRow(int nCol);

	CGoDocument* m_pGoDoc;
};

class CGoLayoutNode : public CObject
{
    friend class CGoLayout;
protected:
    DECLARE_DYNAMIC(CGoLayoutNode)
    CGoLayoutNode(CGoObject* pGoObject, CGoLayout* pLayout);
    void AddChild(CGoLayoutNode* pNode, CGoPort* pPort, int nDirection);
    void AddParent(CGoLayoutNode* pNode);
    CGoObject* GetGoObject() {return m_pGoObject;}
    BOOL GetVisited() {return m_bVisited;}
    void SetVisited(BOOL bVisited) {m_bVisited = bVisited;}
    BOOL GetVisited2() {return m_bVisited2;}
    void SetVisited2(BOOL bVisited) {m_bVisited2 = bVisited;}
    void CountPredecessors();
    int GetPredecessors() {return m_nUltimatePredecessors;}
    CGoLayout* GetLayout() {return m_pLayout;}
    void SetRow(int nRow) {m_nRow = nRow;}
    int GetRow() {return m_nRow;}
    void SetCol(int nCol) {m_nCol = nCol;}
    int GetCol() {return m_nCol;}
    void SimpleLayout(int nCol);
    int AssignRow(int nCurrentMax);

private:
    CGoObject* m_pGoObject;
    CGoLayout* m_pLayout;
    CObList m_Children;
    CObList m_ChildPorts;
    CObList m_Parents;
    int m_nRow;
    int m_nCol;
    int m_nUltimatePredecessors;
    BOOL m_bVisited;
    BOOL m_bVisited2;
};

#endif /* _GOLAYOUT_H_ */