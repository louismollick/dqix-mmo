// The original compiler's floating point and wide integer calls, which some
// of the game's code makes by name.
#define SATURATE(type, wasmType, from) __builtin_wasm_trunc_saturate_##wasmType##_##from

extern "C"
{
    extern int gErrorNumber_020f3390;

    float _fadd(float a, float b) { return a + b; }
    float _fsub(float a, float b) { return a - b; }
    float _fmul(float a, float b) { return a * b; }
    float _fdiv(float a, float b) { return a / b; }
    int _ffix(float a) { return SATURATE(int, s_i32, f32)(a); }
    unsigned int _ffixu(float a) { return SATURATE(unsigned int, u_i32, f32)(a); }
    float _fflt(int a) { return a; }
    float _ffltu(unsigned int a) { return a; }
    int _fgr(float a, float b) { return a > b; }
    int _fgeq(float a, float b) { return a >= b; }
    int _fls(float a, float b) { return a < b; }
    int _fleq(float a, float b) { return a <= b; }
    int _feq(float a, float b) { return a == b; }
    int _fneq(float a, float b) { return a != b; }

    double _f2d(float a) { return a; }
    float _d2f(double a) { return a; }
    double _dadd(double a, double b) { return a + b; }
    double _dsub(double a, double b) { return a - b; }
    double _dmul(double a, double b) { return a * b; }
    double _ddiv(double a, double b) { return a / b; }
    int _dfix(double a) { return SATURATE(int, s_i32, f64)(a); }
    double _dflt(int a) { return a; }
    double _dfltu(unsigned int a) { return a; }
    int _dgr(double a, double b) { return a > b; }
    int _dgeq(double a, double b) { return a >= b; }
    int _dls(double a, double b) { return a < b; }
    int _dleq(double a, double b) { return a <= b; }
    int _deq(double a, double b) { return a == b; }
    int _dneq(double a, double b) { return a != b; }
    unsigned int func_0200af90(double a) { return SATURATE(unsigned int, u_i32, f64)(a); }
    unsigned long long _ll_ufrom_d(double a) { return SATURATE(unsigned long long, u_i64, f64)(a); }

    float ConvertInt64ToFloat_0200c700(long long a) { return a; }
    float func_0200c76c(unsigned long long a) { return a; }
    double func_0200b454(double a)
    {
        if (a < 0) gErrorNumber_020f3390 = 0x21;
        return __builtin_sqrt(a);
    }
    float func_0200c9b4(float a)
    {
        if (a < 0) gErrorNumber_020f3390 = 0x21;
        return __builtin_sqrtf(a);
    }

    // Division by zero, as the original's: the quotient is the numerator, the
    // remainder 0 (the numerator, for the 64-bit ones). The build turns every
    // plain division in the game's code into these four calls too.
    int SafeDivS(int a, int b) { return b == 0 ? a : b == -1 ? (int)(0u - (unsigned int)a) : a / b; }
    int SafeRemS(int a, int b) { return b == 0 || b == -1 ? 0 : a % b; }
    unsigned int SafeDivU(unsigned int a, unsigned int b) { return b == 0 ? a : a / b; }
    unsigned int SafeRemU(unsigned int a, unsigned int b) { return b == 0 ? 0 : a % b; }

    unsigned long long _s32_div_f(int a, int b)
    {
        return (unsigned long long)(unsigned int)SafeRemS(a, b) << 32 | (unsigned int)SafeDivS(a, b);
    }
    unsigned long long _u32_div_f(unsigned int a, unsigned int b)
    {
        return (unsigned long long)SafeRemU(a, b) << 32 | SafeDivU(a, b);
    }
    long long _ll_sdiv(long long a, long long b) { return b == 0 ? a : b == -1 ? 0ULL - a : a / b; }
    long long _ll_mod(long long a, long long b) { return b == 0 ? a : b == -1 ? 0 : a % b; }
    unsigned long long _ll_udiv(unsigned long long a, unsigned long long b) { return b == 0 ? a : a / b; }
    unsigned long long _ull_mod(unsigned long long a, unsigned long long b) { return b == 0 ? a : a % b; }
    long long func_0200cf24(long long a, long long b) { return a * b; }
}
