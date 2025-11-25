
enum BaseTesterTypes  {VX250, VX500, VX4, VX5, LX, MX, EX};

struct ConfigDataLine
{
  int Crate;
  int Slot;
  int PNPrefix;
  int PartNumber;
  int Var;
  char Rev[10];
  int SerialNumber;
  char Status[20];
  char Filter[50];
  char Name[80];
};

struct TesterConfig
{
  BaseTesterTypes testertype;
  ConfigDataLine  moduleline[1024];
  int             nummodules;
};

