//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTLCalFactors.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once
#ifndef UTLCALFACTORS_H
#define UTLCALFACTORS_H


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <algorithm>
#include <vector>
#include <string>
namespace UTL
{
    namespace CFCoverage {
        class CoverageTables;   // UTLCalFactorCoverage.h
    };
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// CAL_DATA_VECTOR
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	enum FACTOR_INFO
	{
		FACTOR_INFO_INVALID      = 0x01,
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// CAL_KEY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// This class stores the unique key for a single cal factor
	// Cal factor keys are made of 8 individual 8-bit integer keys plus a double precision frequency in Hz
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class CAL_KEY
	{
		public:
			CAL_KEY() = default;
			CAL_KEY(int factor, unsigned long long key, double frequency);
			CAL_KEY(int factor, int k1, int k2, int k3, int k4, int k5, int k6, int k7, int k8, double frequency);

			int Factor()             const { return m_factor; }
			double Frequency()       const { return m_frequency; }
			unsigned long long Key() const { return m_key; }

			std::string Keys(unsigned short numOfKeys);
			std::string KeyFull();

		private:
			int m_factor;
			unsigned long long m_key;
			double m_frequency;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_FACTOR
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	typedef std::pair<unsigned long long, double> PAIR_KEY;
	typedef std::pair<PAIR_KEY, unsigned int> PAIR_KEY_INDEX;
	typedef std::vector<PAIR_KEY_INDEX>::iterator ITER_KEY_INDEX;

	bool KeyCompare(const PAIR_KEY_INDEX& pair1, const PAIR_KEY_INDEX &pair2);

	class UTL_CAL_FACTOR
	{
		public:
			UTL_CAL_FACTOR(int keys, int values, std::string name) : _keys(keys), _values(values), _name(name), _index(0) {}

			unsigned int Elements()																			{ return _key_index.size(); }
			ITER_KEY_INDEX Begin()																		{ return _key_index.begin(); }
			ITER_KEY_INDEX End()																					{ return _key_index.end(); }
			double* Factors(int index) 																		{ return _data[index];	}
			ITER_KEY_INDEX Find(CAL_KEY key)															{ return std::lower_bound(_key_index.begin(), _key_index.end(), KeyIndexPair(key,0), KeyCompare); }
			unsigned int Index(unsigned int index)											{ return _key_index[index].second; }
			CAL_KEY Key(int factor, unsigned int index)									{ return CAL_KEY(factor, _key_index[index].first.first, _key_index[index].first.second); }
			PAIR_KEY KeyPair(CAL_KEY key)																	{ return std::make_pair(key.Key(), key.Frequency()); }
			PAIR_KEY_INDEX KeyIndexPair(CAL_KEY key, unsigned int index)	{ return std::make_pair(KeyPair(key), index); }
			std::string Name()																						{ return _name; }
			int NumKeys() 																								{ return _keys; }
			int NumValues() 																							{ return _values; }
			void Sort()																										{ std::sort(_key_index.begin(), _key_index.end(), KeyCompare); }

			void Add(CAL_KEY key, const double* factors);
			void Clear();
			void Insert(CAL_KEY key, ITER_KEY_INDEX iter, const double* factors);
			void Update(int index, const double* factors);

		private:
			void Add(const double* factors);

			int _keys;
			int _values;
			std::string _name;
			std::vector<PAIR_KEY_INDEX> _key_index;
			std::vector<double*> _data;
			unsigned int _index;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_FIND
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	struct CAL_FIND
	{
		bool Found, Interpolate;
		unsigned short Factors;
		ITER_KEY_INDEX Iter1, Iter2;

		CAL_FIND(): 																																							Found(false), Interpolate(false), Factors(0), 			Iter1(), 		Iter2() 	{}
		CAL_FIND(const ITER_KEY_INDEX i1): 																												Found(true), 	Interpolate(false), Factors(1), 			Iter1(i1), 	Iter2() 	{}
		CAL_FIND(const ITER_KEY_INDEX i1, const ITER_KEY_INDEX i2): 															Found(true),	Interpolate(true),	Factors(1),				Iter1(i1),	Iter2(i2) {}
		CAL_FIND(const ITER_KEY_INDEX i1, const ITER_KEY_INDEX i2, const unsigned short factors): Found(true),	Interpolate(false),	Factors(factors), Iter1(i1), 	Iter2(i2) {}
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_FACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_CAL_FACTORS
	{
		public:
			UTL_CAL_FACTORS();
			~UTL_CAL_FACTORS() 																		{ Clear(); }
			void Add(CAL_KEY key, const double* factors)					{ _factors[key.Factor()].Add(key, factors); }
			void AddFactor(UTL_CAL_FACTOR factor)									{ _factors.push_back(factor); }
			int Elements(int factor)															{ return _factors[factor].Elements(); }
			double* Factors(int factor, unsigned int index) 			{ return _factors[factor].Factors(index); }
			unsigned int Index(int factor, unsigned int index)	{ return _factors[factor].Index(index); }
			CAL_KEY Key(int factor, unsigned int index)					{ return _factors[factor].Key(factor,index); }
			std::string Name(int factor)													{ return _factors[factor].Name(); }
			int NumFactors()																			{ return _factors.size(); }
			int NumKeys(int factor)                               { return _factors[factor].NumKeys(); }
			int NumValues(int factor)                             { return _factors[factor].NumValues(); }

			void Clear();
			void DumpData();
			void DumpInfo();
            void buildCoverage(CFCoverage::CoverageTables*& tables);
            void deleteCoverage(CFCoverage::CoverageTables*& tables);
			double* Get(CAL_KEY key, const bool interpolate, double* offset, int* num_factors = NULL);
			void Sort();
			void Store(CAL_KEY key, const double* factors, bool append = false);
            bool HasFactors(CAL_KEY key);
            
		private:
			CAL_FIND Find(CAL_KEY key);
			double* TemporaryFactors(unsigned int factors);
			
			std::vector <UTL_CAL_FACTOR> _factors;
			double* m_temporary[8];
			unsigned short m_temporary_index;
	};
}
#endif
