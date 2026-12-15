#include "../headers/evaluator.h"


float evaluate(Node* node){
    if(node == nullpointer){
        return NAN;
    }

    if(node->n_childs == 0){
        if(node->type != NUMBER)
            return NAN;
        
        return node->value.number;
    }

    
    //nel resto dei casi
    float leftSide = evaluate(node->childs[0]);

    if(node->type == BRACKETS)
        return leftSide;

    float rightSide = evaluate(node->childs[1]);

    if(rightSide == NAN || leftSide == NAN)
        return NAN;

    return getOp(node->value.text[0])(
            leftSide,
            rightSide
    );
}


//functions
float sum(float a, float b){
    return a+b;
}

float diff(float a, float b){
    return a-b;
}

float mul(float a, float b){
    return a*b;
}

float divide(float a, float b){
    return a/b;
}


op_t getOp(char op){
    switch(op){
        case '+':
            return sum;
        case '-':
            return diff;
        case '*':
            return mul;
        case '/':
            return divide;
    }

    return sum; //not possible
}