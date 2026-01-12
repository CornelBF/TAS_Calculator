
#include "pch.h"
#include <iostream>
#include <cmath>
#include <limits>
#include <string>

typedef enum {
    CALC_OK = 0,
    CALC_DIV_ZERO,
    CALC_INVALID_INPUT
} CalcStatus;


double add(double a, double b) { return a + b; }
double sub(double a, double b) { return a - b; }
double mul(double a, double b) { return a * b; }

CalcStatus divide(double a, double b, double* result) {
    if (b == 0) return CALC_DIV_ZERO;
    *result = a / b;
    return CALC_OK;
}

double power(double base, int exp) {
    if (exp == 0) return 1;
    if (base == 0 && exp < 0) return INFINITY;
    double r = 1;
    int pos = exp > 0 ? exp : -exp;
    for (int i = 0; i < pos; i++) r *= base;
    if (exp < 0) return 1.0 / r;
    return r;
}

long long factorial(int n, CalcStatus* status) {
    if (n < 0) { *status = CALC_INVALID_INPUT; return -1; }
    long long r = 1;
    for (int i = 2; i <= n; i++) {
        if (r > LLONG_MAX / i) { *status = CALC_INVALID_INPUT; return -1; }
        r *= i;
    }
    *status = CALC_OK;
    return r;
}


double sum(const double* arr, int size) {
    double s = 0;
    for (int i = 0; i < size; i++) s += arr[i];
    return s;
}

CalcStatus average(const double* arr, int size, double* result) {
    if (!arr || size <= 0) return CALC_INVALID_INPUT;
    double s = sum(arr, size);
    if (!std::isfinite(s)) return CALC_INVALID_INPUT;
    *result = s / size;
    return CALC_OK;
}


class ICalculator {
public:
    virtual ~ICalculator() = default;
    virtual double add(double a, double b) const = 0;
    virtual double sub(double a, double b) const = 0;
};

class StubCalculator : public ICalculator {
public:
    double add(double a, double b) const override { return 42; }   // valoare presetat?
    double sub(double a, double b) const override { return -1; }  // valoare presetat?
};

class IArrayOps {
public:
    virtual ~IArrayOps() = default;
    virtual double sumArray(const double* arr, int size) const = 0;
};

class StubArrayOps : public IArrayOps {
public:
    double sumArray(const double* arr, int size) const override { return 999; }
};

double variance(const double* arr, int size) {
    double m = sum(arr, size) / size;
    double v = 0;
    for (int i = 0; i < size; i++) v += (arr[i] - m) * (arr[i] - m);
    return v / size;
}

double stddev(const double* arr, int size) {
    return sqrt(variance(arr, size));
}

double median(double* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (arr[i] > arr[j]) {
                double t = arr[i]; arr[i] = arr[j]; arr[j] = t;
            }
        }
    }
    if (size % 2 == 0) return (arr[size / 2 - 1] + arr[size / 2]) / 2.0;
    return arr[size / 2];
}

/*
int main(){
    double a=5,b=2,r;
    CalcStatus st;
    std::cout<<"Calculator simplu C++\n";
    std::cout<<"5 + 2 = "<<add(a,b)<<"\n";
    std::cout<<"5 - 2 = "<<sub(a,b)<<"\n";
    std::cout<<"5 * 2 = "<<mul(a,b)<<"\n";

    if(divide(a,b,&r)==CALC_OK) std::cout<<"5 / 2 = "<<r<<"\n";
    else std::cout<<"5 / 2 = ERROR\n";

    std::cout<<"2 ^ 5 = "<<power(2,5)<<"\n";
    long long f=factorial(5,&st);
    if(st==CALC_OK) std::cout<<"5! = "<<f<<"\n";

    double arr[]={1,2,3,4,5};
    if(average(arr,5,&r)==CALC_OK) std::cout<<"Average = "<<r<<"\n";

    // Test stub
    StubCalculator stubCalc;
    std::cout<<"Stub add = "<<stubCalc.add(1,2)<<"\n";
    std::cout<<"Stub sub = "<<stubCalc.sub(5,3)<<"\n";

    StubArrayOps stubArr;
    std::cout<<"Stub sumArray = "<<stubArr.sumArray(arr,5)<<"\n";

    return 0;
}
*/

// 1) Clas? de echivalen??: adunare numere pozitive
TEST(CalculatorTests, Add_PositiveNumbers) {
    double r = add(5, 7);
    ASSERT_DOUBLE_EQ(r, 12);
}

// 2) Clas? de echivalen??: adunare cu num?r negativ
TEST(CalculatorTests, Add_PositiveAndNegative) {
    double r = add(5, -3);
    ASSERT_DOUBLE_EQ(r, 2);
}

// 3) Sc?dere – rezultat pozitiv
TEST(CalculatorTests, Subtraction_Basic) {
    double r = sub(10, 4);
    ASSERT_DOUBLE_EQ(r, 6);
}

