/* Não testa move-constructor e move-assignment */

struct A
{
    A() = delete;
    A(const A &) = delete;
    ~A() = delete;

   A &operator=(const A &&) = delete;
};

struct B
{
    B() = default;
    B(const B &) = default;
    ~B() = default;

    B &operator=(const B &) = default;
};

int main()
{
    B b;
    return 0;
}
