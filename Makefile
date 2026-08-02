all: orthiscript

lex.yy.c: lexer.l
	flex lexer.l

parser.tab.c parser.tab.h: parser.y
	bison -d parser.y

orthiscript: lex.yy.c parser.tab.c ast.c main.c parser.tab.h ast.h
	gcc -o orthiscript lex.yy.c parser.tab.c ast.c main.c -lfl

clean:
	rm -f orthiscript lex.yy.c parser.tab.c parser.tab.h