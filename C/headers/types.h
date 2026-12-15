#ifndef TYPES_H
#define TYPES_H

#include <unistd.h>
#include <stdlib.h>

#define true 1
#define false 0
#define bool int
#define nullpointer NULL

typedef enum{
    NUMBER,
    OPERATOR,
    BRACKETS,
    INVALID
}Types;

////// Value //////
typedef struct Tokens Tokens;
typedef struct Node Node;

typedef union{
    float number;
    char text[8];
    Tokens* childs;
}Value;

////// Tree //////

//Lista di nodi

struct Node{
    //Tipo del contenuto del nodo
    Types type;
    Value value;

    //nodi figlio
    Node** childs;
    size_t n_childs;   
};

//Se non sono presenti facciamo il casting su leaves
typedef struct{
    Types type;
    Value value;
}Leaf;

////// Token //////
typedef struct {
    Types type;
    Value value;
}Token ;

struct Tokens{
    Tokens* next;
    Token value;
};

/// Funzione per le liste:
typedef union{
    Node node;
    Token token;
}ElementValue;

typedef struct Element Element;

struct Element{
    struct Element* next;
    ElementValue value;
};

//Inserimento in coda
void push(Element** head,ElementValue value);
Element* pop(Element** head);
Element* shift(Element** head);
Element* split(Element** head, Element* element);

#endif