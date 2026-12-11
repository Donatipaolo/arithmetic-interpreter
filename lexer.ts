
export enum Types{
    number = "NUMBER",
    operator = "OPERATOR",
    brakets = "BRAKETS",
    invalid = "INVALID"
}

export class Token{

    public type: Types;
    public value: string | number;
    public inner: Token[] | undefined;


    constructor(type:Types,value: string){
        //Creazione del token
        this.type = type;
        this.value = value;
    }

    //
    private static point:String = "";

    public updateValue(e : string){
        this.value = this.value as string + e;
    }

    
}

export class Lexer{

    constructor(){}

    //lex Function
    public lex(text:string):Token[]{
        //Indice dell'ultimo token
        let tokens:Token[] = [];

        for(let i = 0; i < text.length; i++){
            let c:string = String(text[i]);
            if(this.isNullChar(c))
                continue;

            if((this.isNumber(c) || c === ".") &&
                tokens.length !== 0 &&
                tokens[tokens.length-1] !== undefined &&
                tokens.slice(-1).pop()?.type === Types.number 
            )
                tokens[tokens.length - 1]?.updateValue(c);
            else{

                let token = new Token(this.getTypes(c),c);
                
                if(this.getTypes(c) === Types.brakets){
                    //Se il tipo è un braket allora trovo la parentesi di chiusura
                    let end = this.findEnd(text,i);

                    if(end === -1){
                        return [new Token(Types.invalid,"parentesi non bilanciate")];
                    }

                    token.value = "()";
                    token.inner = [];
                    token.inner.push(...this.lex(text.slice(i+1,end)));
                    i = end;
                }
                
                tokens.push(token);
            }
        }
        return tokens;
    }

    private isNumber(s:string | number | undefined):boolean{
        return !isNaN(Number(s));
    }

    private isNullChar(c:string):boolean{
        switch(c){
            case " ":
            case "\n":
                return true;
        }
        return false;
    }

    private getTypes(c:string):Types{
        if(this.isNumber(c))
            return Types.number;
        
        switch(c){
            case "+":
            case "-":
            case "/":
            case "*":
                return Types.operator;
        }

        if(c === "(")
            return Types.brakets;

        return Types.invalid;
    }

    private findEnd(e:string,start:number){
        let count = 1;
        for(let i = start+1; i < e.length; i++){
            if(e[i] === "(")
                count++;
            
            if(e[i] === ")")
                count--;

            if(count === 0)
                return i;
        }

        return -1;
    }

}
