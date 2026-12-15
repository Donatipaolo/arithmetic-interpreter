#ifndef EVALUATOR_H
#define EVALUATOR_H

#include "./types.h"
#include <math.h>

//NAN for invalid Number

typedef float (*op_t)(float, float);

op_t getOp(char op);
float evaluate(Node* node);

#endif