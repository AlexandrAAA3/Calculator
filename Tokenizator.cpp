#include "Tokenizator.h"
#include <cctype>
#include <stdexcept>
#include <numbers>

void saveBuffer(std::vector<Token> &out, std::string &buff) {
    if (buff.empty())
        return;

    if (buff == "e") {
        out.push_back({TokenType::Number, std::numbers::e, ""});
    } else if (buff == "pi") {
        out.push_back({TokenType::Number, std::numbers::pi, ""});
    } else if (buff == "phi") {
        out.push_back({TokenType::Number, std::numbers::phi, ""});
    } else if (std::isalpha(buff[0])) {
        out.push_back({TokenType::Function, 0.0, buff});
    } else {
        try {
            out.push_back({TokenType::Number, std::stod(buff), ""});
        } catch (...) {
            throw std::invalid_argument("ERROR_T1, incorrect number:" + buff);
        }
    }
    buff.clear();
}

void saveSymbol(char c, std::vector<Token> &out) {
    switch (c) {
        case ' ':
        case '\t':
            break;
        case '+': out.push_back({TokenType::Plus, 0.0, ""});
            break;
        case '-': out.push_back({TokenType::Minus, 0.0, ""});
            break;
        case '*': out.push_back({TokenType::Star, 0.0, ""});
            break;
        case '/': out.push_back({TokenType::Slash, 0.0, ""});
            break;
        case '(': out.push_back({TokenType::L_brack, 0.0, ""});
            break;
        case ')': out.push_back({TokenType::R_brack, 0.0, ""});
            break;
        default: out.push_back({TokenType::Function, 0.0, std::string(1, c)});
    }
}

std::vector<Token> Tokenizator::tokenize(const std::string &in_string) {
    std::string buff;
    std::vector<Token> out;

    for (char c: in_string) {
        if (std::isalnum(c) || c == '.')
            buff += c;
        else {
            saveBuffer(out, buff);
            saveSymbol(c, out);
        }
    }

    saveBuffer(out, buff);
    out.push_back({TokenType::End, 0.0, ""});

    return out;
}