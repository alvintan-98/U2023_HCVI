#ifndef _CSC_OIC_SORT_H_


#include <list>
#include <vector>
#include <map>
#include <wx/wx.h>

namespace CSC {
namespace OIC {

	class X : public std::binary_function<std::pair<wxString, int>,std::pair<wxString, int>,bool>{
	public:

		enum ValueType{
			int_,
			double_,
			string_
		} ;

	public:

		X(X::ValueType type,
		  bool bAsc){
			m_type = type; m_bAsc = bAsc;
		}

		bool operator()(const std::pair<wxString, int>& a, const std::pair<wxString, int>& b)const
		{
			if(m_type == int_ ) {
				if(m_bAsc) {
					return  SortIntAsc(a,b);
				}
				else return SortIntDes(a,b);

			}
			if(m_type == double_) {
				if(m_bAsc) {
					return  SortDoubleAsc(a,b);
				}
				else return SortDoubleDes(a,b);
			}
			if(m_type == string_) {
				if(m_bAsc) {
					return  SortStrAsc(a,b);
				}
				else return SortStrDes(a,b);
			}

			 wxASSERT(false);

			return  SortIntAsc(a,b);
		}
	private:
		bool SortDoubleDes(std::pair<wxString, int> a, std::pair<wxString, int> b) const;
		bool SortDoubleAsc(std::pair<wxString, int> a, std::pair<wxString, int> b)const;
		bool SortIntDes(std::pair<wxString, int> a, std::pair<wxString, int> b)const;
		bool SortIntAsc(std::pair<wxString, int> a, std::pair<wxString, int> b)const;
		bool SortStrDes(std::pair<wxString, int> a, std::pair<wxString, int> b)const;
		bool SortStrAsc(std::pair<wxString, int> a, std::pair<wxString, int> b)const;


		ValueType m_type;
		int m_bAsc;

	};

class CSort{

public:
	CSort(){}
	void InitSortData( int columns_count, int double_col,
		  std::map< X::ValueType, std::vector<int> >& typeCol){
		m_iColCount = columns_count;
		m_iDoubleColStart = double_col;
		m_typeCol = typeCol;
	}
	virtual ~CSort(){};

	bool AscOrder(int selCol);

	void ArrangeList(bool bAsc,
					 std::list<std::pair<wxString, int> >& lsCol,
					 int selCol);

	void Sort(std::vector< std::vector<wxWindow*> >& vControls,
					  std::vector< std::vector<wxWindow*> >& vBrackets,
					  int iCol,
					  int sizeNotToSort );

	virtual int MenuColToTableCol(int iCol) = 0;

protected:
	std::map<int, int> m_clicksCount;//map<columnNumber, clickCount>
private:

	int m_iColCount;
	int m_iDoubleColStart;
	std::map< X::ValueType, std::vector<int> > m_typeCol;
	//m_iDoubleColStart and m_iDoubleColStart+1 represent the same PercentBar with 2 float values

};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_SORT_H_
#endif// _CSC_OIC_SORT_H_
