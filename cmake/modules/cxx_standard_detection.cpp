#define DEEPFW_STRINGFY_IMPL(x) #x
#define DEEPFW_STRINGFY(x) DEEPFW_STRINGFY_IMPL(x)

volatile char standard_info[] = "##DEEPFW_STDINFO:" 
#if defined(__cplusplus)
DEEPFW_STRINGFY(__cplusplus)
#endif
"##"
;

int main(int argc, char *argv[])
{
    int n = argc[argv - 1][0];
    return standard_info[n];
}
