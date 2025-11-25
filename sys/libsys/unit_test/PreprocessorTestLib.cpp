// This is a compile time only test
struct type1
{
    type1(const char *) {}
};
struct type2
{
    type2(double) {}
};
void func(type2 const &) {}

void test()
{
    func(0s);
    func(0sec);
}
