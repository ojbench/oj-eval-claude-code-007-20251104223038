/*
 * File: program.cpp
 * -----------------
 * This file is a stub implementation of the program.h interface
 * in which none of the methods do anything beyond returning a
 * value of the correct type.  Your job is to fill in the bodies
 * of each of these methods with an implementation that satisfies
 * the performance guarantees specified in the assignment.
 */

#include "program.hpp"



Program::Program() = default;

Program::~Program() {
    clear();
}

void Program::clear() {
    // Free all parsed statements
    for (auto &pair : parsedStatements) {
        delete pair.second;
    }
    sourceLines.clear();
    parsedStatements.clear();
}

void Program::addSourceLine(int lineNumber, const std::string &line) {
    // Remove existing parsed statement if any
    if (parsedStatements.find(lineNumber) != parsedStatements.end()) {
        delete parsedStatements[lineNumber];
        parsedStatements.erase(lineNumber);
    }

    // Add or update the source line
    sourceLines[lineNumber] = line;
}

void Program::removeSourceLine(int lineNumber) {
    // Remove parsed statement if exists
    if (parsedStatements.find(lineNumber) != parsedStatements.end()) {
        delete parsedStatements[lineNumber];
        parsedStatements.erase(lineNumber);
    }

    // Remove source line
    sourceLines.erase(lineNumber);
}

std::string Program::getSourceLine(int lineNumber) {
    auto it = sourceLines.find(lineNumber);
    if (it != sourceLines.end()) {
        return it->second;
    }
    return "";
}

void Program::setParsedStatement(int lineNumber, Statement *stmt) {
    if (sourceLines.find(lineNumber) == sourceLines.end()) {
        error("LINE NUMBER ERROR");
    }

    // Remove existing parsed statement if any
    if (parsedStatements.find(lineNumber) != parsedStatements.end()) {
        delete parsedStatements[lineNumber];
    }

    parsedStatements[lineNumber] = stmt;
}

Statement *Program::getParsedStatement(int lineNumber) {
    auto it = parsedStatements.find(lineNumber);
    if (it != parsedStatements.end()) {
        return it->second;
    }
    return nullptr;
}

int Program::getFirstLineNumber() {
    if (sourceLines.empty()) {
        return -1;
    }
    return sourceLines.begin()->first;
}

int Program::getNextLineNumber(int lineNumber) {
    auto it = sourceLines.upper_bound(lineNumber);
    if (it != sourceLines.end()) {
        return it->first;
    }
    return -1;
}

void Program::listAllLines() {
    for (const auto &pair : sourceLines) {
        std::cout << pair.second << std::endl;
    }
}

bool Program::hasLine(int lineNumber) {
    return sourceLines.find(lineNumber) != sourceLines.end();
}

std::vector<int> Program::getLineNumbers() {
    std::vector<int> lineNumbers;
    for (const auto &pair : sourceLines) {
        lineNumbers.push_back(pair.first);
    }
    return lineNumbers;
}


