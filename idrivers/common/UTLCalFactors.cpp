//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTLCalData.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "corelib/caldata/CalFile.h" 
#include "dev/UTLCalFactors.h"
#include "dev/UTLCalFactorCoverage.h"
#include <stdio.h>
#include <math.h>
using namespace LTXC;

extern int using_sim;

namespace UTL
{
	// debug
	bool UTL_CAL_DATA_DEBUG = false;

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// CAL_KEY
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	CAL_KEY::CAL_KEY(int factor, unsigned long long key, double frequency) : m_factor(factor), m_key(key), m_frequency(frequency)
	{
	}

	CAL_KEY::CAL_KEY(int factor, int k1, int k2, int k3, int k4, int k5, int k6, int k7, int k8, double frequency) : m_factor(factor), m_frequency(frequency)
	{
		int k[8] = {k1,k2,k3,k4,k5,k6,k7,k8};
		m_key = 0LL;
		for (int i = 0 ; i < 8 ; i++)
			m_key = (m_key << 8) | (unsigned long long)k[i];
	}

	std::string CAL_KEY::KeyFull()
	{
		char str[35] = "";
		sprintf(str, "%02d-%016lld-%14.2f", m_factor, m_key, m_frequency); //SPR 161389 
		return std::string(str);
	}

	std::string CAL_KEY::Keys(unsigned short numOfKeys)
	{
		char str[33] = "";
		int len;
		for (short i = 0; i < numOfKeys; i++) {
			len = strlen(str);
			snprintf(&str[len], sizeof(str) - len, "%lld:", (m_key >> (56-i*8) & 0xFFLL)); //SPR 161389
		}
		return std::string(str);
	}

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_FACTOR
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	bool KeyCompare(const PAIR_KEY_INDEX& pair1, const PAIR_KEY_INDEX& pair2) 
	{
		return (pair1.first.first < pair2.first.first) || ((pair1.first.first == pair2.first.first) && (pair1.first.second < pair2.first.second)); 
	}

	void UTL_CAL_FACTOR::Add(const double* factors)
	{
		double* data = new double[NumValues()];
		for (int i = 0 ; i < NumValues() ; i++)
			data[i] = factors[i];
		_data.push_back(data); 
		if (UTL_CAL_DATA_DEBUG) std::cout << "UTL_CAL_FACTOR::data(" << data[0] << " (" << NumValues() << ")" << std::endl;
	}

	void UTL_CAL_FACTOR::Add(CAL_KEY key, const double* factors)
	{ 
		Add(factors);
		_key_index.push_back(KeyIndexPair(key, _index++)); 
		if (UTL_CAL_DATA_DEBUG) std::cout << "UTL_CAL_FACTOR::append(" << key.KeyFull() << "-" << _index-1 << ")" << std::endl;
	}

	void UTL_CAL_FACTOR::Clear()
	{ 
		for (int i = 0 ; i < _data.size() ; i++)
			if (_data[i])
				delete [] _data[i];
		_data.clear(); 
		_key_index.clear(); 
		_index = 0; 
	}

	void UTL_CAL_FACTOR::Insert(CAL_KEY key, ITER_KEY_INDEX iter, const double* factors)	
	{ 
		Add(factors);
		_key_index.insert(iter, KeyIndexPair(key, _index++)); 
		if (UTL_CAL_DATA_DEBUG) std::cout << "UTL_CAL_FACTOR::insert(" << key.KeyFull() << "-" << _index-1 << ")" << std::endl;
	}

	void UTL_CAL_FACTOR::Update(int index, const double* factors)
	{
		for (int i = 0 ; i < NumValues() ; i++)
			_data[index][i] = factors[i];
		if (UTL_CAL_DATA_DEBUG) std::cout << "UTL_CAL_FACTOR::update(" << index << "," << factors[0] << ")" << std::endl;
	}

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_CAL_FACTORS
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	UTL_CAL_FACTORS::UTL_CAL_FACTORS() : m_temporary_index(0)
	{
 		//UTL_CAL_DATA_DEBUG = getenv("UTL_CAL_DATA_DEBUG");
		for (short i = 0 ; i < 8 ; i++)
			m_temporary[i] = NULL;
	}

	void UTL_CAL_FACTORS::Clear()
	{
		for (int i = 0 ; i < _factors.size() ; i++)
			_factors[i].Clear();
		for (short i = 0 ; i < 8 ; i++)
			if (m_temporary[i])
			{
				delete [] m_temporary[i];
				m_temporary[i] = NULL;
			}
	}

