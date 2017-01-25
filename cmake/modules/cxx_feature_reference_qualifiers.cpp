struct A
{
    int test() & {
        return 0;
    }

    int test() && {
        return 1;
    }
};

int main()
{
    A a;
    a.test();
    static_cast<A&&>(a).test();
    return 0;
}
