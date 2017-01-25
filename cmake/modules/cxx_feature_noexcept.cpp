void Test(int *ptr) noexcept
{
    if(ptr)
        *ptr = 42;
}

int main()
{
    int n;
    Test(&n);
    return 0;
}
