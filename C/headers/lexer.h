#ifndef LEXER_H
#define LEXER_H

#include "./types.h"
#include <stdio.h>
#include <string.h>

Tokens* lex(char expr[],int start,ssize_t len);
Types parseType(char c);
int getBracketsEnd(char expr[],int start, int end);
void printTokens(Tokens *head,char* tabs);
void printToken(Token* token,char* tabs);
char* TypeToString(Types type);
bool isNullChar(char c);
bool addNumber(char number[],int index,Token* token);


#endif