// 4) Înmul?ire – clasa de echivalen??
TEST(CalculatorTests, Multiplication_Basic) {
    double r = mul(3, 2.5);
    ASSERT_DOUBLE_EQ(r, 7.5);
}

// 5) Boundary: înmul?ire cu zero
TEST(CalculatorTests, Multiplication_WithZero) {
    ASSERT_DOUBLE_EQ(mul(0, 5), 0);
    ASSERT_DOUBLE_EQ(mul(7, 0), 0);
}

// 6) Divide normal – ramura b != 0
TEST(CalculatorTests, Divide_Normal) {
    double r = 0;
    CalcStatus st = divide(10, 2, &r);
    ASSERT_EQ(st, CALC_OK);
    ASSERT_DOUBLE_EQ(r, 5);
}

// 7) Divide la zero – ramura b == 0
TEST(CalculatorTests, Divide_ByZero_ReturnsError) {
    double r = 999;
    CalcStatus st = divide(10, 0, &r);
    ASSERT_EQ(st, CALC_DIV_ZERO);
    ASSERT_DOUBLE_EQ(r, 999);
}

// 8) power cu exponent 0 (boundary)
TEST(CalculatorTests, Power_ExponentZero) {
    ASSERT_DOUBLE_EQ(power(5, 0), 1);
    ASSERT_DOUBLE_EQ(power(-3, 0), 1);
}

// 9) power cu exponent pozitiv
TEST(CalculatorTests, Power_PositiveExponent) {
    ASSERT_DOUBLE_EQ(power(2, 3), 8);
    ASSERT_DOUBLE_EQ(power(-2, 3), -8);
}

// 10) power cu exponent negativ
TEST(CalculatorTests, Power_NegativeExponent) {
    double r = power(2, -2);
    ASSERT_NEAR(r, 0.25, 1e-9);
}

// 11) factorial(0) – boundary
TEST(CalculatorTests, Factorial_Zero) {
    CalcStatus st;
    long long r = factorial(0, &st);
    ASSERT_EQ(st, CALC_OK);
    ASSERT_EQ(r, 1);
}

// 12) factorial(5)
TEST(CalculatorTests, Factorial_Positive) {
    CalcStatus st;
    long long r = factorial(5, &st);
    ASSERT_EQ(st, CALC_OK);
    ASSERT_EQ(r, 120);
}

// 13) factorial negativ 
TEST(CalculatorTests, Factorial_Negative_ReturnsError) {
    CalcStatus st;
    long long r = factorial(-3, &st);
    ASSERT_EQ(st, CALC_INVALID_INPUT);
    ASSERT_EQ(r, -1);
}

// 14) sum – clas? de echivalen??
TEST(CalculatorTests, Sum_ArrayOfValues) {
    double vals[] = { 1,2,3,4 };
    double s = sum(vals, 4);
    ASSERT_DOUBLE_EQ(s, 10);
}

// 15) average normal – arr valid, size > 0
TEST(CalculatorTests, Average_NormalCase) {
    double vals[] = { 2,4,6,8 };
    double r = 0;
    CalcStatus st = average(vals, 4, &r);
    ASSERT_EQ(st, CALC_OK);
    ASSERT_DOUBLE_EQ(r, 5);
}

// 16) average cu size <= 0
TEST(CalculatorTests, Average_SizeZero_ReturnsInvalidInput) {
    double vals[] = { 1,2,3 };
    double r = 123;
    CalcStatus st = average(vals, 0, &r);
    ASSERT_EQ(st, CALC_INVALID_INPUT);
}

// 17) average cu arr = NULL
TEST(CalculatorTests, Average_NullPointer_ReturnsInvalidInput) {
    double r = 0;
    CalcStatus st = average(nullptr, 5, &r);
    ASSERT_EQ(st, CALC_INVALID_INPUT);
}

// 18) factorial overflow 
TEST(CalculatorBugTests, Factorial_Overflow_WithStub) {
    StubCalculator stub;
    double val = stub.add(100, 200);
    CalcStatus st;
    long long r = factorial(25, &st);
    ASSERT_EQ(st, CALC_INVALID_INPUT);
    (void)r; (void)val;
}

// 19) 0 la exponent negativ (1/0)
TEST(CalculatorBugTests, Power_ZeroNegativeExponent_ShouldNotBeValidButIs) {
    double r = power(0, -1);
    ASSERT_FALSE(std::isfinite(r));
}

// 20) average cu valori mari 
TEST(CalculatorBugTests, Average_LargeValues_ShouldDetectOverflowButDoesNot) {
    double vals[] = { 1e308, 1e308 };
    double r = 0;
    CalcStatus st = average(vals, 2, &r);
    ASSERT_DOUBLE_EQ(r, 1e308);
    ASSERT_EQ(st, CALC_INVALID_INPUT);
}