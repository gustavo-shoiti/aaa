/* Testes obtidos de: http://www.open-std.org/jtc1/sc22/wg21/docs/papers/2007/n2235.pdf */

constexpr int square(int x) {
    return x * x;
}

constexpr long some_number() {
    return 42;
}

constexpr int abs(int x) {
    return x < 0 ? -x : x;
}

template <typename T> constexpr int bytesize(T t) {
    return sizeof(t);
}

template <int N> struct TemplateStruct {};

enum SomeEnum {
    SomeValue = some_number()
};

static int s_number;

struct complex {
    constexpr complex(double r, double i) : re(r), im(i) { }
    constexpr double real() { return re; }
    constexpr double imag() { return im; }
private:
    double re;
    double im;
};

constexpr complex complex_constexpr(0, 1);

struct pixel {
    int x, y;
};

constexpr pixel ur = { 1294, 1024 };

int main()
{
    float array[square(9)];
    TemplateStruct<abs(-87)> ts;
    const int n = square(n);
    char buf[bytesize(0)];

//    const double mass = 9.8;
//    constexpr double energy = mass * square(56.6);

    constexpr double x = 9484.748;
    const double* p = &x;

    constexpr double xx = complex_constexpr.real();
    complex z(2, 4);

    constexpr complex v[] = {
        complex(0, 0), complex(1, 1), complex(2, 2)
    };

    constexpr double xxx = v[2].real();
}
