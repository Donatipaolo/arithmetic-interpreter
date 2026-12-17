#include "../headers/parser.h"

//Parser
//Definizione per induzione

//Node:
// struct Node{
//     //Tipo del contenuto del nodo
//     Types type;
//     Value value;
//     Nodes childs;   
// };

Node* parse(Tokens* tokens){

    //?Caso base:
    //? nessun token -> nullpointer
    //? un solo token -> 
    //?         il suo valore se è un numero 
    //?         il parse del suo contenuto se è un brackets
    //?         altrimenti nullpointer
    
    //Lista vuota
    if(tokens == nullpointer)
        return nullpointer;
    
    
    //Creazione del nodo
    Node* node = (Node*)malloc(sizeof(Node));
    node->childs = nullpointer;
    node->n_childs = 0;
    
    //è rimasto un solo elemento
    if(tokens->next == nullpointer){
        //Number
        if(tokens->value.type == NUMBER){
            node->type = NUMBER;
            node->value.number = tokens->value.value.number;
            return node;
        }

        if(tokens->value.type == BRACKETS){
            node->type = BRACKETS;
            //Creo spazio per il nodo
            node->childs = (Node**)malloc(sizeof(Node**));

            //Aggiungo il nodo
            node->childs[0] = parse(tokens->value.value.childs);

            if(node->childs != nullpointer){
                node->n_childs = 1;
            }
            return node;
        }

        free(node);
        return nullpointer;
    }

    //?Caso induttivo
    //?Trovo l'operatore con priorità minore
    Tokens* op = lowerPriorityOperator(tokens);

    if(op == nullpointer){
        free(node);
        return nullpointer;
    }

    //Divido la lista in due
    Tokens* rightSide = (Tokens*)split((Element**)&tokens,(Element*)op);
    op = (Tokens*)shift((Element**)&rightSide);
    Tokens* leftSide = tokens;

    if(!(rightSide && op && leftSide)){
        free(node);
        return nullpointer;
    }

    //faccio il parse del resto dei token
    node->n_childs = 2;
    node->type = OPERATOR;
    node->value.text[0] = op->value.value.text[0]; //Inserisco l'operatore nel nodo

    //Creo spazio
    node->childs = (Node**)malloc(2*sizeof(Node**));
    Node* leftNode = parse(leftSide);
    Node* rightNode = parse(rightSide);

    //Aggiungo i nodi
    node->childs[0] = leftNode;
    node->childs[1] = rightNode;
    
    return node;
}

Tokens* lowerPriorityOperator(Tokens* head){
    
    if(head == nullpointer)
        return nullpointer;

    Tokens* min = nullpointer;
    Tokens* current = head;
    while(current != nullpointer){
        if(current->value.type == OPERATOR){
            if(
                min == nullpointer ||
                getPriority(min->value.value.text[0]) >=
                getPriority(current->value.value.text[0])
            )
                min = current;
        }

        current = current->next;
    }

    return min;
}

int getPriority(char op){
    if(op == '+' || op == '-')
        return 0;
    if(op == '/' || op == '*')
        return 1;
    return 2; //impossibile
}

void printNode(Node* node, const char* prefix, int isLast) {

    if (node == NULL) {
        printf("%sNULL NODE\n", prefix);
        return;
    }  

    printf("%s", prefix);

    if (strlen(prefix) > 0) {
        printf("%s", isLast ? "`-- " : "|-- ");
    }

    switch(node->type) {
        case NUMBER:
            printf("%f\n", node->value.number);
            break;

        case OPERATOR:
            printf("%s\n", node->value.text);
            break;

        case BRACKETS:
            printf("()\n");
            break;

        case INVALID:
            printf("Invalid\n");
            break;
    }

    for(size_t i = 0; i < node->n_childs; i++) {

        size_t last = (i == node->n_childs - 1);

        char newPrefix[1024];

        snprintf(
            newPrefix,
            sizeof(newPrefix),
            "%s%s",
            prefix,
            isLast ? "    " : "|   "
        );

        printNode(node->childs[i], newPrefix, last);
    }
}
