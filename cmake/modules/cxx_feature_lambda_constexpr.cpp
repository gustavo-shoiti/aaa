constexpr int n = []() { return 0; }();
constexpr int i = []() constexpr { return 42; }();

int main()
{
    return 0;
}
