// Interpretador Léxico (lexer/tokenizer)
// https://en.wikipedia.org/wiki/Interpreter_(computing)

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

typedef enum {
    TOKEN_NUMERO,
    TOKEN_MAIS,
    TOKEN_MENOS,
    TOKEN_MULT,
    TOKEN_DIV,
    TOKEN_ABRE_PAREN,
    TOKEN_FECHA_PAREN,
    TOKEN_EOF,
    TOKEN_ERRO
} TokenType;

typedef struct {
    TokenType tipo;
    double valor;
} Token;

typedef struct {
    const char *texto;
    int pos;
    char atual;
} Lexer;

void avancar(Lexer * lexer){
    lexer->pos++;

    if(lexer->texto[lexer->pos] != '\0') lexer->atual = lexer -> texto[lexer->pos];
    else lexer->atual='\0';
}

void pular_espacos(Lexer *lexer){
    while(lexer->atual && isspace(lexer->atual)) avancar(lexer);
}

Token numero(Lexer *lexer){
    char buffer[64];
    int i = 0;

    while(isdigit(lexer->atual) || lexer->atual=='.'){
        buffer[i++] = lexer->atual;
        avancar(lexer);
    }

    buffer[i] = '\0';

    Token token;
    token.tipo = TOKEN_NUMERO;
    token.valor = atol(buffer);

    return token;

}

Token proximo_token(Lexer *lexer){
    printf("Char atual: '%c'\n",lexer->atual);
    while(lexer->atual){
        if(isspace(lexer->atual)){
            pular_espacos(lexer);
            continue;
        }

        if(isdigit(lexer->atual) || lexer->atual == '.') return numero(lexer);

        Token token;
        token.valor = 0;

        switch(lexer->atual){
            case '+':
                avancar(lexer);
                token.tipo = TOKEN_MAIS;
                return token;
            case '-':
                avancar(lexer);
                token.tipo = TOKEN_MENOS;
                return token;

            case '*':
                avancar(lexer);
                token.tipo = TOKEN_MULT;
                return token;

            case '/':
                avancar(lexer);
                token.tipo = TOKEN_DIV;
                return token;

            case '(':
                avancar(lexer);
                token.tipo = TOKEN_ABRE_PAREN;
                return token;
            
            case ')':
                avancar(lexer);
                token.tipo = TOKEN_FECHA_PAREN;
                return token;

            default:
                avancar(lexer);
                token.tipo = TOKEN_ERRO;
                return token;

        }

    }

    Token eof;
    eof.tipo = TOKEN_EOF;
    eof.valor = 0;
    return eof;
}

const char *nome_token(TokenType tipo){
    // Alternar
    switch(tipo){
        case TOKEN_NUMERO: return "NUMERO";
        case TOKEN_MAIS: return "MAIS";
        case TOKEN_MENOS: return "MENOS";
        case TOKEN_MULT: return "MULT";
        case TOKEN_DIV: return "DIV";
        case TOKEN_ABRE_PAREN: return "ABRE_PAREN";
        case TOKEN_FECHA_PAREN: return "FECHA_PAREN";
        case TOKEN_EOF: return "EOF";
        default: return "ERRO";
    }
}

int main(){
    
    char entrada[256];

    printf("Expressao: ");
    fgets(entrada, sizeof(entrada),stdin);

    Lexer lexer;
    lexer.texto = entrada;
    lexer.pos = 0;
    lexer.atual = entrada[0];

    Token token;

    do{
        token = proximo_token(&lexer);

        if(token.tipo == TOKEN_NUMERO) printf("%s{%.2f}\n", nome_token(token.tipo),token.valor);
        else printf("%s\n",nome_token(token.tipo));

    }while(token.tipo != TOKEN_EOF && token.tipo != TOKEN_ERRO);

    return 0;
}