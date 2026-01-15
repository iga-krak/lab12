#ifndef FUNCTIONS_H
#define FUNCTIONS_H

class MathFunc {
public:
    MathFunc() {};
    virtual double Calculate(double x) const = 0;
    double Integrate() const;
    void DFT(int n) const;
    virtual MathFunc* Clone() const = 0;
    virtual ~MathFunc() {};
};

class StepFunc: public MathFunc {
public:
    StepFunc() {};
    double Calculate(double x) const override;
    MathFunc* Clone() const override;
};

class SinFunc: public MathFunc {
private:
    int n;
public:
    SinFunc(int n);
    double Calculate(double x) const override;
    MathFunc* Clone() const override;
};

class CosFunc: public MathFunc {
private:
    int n;
public:
    CosFunc(int n);
    double Calculate(double x) const override;
    MathFunc* Clone() const override;
};

class MultiFunc: public MathFunc {
    MathFunc *fA, *fB;
public:
    MultiFunc(const MathFunc& a, const MathFunc& b);
    double Calculate(double x) const override;
    MathFunc* Clone() const override;
    ~MultiFunc();
};

#endif