import { UUID } from "node:crypto";
import { Token, Types } from "./lexer";

export type node = {
    v:string | number,
    childs: node[]
};

export class Parser{
    constructor(){}

    static NULLNode:node = {v: "invalid", childs: []};

    public parse(tokens: Token[] | undefined):node{

        //?Caso Base
        //?0 token : Errore ritorniamo un nodo nullo
        if(!tokens || tokens.length === 0)
            return Parser.NULLNode;

        //?Se è rimasto un solo token:
        if(tokens.length === 1){
            const token = tokens[0];
            if(!token)
                return Parser.NULLNode;

            //?se il token è un numero ritorniamo un nodo con il suo valore
            if(token.type === Types.number)
                return {v:Number(tokens[0]?.value),childs:[]};

            //?se il token è una parentesi creo un nuovo nodo con il contenuto delle parentesi
            if(token.type === Types.brakets){
                const node = this.parse(token?.inner);
                token.inner = undefined;
                return {v:token.value, childs:[node]};
            }

            return Parser.NULLNode;
                
        }

        //?Caso Induttivo
        //?Cerchiamo l'operatore con priorità minore
        const i = this.getMinOp(tokens);
        if(i === -1)
            return Parser.NULLNode;


        const rightSide = tokens.slice(i+1);
        const op = tokens[i];
        const leftSide = tokens.slice(0,i);

        if(!op || !rightSide || !leftSide)
            return Parser.NULLNode;

        return {
            v:op.value,
            childs:[
                this.parse(leftSide),
                this.parse(rightSide)
            ]
        }; 
    }

    private getMinOp(tokens:Token[]):number{
        return tokens.reduce((min,token,i,e)=>{
            if(token.type !== Types.operator)
                return min;

            min = min !== -1?min:i;
            const minToken = e[min];
            
            if(!minToken)
                return -1;

            if(
                this.getPriority(String(minToken?.value)) >=
                this.getPriority(String(token?.value))
            )
                return i;
            return min;
        },-1)
    }

    private getPriority(op:string | undefined){
        if(op === "+" || op === "-")
            return 0;

        if(op === "/" || op === "*")
            return 1;

        return -1;
    }
}