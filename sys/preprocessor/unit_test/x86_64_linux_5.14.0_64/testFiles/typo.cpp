#include <cstdlib>

class TestTemp {
public:
  int typo;
};

void TempTest() {
  TestTemp fred_;
  fred._typo = 99;
}
