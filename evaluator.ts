import { node } from "./parser";
export class Evaluator{
    constructor(){}

    public evaluate(n: node | undefined):number{
        if(n === undefined)
            return NaN;
        
        if(n.childs.length === 0){
            return Number(n.v);
        }

        let [left,right] = [n.childs[0],n.childs[1]];

        if(!left)
            return NaN;

        return this.getOp(n.v as string)(
            this.evaluate(left),
            this.evaluate(right)
        )
    }

    private getOp(op:string):(a:number,b:number)=>number{
        switch(op){
            case "+":
                return (a,b) => a+b;
            case "-":
                return (a,b) => a-b;
            case "*":
                return (a,b) => a*b;
            case "/":
                return (a,b) => a/b;
            case "()":
                return (a,b) => a;
        }

        return (a,b) => NaN;
    }


}
