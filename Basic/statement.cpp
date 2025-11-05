/*
 * File: statement.cpp
 * -------------------
 * This file implements the constructor and destructor for
 * the Statement class itself.  Your implementation must do
 * the same for the subclasses you define for each of the
 * BASIC statements.
 */

#include "statement.hpp"


/* Implementation of the Statement class */

int stringToInt(std::string str);

Statement::Statement() = default;

Statement::~Statement() = default;

/* Implementation of RemStatement */
RemStatement::RemStatement() {}

RemStatement::~RemStatement() {}

void RemStatement::execute(EvalState &state, Program &program) {
    // REM statements do nothing
}

/* Implementation of LetStatement */
LetStatement::LetStatement(Expression *exp) : exp(exp) {}

LetStatement::~LetStatement() {
    delete exp;
}

void LetStatement::execute(EvalState &state, Program &program) {
    exp->eval(state);
}

/* Implementation of PrintStatement */
PrintStatement::PrintStatement(Expression *exp) : exp(exp) {}

PrintStatement::~PrintStatement() {
    delete exp;
}

void PrintStatement::execute(EvalState &state, Program &program) {
    int value = exp->eval(state);
    std::cout << value << std::endl;
}

/* Implementation of InputStatement */
InputStatement::InputStatement(std::string var) : var(var) {}

InputStatement::~InputStatement() {}

void InputStatement::execute(EvalState &state, Program &program) {
    std::string input;
    getline(std::cin, input);

    // Validate input is an integer
    try {
        int value = stringToInteger(input);
        state.setValue(var, value);
    } catch (...) {
        error("INVALID NUMBER");
    }
}

/* Implementation of EndStatement */
EndStatement::EndStatement() {}

EndStatement::~EndStatement() {}

void EndStatement::execute(EvalState &state, Program &program) {
    throw ErrorException(""); // Special case to signal program end
}

/* Implementation of GotoStatement */
GotoStatement::GotoStatement(int lineNumber) : lineNumber(lineNumber) {}

GotoStatement::~GotoStatement() {}

void GotoStatement::execute(EvalState &state, Program &program) {
    if (!program.hasLine(lineNumber)) {
        error("LINE NUMBER ERROR");
    }
    throw lineNumber; // Special case to signal line jump
}

/* Implementation of IfStatement */
IfStatement::IfStatement(Expression *lhs, std::string op, Expression *rhs, int targetLine)
    : lhs(lhs), op(op), rhs(rhs), targetLine(targetLine) {}

IfStatement::~IfStatement() {
    delete lhs;
    delete rhs;
}

void IfStatement::execute(EvalState &state, Program &program) {
    int leftValue = lhs->eval(state);
    int rightValue = rhs->eval(state);

    bool condition = false;
    if (op == "=") condition = (leftValue == rightValue);
    else if (op == "<") condition = (leftValue < rightValue);
    else if (op == ">") condition = (leftValue > rightValue);
    else if (op == "<=") condition = (leftValue <= rightValue);
    else if (op == ">=") condition = (leftValue >= rightValue);
    else if (op == "<>") condition = (leftValue != rightValue);
    else error("SYNTAX ERROR");

    if (condition) {
        if (!program.hasLine(targetLine)) {
            error("LINE NUMBER ERROR");
        }
        throw targetLine; // Special case to signal line jump
    }
}

/* Implementation of parseStatement function */
Statement *parseStatement(TokenScanner &scanner) {
    std::string token = scanner.nextToken();

    if (token == "REM") {
        // Skip the rest of the comment
        while (scanner.hasMoreTokens()) {
            scanner.nextToken();
        }
        return new RemStatement();
    }
    else if (token == "LET") {
        Expression *exp = parseExp(scanner);
        return new LetStatement(exp);
    }
    else if (token == "PRINT") {
        Expression *exp = parseExp(scanner);
        return new PrintStatement(exp);
    }
    else if (token == "INPUT") {
        std::string var = scanner.nextToken();
        if (scanner.getTokenType(var) != WORD) {
            error("SYNTAX ERROR");
        }
        return new InputStatement(var);
    }
    else if (token == "END") {
        return new EndStatement();
    }
    else if (token == "GOTO") {
        std::string lineStr = scanner.nextToken();
        if (scanner.getTokenType(lineStr) != NUMBER) {
            error("SYNTAX ERROR");
        }
        int lineNumber = stringToInteger(lineStr);
        return new GotoStatement(lineNumber);
    }
    else if (token == "IF") {
        // Parse IF statement: IF expression operator expression THEN lineNumber
        // Use readE directly to parse expressions without consuming all tokens
        Expression *lhs = readE(scanner);

        std::string op = scanner.nextToken();

        // Validate operator
        if (op != "=" && op != "<" && op != ">" && op != "<=" && op != ">=" && op != "<>") {
            delete lhs;
            error("SYNTAX ERROR");
        }

        Expression *rhs = readE(scanner);

        std::string thenToken = scanner.nextToken();
        if (thenToken != "THEN") {
            delete lhs;
            delete rhs;
            error("SYNTAX ERROR");
        }

        std::string lineStr = scanner.nextToken();
        if (scanner.getTokenType(lineStr) != NUMBER) {
            delete lhs;
            delete rhs;
            error("SYNTAX ERROR");
        }

        int targetLine = stringToInteger(lineStr);
        return new IfStatement(lhs, op, rhs, targetLine);
    }
    else {
        error("SYNTAX ERROR");
        return nullptr; // Unreachable
    }
}
