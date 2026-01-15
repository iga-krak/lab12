#include "functions.h"

#include <string>
#include <cmath>

double MathFunc::Integrate() const {
    double sum = 0;
    double dx = 0.001;
    for (double x = 0; x <= 1.0; x += dx){
        sum += Calculate(x)*dx;
    }
    return sum;
}

void MathFunc::DFT(int n) const {
    for (int i = 0; i <= n; i++){
        double An = 0;
        double Bn = 0;
        if (i == 0){
            An = 0;
            Bn = this->Integrate();
        } else {
            SinFunc sinf(i);
            CosFunc cosf(i);

            MultiFunc fxsin(*this, sinf);
            MultiFunc fxcos(*this, cosf);

            An = 2 * fxsin.Integrate();
            Bn = 2 * fxcos.Integrate();
        }
        printf("%i %.3f %3f\n", i, An, Bn);
    }
}


// funkcja schodkowa
double StepFunc::Calculate(double x) const {
    if (x<0.5) return -1;
    else return 1;
}

MathFunc* StepFunc::Clone() const {
    return new StepFunc(*this);
}


// sinusy
SinFunc::SinFunc(int n_val){
    n = n_val;
}

double SinFunc::Calculate(double x) const {
    return sin(2*M_PI*n*x);
}

MathFunc* SinFunc::Clone() const {
    return new SinFunc(*this);
}


// cosinusy
CosFunc::CosFunc(int n_val){
    n = n_val;
}

double CosFunc::Calculate(double x) const {
    return cos(2*M_PI*n*x);
}

MathFunc* CosFunc::Clone() const {
    return new CosFunc(*this);
}


// multifunc
MultiFunc::MultiFunc(const MathFunc& a, const MathFunc& b) {
    fA = a.Clone();
    fB = b.Clone();
}

double MultiFunc::Calculate(double x) const {
    return fA->Calculate(x) * fB->Calculate(x);
}

MathFunc* MultiFunc::Clone() const {
    return new MultiFunc(*fA, *fB);;
}

MultiFunc::~MultiFunc() {
    if (fA) {
        delete fA;
    }
    if (fB) {
        delete fB;
    }
}
