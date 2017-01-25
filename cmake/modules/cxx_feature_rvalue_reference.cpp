struct A
{
    A();

    int n;
    const char *p;
};

A::A() : n(15), p("str")
{
}

void Test(A &&a)
{
    a.n = 0;
    a.p = 0;
}

int main()
{
    Test(A());
    return 0;
}
