// Curve.h
#pragma once
#include "vector.h"
#include <vector>

class Curve {
public:
    virtual ~Curve() {}
    virtual double begin() const;                  
    virtual double end() const;                    
    virtual vector<2> operator()(double u) const; 
};
