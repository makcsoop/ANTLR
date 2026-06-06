grammar SimpleProgram;

// Правила лексического анализа
IF     : 'if';
THEN   : 'then';
ELSE   : 'else';
ENDIF  : 'endif';
PRINT  : 'print';
WHILE  : 'while';
DO     : 'do';
DONE   : 'done';
DIV    : 'div';
MOD    : 'mod';

FOR    : 'for';
TO     : 'to';
STEP   : 'step';

AND    : 'and';
OR     : 'or';
NOT    : 'not';

ID     : [a-zA-Z_][a-zA-Z0-9_]*;
NUMBER : [0-9]+ ('.' [0-9]+)?;   // поддержка целых и вещественных чисел
WS     : [ \t\r\n]+ -> skip;     // пропуск пробелов и переносов строк


// Правила синтаксического анализа
program      : (statement ';')* EOF?;
statement    : assignStmt | ifStmt | print | whileStmt | forStmt ;
assignStmt   : ID '=' expression ;
ifStmt       : IF condition THEN program ELSE program ENDIF ;
whileStmt    : WHILE condition DO program DONE;
forStmt      : FOR ID '=' expression TO expression (STEP expression)? DO program DONE;
condition    : comparison ((AND | OR) comparison)*;
comparison   : expression ('>' | '<' | '>=' | '<=' | '==' | '!=') expression | NOT comparison;
expression   : term (('+' | '-') term)* ;  
term         : factor (('*' | '/') factor)* ;
factor       : ID | NUMBER | '(' expression ')';
print        : PRINT expression;