	void UTL_CAL_FACTORS::DumpInfo()
	{
		std::string name = getenv("HOME");
		name += "/utl_cal_factors_info";	
		FILE* dump = fopen(name.c_str(), "a+");
		for (int factor = 0 ; factor < NumFactors() ; factor++)
			fprintf(dump, "%2d %3d %3d %s\n", factor, NumKeys(factor), NumValues(factor), Name(factor).c_str());
		fclose(dump);
	}

	void UTL_CAL_FACTORS::DumpData()
	{
		std::string name = getenv("HOME");
		name += "/utl_cal_factors_data";	
		FILE* dump = fopen(name.c_str(), "a+");
		for (int factor = 0 ; factor < NumFactors() ; factor++)
			for (unsigned int i = 0 ; i < Elements(factor) ; i++)
			{
				CAL_KEY key = _factors[factor].Key(factor, i);
				unsigned int index = _factors[factor].Index(i);
				double* factors = _factors[key.Factor()].Factors(index);
				fprintf(dump, "%02d:%016llX %20s %10.0f %10d ", key.Factor(), key.Key(), key.Keys(NumKeys(factor)).c_str(), key.Frequency(), index);
				for (unsigned short n = 0 ; n < NumValues(key.Factor()) ; n++)
					fprintf(dump, "%12.6f ", factors[n]);
				fprintf(dump, "\n");
			}
		fclose(dump);
	}

    // Support for CalFactor Coverage testing
    // Build a tree of bit vectors which are cleared to indicate which
    // cal factors have been covered
    void UTL_CAL_FACTORS::buildCoverage(CFCoverage::CoverageTables*& tables)
    {
        int numCalFactors(NumFactors());
        if (tables)
            delete tables;
        tables = new UTL::CFCoverage::CoverageTables(numCalFactors);
        for (int factor = 0 ; factor < numCalFactors; factor++) {
            int numElements(Elements(factor));
            if (numElements <= 0)
                continue;
            CAL_KEY key = _factors[factor].Key(factor, 0);
            int maskLen(NumValues(key.Factor()));
            int buffSize = 13;
            char buff[buffSize];
            snprintf(buff, buffSize, "0-%d", maskLen-1);
            LTXC::Cosmos::BitMask allSet(buff);
            for (unsigned int i = 0 ; i < numElements; i++)
            {
                key = _factors[factor].Key(factor, i);
                int keyFactor(key.Factor());
                unsigned long long smallKey(key.Key());
                double freq(key.Frequency());
                tables->insert(keyFactor, smallKey, freq, allSet);
            }
        }
    }

    void UTL_CAL_FACTORS::deleteCoverage(CFCoverage::CoverageTables*& tables)
    {
        if (tables) {
            delete tables;
            tables = nullptr;
        }
    }

	CAL_FIND UTL_CAL_FACTORS::Find(CAL_KEY key)
	{
		// look for key in key/index vector
		ITER_KEY_INDEX iter = _factors[key.Factor()].Find(key);

		// if some key found
		if (iter != _factors[key.Factor()].End())
		{
			// get full key found
			CAL_KEY key_found = CAL_KEY(key.Factor(), (*iter).first.first, (*iter).first.second);

			// if exact full key found (same frequency)
			if (key.Key() == key_found.Key() && key.Frequency() == key_found.Frequency())
				return CAL_FIND(iter);

			// if same base key (another frequency)
			else if (key.Key() == key_found.Key())
			{
				// if all frequencies
				if (key.Frequency() < 0.0)
				{
					unsigned short index = 0;
					while ((iter+index) != _factors[key.Factor()].End() && key.Key() == CAL_KEY(key.Factor(), (*(iter+index)).first.first, (*(iter+index)).first.second).Key())
						index++;
					return CAL_FIND(iter, iter+index-1, index);
				}

				// if interpolation needed
				else if (iter != _factors[key.Factor()].Begin())
					return CAL_FIND(iter-1, iter);
			}
		}
		
		return CAL_FIND();
	}

