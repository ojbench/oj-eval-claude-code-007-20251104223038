/*
 * File: Basic.cpp
 * ---------------
 * This file is the starter project for the BASIC interpreter.
 */

#include <cctype>
#include <iostream>
#include <string>
#include <cstdlib>
#include "exp.hpp"
#include "parser.hpp"
#include "program.hpp"
#include "statement.hpp"
#include "evalstate.hpp"
#include "Utils/error.hpp"
#include "Utils/tokenScanner.hpp"
#include "Utils/strlib.hpp"


/* Function prototypes */

void processLine(std::string line, Program &program, EvalState &state);

/* Main program */

int main() {
    EvalState state;
    Program program;
    //cout << "Stub implementation of BASIC" << endl;
    while (true) {
        try {
            std::string input;
            getline(std::cin, input);
            if (input.empty())
                continue;
            processLine(input, program, state);
        } catch (ErrorException &ex) {
            std::cout << ex.getMessage() << std::endl;
        }
    }
    return 0;
}

/*
 * Function: processLine
 * Usage: processLine(line, program, state);
 * -----------------------------------------
 * Processes a single line entered by the user.  In this version of
 * implementation, the program reads a line, parses it as an expression,
 * and then prints the result.  In your implementation, you will
 * need to replace this method with one that can respond correctly
 * when the user enters a program line (which begins with a number)
 * or one of the BASIC commands, such as LIST or RUN.
 */

void processLine(std::string line, Program &program, EvalState &state) {
    TokenScanner scanner;
    scanner.ignoreWhitespace();
    scanner.scanNumbers();
    scanner.setInput(line);

    // Check if line starts with a number (program line)
    std::string firstToken = scanner.nextToken();
    if (scanner.getTokenType(firstToken) == NUMBER) {
        scanner.saveToken(firstToken);

        // Get line number
        std::string lineNumberStr = scanner.nextToken();
        int lineNumber = stringToInteger(lineNumberStr);

        // If no more tokens, remove the line
        if (!scanner.hasMoreTokens()) {
            program.removeSourceLine(lineNumber);
            return;
        }

        // Add or replace the program line
        program.addSourceLine(lineNumber, line);

        // Parse and store the statement
        try {
            Statement *stmt = parseStatement(scanner);
            program.setParsedStatement(lineNumber, stmt);
        } catch (ErrorException &ex) {
            std::cout << ex.getMessage() << std::endl;
        }
    } else {
        // Direct command
        scanner.saveToken(firstToken);

        std::string command = scanner.nextToken();

        if (command == "RUN") {
            // Execute the stored program
            int currentLine = program.getFirstLineNumber();
            while (currentLine != -1) {
                Statement *stmt = program.getParsedStatement(currentLine);
                if (stmt != nullptr) {
                    try {
                        stmt->execute(state, program);
                        currentLine = program.getNextLineNumber(currentLine);
                    } catch (int targetLine) {
                        // GOTO or IF-THEN jump
                        currentLine = targetLine;
                    } catch (ErrorException &ex) {
                        // END statement or other error
                        if (ex.getMessage() != "") {
                            std::cout << ex.getMessage() << std::endl;
                        }
                        break;
                    }
                } else {
                    currentLine = program.getNextLineNumber(currentLine);
                }
            }
        } else if (command == "LIST") {
            // List all program lines
            program.listAllLines();
        } else if (command == "CLEAR") {
            // Clear program and variables
            program.clear();
            state.Clear();
        } else if (command == "QUIT") {
            // Exit the interpreter
            exit(0);
        } else if (command == "HELP") {
            // Display help (optional)
            std::cout << "BASIC Interpreter Commands:" << std::endl;
            std::cout << "  RUN - Execute stored program" << std::endl;
            std::cout << "  LIST - Display program lines" << std::endl;
            std::cout << "  CLEAR - Clear program and variables" << std::endl;
            std::cout << "  QUIT - Exit interpreter" << std::endl;
            std::cout << "  HELP - Display this help" << std::endl;
        } else {
            // Try to parse as a direct statement
            scanner.saveToken(command);
            try {
                Statement *stmt = parseStatement(scanner);
                stmt->execute(state, program);
                delete stmt;
            } catch (ErrorException &ex) {
                std::cout << ex.getMessage() << std::endl;
            }
        }
    }
}

