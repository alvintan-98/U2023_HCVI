#include <iostream>
#include <vector>
#include "DPIN96CardImp.h"
#include "idTranslations.h"
using namespace csc;                                                      
using namespace std; 

#define VEC_COUNT   10                               
int main()
{
    cout << "Unit test for capture buffer conversion." << endl;
    unsigned long long pOmni0Out[VEC_COUNT] = {
                                       0x0000000200000001ULL, 0x0000000400000002ULL,
                                       0x0000000800000004ULL, 0x0000000F00000008ULL,
                                       0x000000010000000FULL, 0x000000010000000FULL,
                                       0x0000002000000001ULL, 0x0000004000000002ULL,
                                       0x0000008000000004ULL, 0x000000F000000008ULL };
    unsigned long long pOmni1Out[VEC_COUNT] = { 
                                       0x0000000200000001ULL, 0x0000000400000002ULL,
                                       0x0000000800000004ULL, 0x0000000F00000008ULL,
                                       0x000000010000000FULL, 0x000000010000000FULL,
                                       0x0000002000000001ULL, 0x0000004000000002ULL,
                                       0x0000008000000004ULL, 0x000000F000000008ULL };
    unsigned long long expect[VEC_COUNT] = {
                                       0x804000804000ULL,     0x402000402000ULL,
                                       0x201000201000ULL,     0x10F00010F000ULL,
                                       0xF08000F08000ULL,     0xF08000F08000ULL,
                                       0x800400800400ULL,     0x400200400200ULL,
                                       0x200100200100ULL,     0x100F00100F00ULL };

    unsigned long vecCount = VEC_COUNT;
    vector<ResID> vecResID;
    vector<Channel> vecChannel;
    vector<unsigned long long> dest;
    ResID resID;

    //  create stimuli

    //  add resource at [0,0]
    resID = 0;
    setChassisInResID(resID, 0);
    setSlotInResID(resID, 0);
    //  first 5 vectors are for resource [0,0]
    vecResID.push_back(resID); vecChannel.push_back(0); //  res [0,0], OMNI 0, Channel 0
    vecResID.push_back(resID); vecChannel.push_back(1); //  res [0,0], OMNI 0, Channel 1
    vecResID.push_back(resID); vecChannel.push_back(2); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(3); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(4); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(5); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(6); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(31); //  res [0,0], OMNI 0, Channel 1
    vecResID.push_back(resID); vecChannel.push_back(32); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(33); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(34); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(35); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(36); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(37); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(38); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(39); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(40); //  res [0,0], OMNI 0, Channel 0
    vecResID.push_back(resID); vecChannel.push_back(41); //  res [0,0], OMNI 0, Channel 1
    vecResID.push_back(resID); vecChannel.push_back(42); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(43); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(44); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(45); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(46); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(47); //  res [0,0], OMNI 0, Channel 2
    
    //  add resource at [0,1]
    resID = 0;
    setChassisInResID(resID, 0);
    setSlotInResID(resID, 1);
    //  last 5 vectors are for resource [0,1]
    //  first 5 vectors are for resource [0,0]
    vecResID.push_back(resID); vecChannel.push_back(0); //  res [0,0], OMNI 0, Channel 0
    vecResID.push_back(resID); vecChannel.push_back(1); //  res [0,0], OMNI 0, Channel 1
    vecResID.push_back(resID); vecChannel.push_back(2); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(3); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(4); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(5); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(6); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(31); //  res [0,0], OMNI 0, Channel 1
    vecResID.push_back(resID); vecChannel.push_back(32); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(33); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(34); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(35); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(36); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(37); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(38); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(39); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(40); //  res [0,0], OMNI 0, Channel 0
    vecResID.push_back(resID); vecChannel.push_back(41); //  res [0,0], OMNI 0, Channel 1
    vecResID.push_back(resID); vecChannel.push_back(42); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(43); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(44); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(45); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(46); //  res [0,0], OMNI 0, Channel 2
    vecResID.push_back(resID); vecChannel.push_back(47); //  res [0,0], OMNI 0, Channel 2

    //  convert data for resource [0,0]
    resID = 0;
    int vec;
    setChassisInResID(resID, 0);
    setSlotInResID(resID, 0);

	UINT32 siteNum =1;
	CSCDPIN96CardImp::VectorMask *pArrMasks = new CSCDPIN96CardImp::VectorMask[128];

	if(CSCDPIN96CardImp::createSoftDCMScrambleTbl( resID, vecResID, vecChannel,
												siteNum, pArrMasks )== false ) {
		cerr << "createSoftDCMScrambleTbl returned false on resource [0,0]!" << endl;
        return 4;				
	}


    if (CSCDPIN96CardImp::convCaptureBuf(resID, pOmni0Out, pOmni1Out, 
                                         vecCount, vecResID,
                                         vecChannel, dest, 0, pArrMasks))
    {
        vector<unsigned long long>::iterator iter;
        for (iter = dest.begin(), vec = 0; iter != dest.end(); ++iter, ++vec)
        {
            if (*iter != expect[vec])
            {
                cerr << "Incorrect conversion! Expected " << expect[vec] << " got " << *iter << endl;
                return 3;
            }
        }
        //  convert data for resource [0,1]
        resID = 0;
        setChassisInResID(resID, 0);
        setSlotInResID(resID, 1);
        if (CSCDPIN96CardImp::convCaptureBuf(resID, pOmni0Out, pOmni1Out, 
                                             vecCount, vecResID,
                                             vecChannel, dest, 0, pArrMasks))
        {
            for (iter = dest.begin(), vec = 0; iter != dest.end(); ++iter, ++vec)
            {
                if (*iter != expect[vec])
                {
                    cerr << "Incorrect conversion! Expected " << expect[vec] << " got " << *iter << endl;
                    return 3;
                }
            }
        }
        else
        {
            cerr << "convCaptureBuf returned false on resource [0,1]!" << endl;
            return 2;
        }
    }
    else
    {
        cerr << "convCaptureBuf returned false on resource [0,0]!" << endl;
        return 1;
    }

	delete []pArrMasks;
    cout << "Success!" << endl;
    return 0;
}





