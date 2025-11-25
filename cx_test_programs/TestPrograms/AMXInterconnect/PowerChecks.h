
struct PowerAttributes
{
	int bitPosition;
	double upperLimit, LowerLimit;
	char powerString[128];
};

class PowerChecks
{
private:
	int m_maxValidIndex;
	PowerAttributes pa[20];
	PowerAttributes copypa;
public:
	PowerChecks::PowerChecks(void);
	PowerAttributes * PowerChecks::GetPowerAttributes(int index);
	int PowerChecks::GetMaxElement(void);
};
