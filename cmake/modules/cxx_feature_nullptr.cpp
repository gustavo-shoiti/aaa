#include <cstddef>

static char s_c;

void Test(int *ptr)
{
    *ptr = 42;
}

void Test(const char *ptr)
{
    if(ptr != nullptr)
        s_c = ptr[7];
}

void Test(std::nullptr_t)
{
}

int main()
{
    int n;

    Test("ajsdasdhd");
    Test(&n);
    Test(nullptr); /* Não deve haver ambiguidade por causa do overload com std::nullptr_t */

    return 0;
}
