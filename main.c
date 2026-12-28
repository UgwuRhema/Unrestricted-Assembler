#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define T_EOF    0
#define T_IDENT  1
#define T_NUMBER 2
#define T_STRING 3
#define T_CHAR   4

struct Token {
	int type;
	char text[64];
	long value;
	char ch;
};

struct Lexer {
	const char *src;
	int pos;
};

static int
lx_peek(struct Lexer *lx)
{
	return lx->src[lx->pos] ? (unsigned char)lx->src[lx->pos] : -1;
}

static int
lx_get(struct Lexer *lx)
{
	int c;
	c = lx_peek(lx);
	if (c >= 0) lx->pos++;
	return c;
}

static struct Token
make_tok(int type)
{
	struct Token t;
	memset(&t, 0, sizeof t);
	t.type = type;
	return t;
}

static void
skip_trivia(struct Lexer *lx)
{
    char c;
    if (!lx) return;
    /*im really wondering if i should  just discard these vals*/
    if (!lx) return;
    for (;;) {
        c = lx_peek(lx); /*get current char*/
        if (c == ' ' || c == '\t') {
            (void)lx_get(lx); /*am i supposed to discard it?*/
            continue;
        }
        if (c == ';') {
            (void)lx_get(lx);
            while (lx_peek(lx) > 0 && lx_peek(lx) != '\n')
                (void)lx_get(lx);
            continue;
        }
        return;
    }
}

static struct Token
read_ident(struct Lexer *lx)
{
    struct Token t;
    int n, c;
    t = make_tok(T_IDENT);
    n = 0;
    while ((c = lx_peek(lx)) >= 0 &&
           (isalnum(c) || c == '_' || c == '.' || c == '$'))
    {
        if ((size_t)n < (sizeof t.text) - 1)
            t.text[n++] = lx_get(lx);
        else
            (void)lx_get(lx);
    }
    t.text[n] = '\0';
    return t;
}

int
is_hex(int c)
{
    if (c < 0) return -1;
    if (isdigit(c)) return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

int
is_hex_val(int c)
{
    return is_hex(c) >= 0;
}

static struct Token
read_number(struct Lexer *lx)
{
    struct Token t;
    int curr;
    t = make_tok(T_NUMBER);
    curr = lx_get(lx); /* first digit */
    if (curr == '0' && (lx_peek(lx) == 'X' || lx_peek(lx) == 'x')) {
        (void)lx_get(lx); /* skip x */
        while (is_hex_val(lx_peek(lx)))
            t.value = t.value * 16 + is_hex(lx_get(lx));
    } else {
        t.value = curr - '0';
        while (lx_peek(lx) >= '0' && lx_peek(lx) <= '9')
            t.value = t.value * 10 + (lx_get(lx) - '0');
    }
    return t;
}

static struct Token read_string(struct Lexer *lx)
{
    struct Token t;
    int n, c;
    t = make_tok(T_STRING);
    n = 0;
    /* opening quote already consumed by next_token */
    while ((c = lx_peek(lx)) >= 0 && c != '"' && c != '\n')
    {
        if (c == '\\')
        {
            (void)lx_get(lx);
            c = lx_get(lx);
            if (c == 'n') c = '\n';
            else if (c == 't') c = '\t';
            else if (c == '0') c = '\0';
            else if (c < 0) break;
        }
        else
            c = lx_get(lx);
        if ((size_t)n < (sizeof t.text) - 1)
            t.text[n++] = (char)c;
    }
    if (lx_peek(lx) == '"')
        (void)lx_get(lx);
    t.text[n] = '\0';
    return t;
}

static struct Token next_token(struct Lexer *lx)
{
	struct Token t;
	int c;
	skip_trivia(lx);
	c = lx_peek(lx);
	if (c < 0) return make_tok(T_EOF);
	if (isalpha(c) || c == '_' || c == '.') return read_ident(lx);
	if (isdigit(c)) return read_number(lx);
	if (c == '"') { lx_get(lx); return read_string(lx); }
	t = make_tok(T_CHAR);
	t.ch = lx_get(lx);
	return t;
}

static void print_token(struct Token *t)
{
	if (t->type == T_IDENT) printf("IDENT \"%s\"\n", t->text);
	else if (t->type == T_NUMBER) printf("NUMBER %ld\n", t->value);
	else if (t->type == T_STRING) printf("STRING \"%s\"\n", t->text);
	else if (t->type == T_CHAR) printf("CHAR '%c'\n", t->ch);
	else printf("EOF\n");
}

int main(int argc, char **argv)
{
	FILE *in;
	char line[512];
	int n, guard;
	struct Lexer lx;
	struct Token t;
	if (argc < 2) { fprintf(stderr, "usage: uas <file>\n"); exit(1); }
	in = fopen(argv[1], "r");
	if (!in) { perror(argv[1]); exit(1); }
	n = 0;
	while (fgets(line, sizeof line, in)) {
		printf("%d|\n", ++n);
		lx.src = line; lx.pos = 0; guard = 0;
		while (guard++ < 64) {
			t = next_token(&lx);
			print_token(&t);
			if (t.type == T_EOF) break;
		}
	}
	fclose(in);
	return 0;
}
