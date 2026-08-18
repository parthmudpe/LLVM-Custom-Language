# XLang Grammar

## 1. Program

program ::= statement*

## 2. Statements

statement ::= variable_declaration
            | assignment
            | print_statement
            | if_statement
            | while_statement

## 3. Variable Declaration

variable_declaration ::= "let" identifier "=" expression ";"

## 4. Assignment

assignment ::= identifier "=" expression ";"

## 5. Print

print_statement ::= "print" "(" expression ")" ";"

## 6. If Statement

if_statement ::= "if" "(" expression ")" "{" statement* "}"

## 7. While Statement

while_statement ::= "while" "(" expression ")" "{" statement* "}"

## 8. Expressions

expression ::= comparison

comparison ::= term (comparison_operator term)*

comparison_operator ::= "<"
                     | ">"
                     | "<="
                     | ">="
                     | "=="
                     | "!="

term ::= factor (("+" | "-") factor)*

factor ::= primary (("*" | "/" | "%") primary)*

primary ::= number
          | identifier
          | "(" expression ")"

## 9. Tokens

identifier ::= letter (letter | digit)*

number ::= digit+

letter ::= "a"..."z" | "A"..."Z" | "_"

digit ::= "0"..."9"