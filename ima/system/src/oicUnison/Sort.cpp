#include <algorithm>


#include "Sort.h"
#include "CSCOICPercentBar.h"
#include "CSCOICDefs.h"
#include <string>

using namespace std;
using namespace CSC;
using namespace CSC::OIC;



bool X::SortStrAsc(pair<wxString, int> a, pair<wxString, int> b)const
{
	return a.first < b.first;
}
bool X::SortStrDes(pair<wxString, int> a, pair<wxString, int> b)const
{
	return a.first > b.first;
}
bool X::SortIntAsc(pair<wxString, int> a, pair<wxString, int> b)const
{
	long la, lb;
	a.first.ToLong(&la);
	b.first.ToLong(&lb);
	return la<lb;
}
bool X::SortIntDes(pair<wxString, int> a, pair<wxString, int> b)const
{
	long la, lb;
	a.first.ToLong(&la);
	b.first.ToLong(&lb);
	return la>lb;
}
bool X::SortDoubleAsc(pair<wxString, int> a, pair<wxString, int> b)const
{
	double da, db;
	a.first.ToDouble(&da);
	b.first.ToDouble(&db);
	return da<db;
}
bool X::SortDoubleDes(pair<wxString, int> a, pair<wxString, int> b)const
{
	double da, db;
	a.first.ToDouble(&da);
	b.first.ToDouble(&db);
	return da>db;
}

bool CSort::AscOrder(int selCol)
{
	if( m_clicksCount.find(selCol)==m_clicksCount.end())
		m_clicksCount[selCol]=1;
	else
		m_clicksCount[selCol]++;

	if( (m_clicksCount[selCol] & 0x1) == 0)//odd number, therefore order descending
		return false;
	else
		return true;

}
void CSort::ArrangeList(bool bAsc, list<pair<wxString, int> >& lsCol, int selCol)
{
	X::ValueType type;
	vector<int>::const_iterator cvIt = find(m_typeCol [X::int_].begin(), m_typeCol [X::int_].end(), selCol);
	if( cvIt != m_typeCol [X::int_].end()) {
		type = X::int_;
	}else
	{
		cvIt = find(m_typeCol [X::double_].begin(), m_typeCol [X::double_].end(), selCol);
		if( cvIt != m_typeCol [X::double_].end()) {
			type =X::double_;
			}
		else
			type = X::string_;
	}

	lsCol.sort(X(type,bAsc));
}

void CSort::Sort(std::vector< std::vector<wxWindow*> >& vControls,
					  std::vector< std::vector<wxWindow*> >& vBrackets,
					  int iCol,
					  int sizeNotToSort )
{
	if(vControls.size() == 0)  return;

	list<pair< wxString,int> > lsCol;
	std::vector< std::vector<wxWindow*> >::iterator it;

	int size = vControls.size() - sizeNotToSort;
	wxString** table = new wxString* [size];
	wxColour** color_table = new wxColor*[size];

	for(int i=0; i<size; ++i) {
		table[i] = new wxString[m_iColCount + 1];//+1 for double column
		color_table[i] = new wxColour[2];
	}



	bool* aEnable = new bool[size];

//from controls to table
	wxString value;
	int i = 0;
	for(it = vControls.begin() + sizeNotToSort; it!= vControls.end();++it, ++i) {
		vector<wxWindow*>::const_iterator cItCtrls;
		int col = 0;//col_first;
		for(cItCtrls=it->begin(); cItCtrls != it->end(); ++cItCtrls, ++col) {
			wxWindow* pWin =  *cItCtrls;
			if(col == m_iDoubleColStart) {
				float yield =( (PercentBar*)pWin)->getPercent1();
				value = wxString::Format("%2.2f", yield);
				table[i][col]= value;
				col++;
				yield =( (PercentBar*)pWin)->getPercent2();
				value = wxString::Format("%2.2f", yield);

				color_table[i][0]=( (PercentBar*)pWin)->getColor1();
				color_table[i][1]=( (PercentBar*)pWin)->getColor2();
			}
			else
				value = ((wxStaticText*)pWin)->GetLabel();

			table[i][col]= value;
		}
		cItCtrls=it->begin();
		aEnable[i] = (*cItCtrls)->IsEnabled();
	}

	int col = MenuColToTableCol(iCol);

	for(it = vControls.begin()+sizeNotToSort, i = 0; it!= vControls.end();++it, ++i) {
		value = table[i][col];
		lsCol.push_back(  pair<wxString, int>(value, i+sizeNotToSort));
	}

	bool bAsc = AscOrder(iCol);
	ArrangeList(bAsc, lsCol, col);

//from table to controls
	list<pair< wxString,int> >::const_iterator cIt = lsCol.begin();
	int origLine = sizeNotToSort;
	for(; cIt != lsCol.end(); ++cIt, ++origLine) {
		int newLine = cIt->second;
		if( origLine == newLine)
			continue;

		bool bEnable = aEnable[newLine-sizeNotToSort];
		// <enable brackets>
		vector<wxWindow*>::const_iterator cItBr = vBrackets[origLine].begin();
		for(; cItBr != vBrackets[origLine].end(); ++ cItBr) {
			(*cItBr)->Enable(bEnable);
		}// <\enable brackets>


		vector<wxWindow*>::const_iterator cItCtrls = vControls[origLine].begin();
		int col = 0;//col_first;
		for(; cItCtrls != vControls[origLine].end(); ++cItCtrls, ++col) {
			wxWindow* pWin = *cItCtrls;

			pWin->Enable(bEnable);

			if(col == m_iDoubleColStart) {
				double yield;
			   table[newLine-sizeNotToSort][col].ToDouble(&yield);
				( (PercentBar*)pWin)->setPercent1(yield);
			col++;
			   table[newLine-sizeNotToSort][col].ToDouble(&yield);
				( (PercentBar*)pWin)->setPercent2(yield);

				( (PercentBar*)pWin)->setColor1(color_table[newLine-sizeNotToSort][0]);
				( (PercentBar*)pWin)->setColor2(color_table[newLine-sizeNotToSort][1]);
			}
			else
				((wxStaticText*)pWin)->SetLabel(table[newLine-sizeNotToSort][col]);
		}
	}
	for(int i=0; i<size; ++i) {
		delete[] table[i];
		delete[] color_table[i];
	}
	delete[] table;
	delete[] color_table;

}

