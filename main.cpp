#include "functions.h"

#include <cstdlib>
#include <iostream>
#include <string>

int main(int argc, char* argv[]){
    if (argc == 3) {
        int ftype = atoi(argv[1]);
        int n = atoi(argv[2]);
        MathFunc* function = nullptr;

        switch(ftype) {
            case 0:
                function = new StepFunc();
                break;
            case 1:
                function = new CosFunc(2.0);
                break;
            case 2:
                function = new SinFunc(2.0);
                break;
            default:
                std::cout << "Niepoprawny typ funkcji";
                return 0;
        }

        if (function != nullptr){
            function->DFT(n);
            delete function;
        }
    }

    return 0;
}