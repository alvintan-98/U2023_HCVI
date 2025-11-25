#include <unistd.h>
#include <EVO_Region.hxx>

EVO_Region::
EVO_Region()
  : StartPoint(EVO_Coord::Origin),
    EndPoint(EVO_Coord::Origin),
    Rectangular(FALSE)
{
}

EVO_Region::
EVO_Region(const EVO_Coord& start,
	   const EVO_Coord& end,
           boolean rect)
  : StartPoint(start),
    EndPoint(end),
    Rectangular(rect)
{
}

EVO_Region::
EVO_Region(const EVO_Region& region)
  : StartPoint(region.StartPoint),
    EndPoint(region.EndPoint),
    Rectangular(region.Rectangular)
{
}

EVO_Region::
~EVO_Region()
{
}

const EVO_Region& EVO_Region::
operator=(const EVO_Region& region)
{
    if (this != &region)
    {
	Rectangular = region.Rectangular;
	StartPoint  = region.StartPoint;
	EndPoint    = region.EndPoint;
    }
    return *this;
}

const EVO_Coord& EVO_Region::
Start() const
{
    return StartPoint;
}

boolean EVO_Region::
Done(const EVO_Coord& coord) const
{
    return coord > EndPoint;
}

void EVO_Region::
Next(EVO_Coord& coord) const
{
    if (Rectangular)
	coord.Increment(StartPoint, EndPoint);
    else
	coord.Increment(EndPoint);
}


EVO_RegionFifo::
EVO_RegionFifo()
  : BaseSharedObject(),
    WriteIndex(0),
    ReadIndex(0)
{
}
void EVO_RegionFifo::
WriteRegion(const EVO_Region& region, double data)
{
    WriteIndex++;
    while (GetWriteIndex() == GetReadIndex())
	WaitForFifo();

    int index = GetWriteIndex();
    Fifo[index].Region = region;
    Fifo[index].data = data;
}

void EVO_RegionFifo::WaitForFifo( void ) const
{
   sleep (1);
}
