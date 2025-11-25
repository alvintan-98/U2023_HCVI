#include "CSCDatalogTestFilter.h"
#include "CSCDatalogTestRecord.h"

using namespace CSC::Datalog;

void TestFilter::addNumber(unsigned int number)
{
	std::map<unsigned int,std::pair<unsigned int,unsigned int> >::iterator
	  pos;
	for (pos = m_testNumbers.begin(); pos != m_testNumbers.end(); ++pos) {
		if (number >= pos->second.first && number <= pos->second.second) {
			break;
		} else if (number + 1 == pos->second.first) {
			addRange(number, pos->second.second);
			break;
		} else if (number - 1 == pos->second.second) {
			addRange(pos->second.first, number);
			break;
		}
	}
	if (pos == m_testNumbers.end()) {
		m_testNumbers.insert(std::make_pair(number, std::make_pair(number,
		  number)));
	}
}

void TestFilter::addRange(unsigned int first, unsigned int last)
{
	bool insert = true;
	std::map<unsigned int,std::pair<unsigned int,unsigned int> >::
	  iterator pos = m_testNumbers.begin();
	while (pos != m_testNumbers.end()) {
		if (first >= pos->second.first && last <= pos->second.second) {
			insert = false;
			break;
		} if (pos->second.first > first && pos->second.second < last) {
			m_testNumbers.erase(pos);
	  		pos = m_testNumbers.begin();
			continue;
		} else if ((last + 1 == pos->second.first)
		  || (last >= pos->second.first && last <= pos->second.second)) {
			last = pos->second.second;
			m_testNumbers.erase(pos);
	  		pos = m_testNumbers.begin();
			continue;
		} else if ((first - 1 == pos->second.second)
		  || (first >= pos->second.first && first <= pos->second.second)) {
			first = pos->second.first;
			m_testNumbers.erase(pos);
	  		pos = m_testNumbers.begin();
			continue;
		}
		++pos;
	}
	if (insert == true) {
		m_testNumbers.insert(std::make_pair(first, std::make_pair(first,
		  last)));
	}
}

void TestFilter::removeNumber(unsigned int number)
{
	for (std::map<unsigned int,std::pair<unsigned int,unsigned int> >
	  ::iterator pos = m_testNumbers.begin(); pos != m_testNumbers.end();
	  ++pos) {
		if (number == pos->second.first && number == pos->second.second) {
			m_testNumbers.erase(pos);
			break;
		} else if (number >= pos->second.first && number <=
		  pos->second.second) {
			if (number == pos->second.first) {
				++pos->second.first;
			} else if (number == pos->second.second) {
				--pos->second.second;
			} else {
				unsigned int lastNum = pos->second.second;
				pos->second.second = number - 1;
				m_testNumbers.insert(std::make_pair(number + 1,
				  std::make_pair(number + 1, lastNum)));
			}
			break;
		} else if (pos->second.first > number) {
			break;
		}
	}
}

void TestFilter::removeRange(unsigned int first, unsigned int last)
{
	std::map<unsigned int,std::pair<unsigned int,unsigned int> >
	  ::iterator pos = m_testNumbers.begin();
	while (pos != m_testNumbers.end()) {
		if (pos->second.first > first && pos->second.second < last) {
			m_testNumbers.erase(pos);
	  		pos = m_testNumbers.begin();
			continue;
		} else if (first == pos->second.first && last == pos->second.second) {
			m_testNumbers.erase(pos);
			break;
		} else if (first >= pos->second.first && last <= pos->second.second) {
			if (first == pos->second.first) {
				pos->second.first = last + 1;
			} else if (last == pos->second.second) {
				pos->second.second = first - 1;
			} else {
				unsigned int lastNum = pos->second.second;
				pos->second.second = first - 1;
				m_testNumbers.insert(std::make_pair(last,
				  std::make_pair(last + 1, lastNum)));
			}
			break;
		} else if (first >= pos->second.first && first <= pos->second.second) {
			if (first == pos->second.first) {
				m_testNumbers.erase(pos);
		  		pos = m_testNumbers.begin();
				continue;
			} else {
				pos->second.second = first - 1;
			}
		} else if (last >= pos->second.first && last <= pos->second.second) {
			if (last == pos->second.second) {
				m_testNumbers.erase(pos);
		  		pos = m_testNumbers.begin();
				continue;
			} else {
				pos->second.first = last + 1;
			}
		} else if (pos->second.first > last) {
			break;
		}
		++pos;
	}
}
