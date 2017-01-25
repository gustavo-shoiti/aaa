int x;

struct A {
  constexpr A(bool b) : m(b ? 42 : x) {}
  int m;
};

constexpr int v = A(true).m;

constexpr int f2(int k) {
  int x = k;
  return x;
}

constexpr int incr(int &n) {
  return ++n;
}

constexpr int h(int k) {
  int x = incr(k);
  return x;
}

constexpr int y = h(1);

constexpr int abs(int x) {
  if (x < 0)
    x = -x;
  return x;
}

constexpr int g(int x, int n) {
  int r = 1;
  while (--n > 0) r *= x;
  return r;
}

template <int N> struct TemplStruct {};

int main()
{
    TemplStruct<g(2, 5)> s;
    return 0;
}
