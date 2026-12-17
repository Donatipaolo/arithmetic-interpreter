
#include "../headers/lexer.h"
#include "../headers/parser.h"
#include "../headers/evaluator.h"

#include <stdio.h>
#include <string.h>
#include <math.h>
#include <time.h>

typedef enum {
    OUTPUT_EXPRESSION,
    OUTPUT_TOKENS,
    OUTPUT_TREE,
    OUTPUT_ALL
} OutputMode;


int main(int argc, char *argv[]) {

    time_t startTime = time(NULL);

    OutputMode mode = OUTPUT_EXPRESSION;
    char *expr = NULL;

    // Parse command line arguments
    if (argc == 2) {
        expr = argv[1];
    }
    else if (argc == 3) {

        if (strcmp(argv[1], "--tokens") == 0) {
            mode = OUTPUT_TOKENS;
        }
        else if (strcmp(argv[1], "--tree") == 0) {
            mode = OUTPUT_TREE;
        }
        else if (strcmp(argv[1], "--all") == 0) {
            mode = OUTPUT_ALL;
        }
        else {
            printf("Invalid option: %s\n", argv[1]);
            return 1;
        }

        expr = argv[2];
    }
    else {
        printf("Usage:\n");
        printf("  interpreter \"1+2*3\"\n");
        printf("  interpreter --tokens \"1+2*3\"\n");
        printf("  interpreter --tree \"1+2*3\"\n");
        printf("  interpreter --all \"1+2*3\"\n");
        return 1;
    }

    // Lexer
    ssize_t len = strlen(expr);
    Tokens *tokens = lex(expr, 0, len);

    if (tokens == nullpointer) {
        printf("Invalid Expression\n");
        return 1;
    }

    // Print tokens
    if (mode == OUTPUT_TOKENS || mode == OUTPUT_ALL) {
        printf("\nTokens:\n");
        printTokens(tokens, "");
    }

    // Parser
    Node *root = parse(tokens);

    if (root == nullpointer) {
        printf("\nInvalid Expression\n");
        return 1;
    }

    // Print tree
    if (mode == OUTPUT_TREE || mode == OUTPUT_ALL) {
        printf("\n\nTree:\n");
        printNode(root, "", 1);
    }

    // Evaluator
    float value = evaluate(root);

    if (isnan(value)) {
        printf("\nInvalid Expression\n");
        return 1;
    }

    // Always print expression and result
    printf("\nResult: %f\n", value);
    printf("Executed for: %lld\n",time(NULL) - startTime);

    return 0;
}
