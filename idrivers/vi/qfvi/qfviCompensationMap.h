#pragma once

#include <map>
#include <math.h>


typedef std::pair<double, double> QFVIFactors;
typedef std::map<double, QFVIFactors > QFVIFrequency;
typedef std::multimap<double, QFVIFrequency *> QFVIIRange;
typedef std::multimap<double, QFVIIRange *> QFVIVRange;

class QFVICompensationMap {
	public:
		static QFVICompensationMap* getInstance();
		~QFVICompensationMap() { deleteData(); }
		// Returns settling time value in seconds (s)
		double getFVSettlingTime ( double V1, double V2, double freq, double vRange, double iRange,
									bool addRelay = true );
		void print();

	private:
		QFVICompensationMap() { insertFVData(); }
		void insertFVData();
		void deleteData();
		QFVIVRange m_mapFVData;
};
