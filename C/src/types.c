#include "../headers/types.h"

//Inserimento in coda
void push(Element** head,ElementValue value){
    //Creo l'elemento
    Element* q = (Element*) malloc(sizeof(Element));
    q->next = nullpointer;
    q->value = value;

    //Se la lista è vuota lo inserisco in testa
    if(!*head){
        *head = q;
        return;
    }

    //Cerco la fine della lista
    Element* current = *head;
    //Arrivo all' ultima posizione
    while(current->next != nullpointer){
        current = current->next; 
    }

    current->next = q; //aggiungo il nodo in coda
}

//Lettura dell'ultimo elemento della coda
Element* tail(Element* head){
    if(!head)
        return nullpointer;

    Element* current = head;
    while(current->next != nullpointer){
        current = current->next;
    }
    return current;
}

Element* shift(Element** head){
    if(*head == nullpointer)
        return nullpointer;
    
    Element* q = (*head);
    (*head) = (*head)->next;
    return q;
}

Element* pop(Element** head){
    if(*head == nullpointer)
        return nullpointer;
    
    Element* current = *head;
    
    if((*head)->next == nullpointer){
        *head = nullpointer;
        return current;    
    }

    while(current->next->next != nullpointer){
        current = current->next;
    }

    Element* q = current->next;
    current->next = nullpointer;
    return q;
}


Element* split(Element** head, Element* element){
    Element* newHead = nullpointer;

    if(*head == nullpointer){
        return nullpointer;
    }
    
    if(*head == element){
        newHead = *head;
        *head = nullpointer;
    }

    Element* current = *head;
    while(current != nullpointer && current->next != element){
        current = current->next;
    }

    if(!current)
        return nullpointer;

    newHead = current->next;
    current->next = nullpointer;
    return newHead;
}
