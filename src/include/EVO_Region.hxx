#ifndef EVO_REGION_HXX
#define EVO_REGION_HXX

#include <BaseSharedObject.hxx>
#include <EVO_Coord.hxx>
#include "include/primitives.h"

class EVO_Region
{
  public:
    EVO_Region();
    EVO_Region(const EVO_Coord& start,
	       const EVO_Coord& end,
               boolean rect = FALSE);
    EVO_Region(const EVO_Region&);
    ~EVO_Region();
    const EVO_Region& operator=(const EVO_Region&);

    const EVO_Coord& Start() const;
    boolean Done(const EVO_Coord&) const;
    void Next(EVO_Coord&) const;
  private:
    EVO_Coord StartPoint;
    EVO_Coord EndPoint;
    boolean Rectangular;
};

class EVO_RegionFifo
  : public BaseSharedObject
{
  public:
    enum Constants
    {
        FifoSize = 101
    };
    
    EVO_RegionFifo();
    void WriteRegion(const EVO_Region&, double data);
  private:
    int WriteIndex;
    int ReadIndex;
    struct
    {
        EVO_Region Region;
        double data;
    } Fifo[FifoSize];

    int GetWriteIndex() const { return WriteIndex % FifoSize; }
    int GetReadIndex() const { return ReadIndex % FifoSize; }
    void WaitForFifo() const;
    EVO_RegionFifo(const EVO_RegionFifo&);
    const EVO_RegionFifo& operator=(const EVO_RegionFifo&);
};

#endif
