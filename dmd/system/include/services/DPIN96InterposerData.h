
#pragma once

struct DPIN96InterposerData
{
      //Calculated one-way lengths for DMDx DPIN96 interposer
      static double dmdxDpin96IntrpsrLength[96];

      const double getDpin96IntrpsrLen(unsigned int chan);
};

