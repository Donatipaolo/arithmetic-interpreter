#include "../headers/lexer.h"
//Lexer
//Componente che prende in input una stringa e restituisce un array di token
//Functions:
//- lex
//- funzione di update per i number
//- printToken

Tokens* lex(char expr[],int start,ssize_t len){
    //Inizializzo una lista di token
    Tokens* tokens = nullpointer;
    ElementValue value; 
    Token* token = &value.token;;

    //Buffer utilizzato per salvare temporaneamente il numero
    char number[len+1];
    number[len] = '\0';
    int number_index = 0;

    if(len <= 0)
        return nullpointer; 

    for(int i = start; i < start+len; i++){
        Types type = parseType(expr[i]);

        if(isNullChar(expr[i]))
            continue;

        if(type == INVALID)
            return nullpointer;

        if(type == NUMBER){
            number[number_index] = expr[i];
            number_index++;
            continue;
        }
        
        if(number_index != 0){
            //aggiunta del numero come float
            number[number_index] = '\0';

            if(!addNumber(number,number_index,token))
                return nullpointer;

            push((Element**)&tokens,value);
            //resetto l'indice del numero
            number_index = 0;
        }

        if(type == OPERATOR){
            token->value.text[0] = expr[i];
            token->value.text[1] = '\0'; //End of string char
        }

        if(type == BRACKETS){
            //Identifico la sua fine
            int end = getBracketsEnd(expr,i,i+len-1);
            if(end == -1)
                return nullpointer;

            //prendo la lista dei token all'interno della parentesi 
            token->value.childs = lex(expr,i+1,end-(i+1));
            
            if(token->value.childs == nullpointer)
                return nullpointer;
            
            //inizio a controllare i token successivi
            //dal carattere dopo la chiusura della parentesi
            i = end;
        }
        
        //Inserisco il tipo corretto al token
        token->type = type;

        //Aggiungo il token nella lista dei token
        push((Element**)&tokens,value);
    }

    //alla fine ripetiamo il controllo e aggiungiamo l'ultimo carattere se è un numero
    if(number_index != 0){
        //aggiunta del numero come float
        number[number_index] = '\0';

        if(!addNumber(number,number_index,token))
            return nullpointer;

        push((Element**)&tokens,value);
        //resetto l'indice del numero
        number_index = 0;
    }
    return tokens;
}

Types parseType(char c){
    switch(c){
        case '+':
        case '-':
        case '*':
        case '/':
            return OPERATOR;
        
        case '(':
            return BRACKETS;
    }

    if ((c >= '0' && c <= '9') || c == '.') {
        return NUMBER;
    }

    return INVALID;
}

int getBracketsEnd(char expr[],int start, int end){
    int count = 1;
    for(int i = start+1;i <= end; i++){
        if(expr[i] == '(')
            count++;

        if(expr[i] == ')')
            count--;

        if(count == 0)
            return i;
    }
    return -1;
}

void printTokens(Tokens *head,char* tabs){
    Element* current = (Element*) head;
    while(current != nullpointer){
        printToken(&current->value.token,tabs);
        current = current->next;
    }
}

void printToken(Token* token,char* tabs){
    char* type = TypeToString(token->type);
    
    printf("\n%s{\n",tabs);
    printf("%s   type: \033[33m%s\033[0m\n",tabs,type); //yellow
    printf("%s   value: ",tabs);

    printf("\033[31m"); //Red

    if(token->type == NUMBER)
        printf("%f",token->value.number);
    
    if(token->type == OPERATOR)
        printf("%s",token->value.text);

    if(token->type == INVALID)
        printf("-");

    printf("\033[0m");//reset
    if(token->type == BRACKETS){
        size_t oldLen = strlen(tabs);

        char newTabs[oldLen + 2];

        //work just for windows : strcpy_s(newTabs, oldLen + 1, tabs);
        snprintf(newTabs,oldLen+2,"%s\t",tabs);

        printTokens(token->value.childs, newTabs);
    }
    printf("\n%s}",tabs);
}

char* TypeToString(Types type){
    switch(type){
        case NUMBER:
            return "NUMBER";
        case OPERATOR:
            return "OPERATOR";
        case BRACKETS:
            return "BRACKETS";
        case INVALID:
            return "INVALID";
    }
    return "INVALID";
}

bool isNullChar(char c){
    switch(c){
        case ' ':
        case '\n':
        case '\t':
        case '\0':
        return true;
    }
    return false;
}

bool addNumber(char number[],int index,Token* token){
    //aggiunta del numero come float
    number[index] = '\0';
    
    char* end;
    token->type = NUMBER;
    token->value.number = strtof(number,&end);

    if(*end != '\0')
        return false;
    
    return true;
}