	double* UTL_CAL_FACTORS::Get(CAL_KEY key, const bool interpolate, double* offset, int* num_factors)
	{
		// clear offset (if applicable)
		if (offset)
			*offset = 0.0;

		// find cal factors
		CAL_FIND info = Find(key);
		
		// factor
		int factor = key.Factor();

		// # factors
		if (num_factors)
			*num_factors = using_sim ? NumValues(factor) : info.Factors;

		// if calfactors found
		if (info.Found)
		{
			// get pointer to factors
			double* factors1 = _factors[factor].Factors((*(info.Iter1)).second);

			// if no interpolation needed
			if (!info.Interpolate)
			{
				// if single frequency, just return pointer to factors
				if (key.Frequency() >= 0.0)
					return factors1;

				// if multiple frequencies
				else
				{
					// get pointer to temporary buffer
					double* factors = TemporaryFactors(info.Factors * (NumValues(factor) + 1));

					// store frequency and calfactors for all frequencies
					unsigned short index = 0;
					ITER_KEY_INDEX iter = info.Iter1;				
					CAL_KEY key_next(key.Factor(), (*iter).first.first, (*iter).first.second);
					do
					{
						factors[index++] = key_next.Frequency();
						for (unsigned short i = 0 ; i < NumValues(factor) ; i++)
							factors[index++] = (_factors[factor].Factors((*iter).second))[i];
						iter++;
						key_next = CAL_KEY(factor, (*iter).first.first, (*iter).first.second);
					}
					while (key.Key() == key_next.Key());
					return factors;
				}
			}
			
			// if interpolation needed and it is allowed
			else if (interpolate)
			{
				// get pointer to temporary buffer
				double* factors = TemporaryFactors(NumValues(factor));

				// interpolate
				double* factors2 = _factors[factor].Factors((*(info.Iter2)).second);
				CAL_KEY key1(factor, (*(info.Iter1)).first.first, (*(info.Iter1)).first.second);
				CAL_KEY key2(factor, (*(info.Iter2)).first.second, (*(info.Iter2)).first.second);

                                for (short i = 0 ; i < NumValues(factor) ; i++)
                                {
					factors[i] = (((key.Frequency() - key1.Frequency()) * (factors2[i] - factors1[i])) / (key2.Frequency() - key1.Frequency())) + factors1[i];
                                }
				
				// calculate offset for closest frequency (if applicable)
				if (offset)
					*offset = (fabs(key.Frequency() - key1.Frequency()) <= fabs(key.Frequency() - key2.Frequency()) ? key.Frequency() - key1.Frequency() : key.Frequency() - key2.Frequency());

				// return pointer to interpolated factors      
				return factors;
			}

			// if interpolation needed but closest required
			else
			{
				// get second frequency
				double* factors2 = _factors[factor].Factors((*(info.Iter2)).second);
				CAL_KEY key1(factor, (*(info.Iter1)).first.first, (*(info.Iter1)).first.second);
				CAL_KEY key2(factor, (*(info.Iter2)).first.first, (*(info.Iter2)).first.second);

				// return closest frequency
				return (fabs(key.Frequency() - key1.Frequency()) <= fabs(key.Frequency() - key2.Frequency()) ? factors1 : factors2);
			}
		}
		
    // if simulator
    if (using_sim)
    {
      double* zeros = TemporaryFactors(512);
      for (int i = 0 ; i < 512 ; i++)
        zeros[i] = 0.0;
      return zeros;
    }

		// return a null pointer if no cal factors found
		return NULL;
	}

	void UTL_CAL_FACTORS::Sort()
	{
		for (int i = 0 ; i < _factors.size() ; i++)
			_factors[i].Sort();
	}

	void UTL_CAL_FACTORS::Store(CAL_KEY key, const double* factors, bool append)
	{
		//UTL_CAL_DATA_DEBUG = getenv("UTL_CAL_DATA_DEBUG");
		// look for key in key/index vector
		ITER_KEY_INDEX iter = _factors[key.Factor()].Find(key);

		// if some key found
		if (iter != _factors[key.Factor()].End())
		{
			// get full key found
			CAL_KEY key_found = CAL_KEY(key.Factor(), (*iter).first.first, (*iter).first.second);

			// get index to data vector
			unsigned int index = (*iter).second;

			// if exact full key found (exact frequency)
			if (key.Key() == key_found.Key() && key.Frequency() == key_found.Frequency())
			{
				if (UTL_CAL_DATA_DEBUG) std::cout << "UTL_CAL_FACTOR::update(" << key.KeyFull() << "-" << index << ")" << std::endl;
				_factors[key.Factor()].Update(index, factors);
			}

			// if another key found
			else
				_factors[key.Factor()].Insert(key, iter, factors);
		}

		// if nothing found
		else
			_factors[key.Factor()].Insert(key, iter, factors);
	}
	
	bool UTL_CAL_FACTORS::HasFactors(CAL_KEY key)
	{        
        CAL_FIND info = Find(key);
        //actual calfactors exist if found and not interpolated over frequency
        return info.Found && !info.Interpolate;        
	}

	double* UTL_CAL_FACTORS::TemporaryFactors(unsigned int factors)
	{
		m_temporary_index = m_temporary_index % 8;
		if (m_temporary[m_temporary_index])
			delete [] m_temporary[m_temporary_index];
		m_temporary[m_temporary_index] = new double[factors];
		return m_temporary[m_temporary_index++];
	}
}

