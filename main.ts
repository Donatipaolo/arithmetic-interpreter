import { Lexer,Token } from "./lexer";
import { Parser,node } from "./parser";
import { Evaluator } from "./evaluator";
import { topDownPrintTree } from "../treeView";

const lexer = new Lexer();
const parser = new Parser();
const evaluator = new Evaluator();


const expr = "44+1*3-1*(3/((8*9+8)+45.01/2)+8)/34+21.56+(5/3)+5+1+2+3+4";
const mathExpr = 44+1*3-1*(3/((8*9+8)+45.01/2)+8)/34+21.56+(5/3)+5+1+2+3+4;

console.log("expression: ",expr);
const tokens: Token[] = lexer.lex(expr);

console.log(tokens);

const tree:node = parser.parse(tokens);
console.log("\nTree:")
topDownPrintTree(tree);

const result = evaluator.evaluate(tree);
console.log("Valore Valutato: ",result);
console.log("Valore esatto: ",mathExpr);
console.log("Uguali ",result === mathExpr);

