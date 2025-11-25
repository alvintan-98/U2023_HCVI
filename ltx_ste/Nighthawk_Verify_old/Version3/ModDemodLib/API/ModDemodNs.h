///////////////////////////////////////////////////////////////////
//Name:          ModDemodEdge.h
//Purpose:       Edge Demodulation DSP library
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Aug 30, 2011   Created
///////////////////////////////////////////////////////////////////


#ifndef _MOD_DEMOD_EDGE_H_
#define _MOD_DEMOD_EDGE_H_

#include "Unison.h"
#include "ModDemodLib.h"
#include "ModDemodEdgeData.h"




class ModDemodEdge: public ModDemodLib
{
public:
    ModDemodEdge();
    ~ModDemodEdge();
 
    IntS EdgeEvm(FloatM1D measure_array, FloatM1D i_ideal,FloatM1D q_ideal,FloatM1D spectrum, FloatM1D filter, FloatS sample_rate, FloatS f_if, IntS osr , FloatM1D &evm_results, FloatM1D &constellation);
     


};
extern ModDemodEdge EDGE;
#endif

