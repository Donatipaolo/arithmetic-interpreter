import { Lexer,Token } from "./lexer";
import { Parser,node } from "./parser";
import { Evaluator } from "./evaluator";
import { topDownPrintTree } from "./treeView";
import PromptSync from "prompt-sync"

const lexer = new Lexer();
const parser = new Parser();
const evaluator = new Evaluator();
const prompt = PromptSync();

const expr:string = String(prompt("Inserisci un'espressione > "));

console.log("Expression: ",expr);
const tokens: Token[] = lexer.lex(expr);

console.log("\nTokens:\n", tokens);

const tree:node = parser.parse(tokens);
console.log("\nTree:")
topDownPrintTree(tree);

const result = evaluator.evaluate(tree);
console.log("\nRisultato: ",result);
