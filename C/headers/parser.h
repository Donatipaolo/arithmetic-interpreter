#ifndef PARSER_H
#define PARSER_H

#include "./types.h"
#include <stdio.h>

//Functions
Node* parse(Tokens* tokens);
Tokens* lowerPriorityOperator(Tokens *tokens);
int getPriority(char op);

//print function
void printNode(Node* node, const char* prefix, int isLast);



#endif