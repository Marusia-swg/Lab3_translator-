#include "translator.h"

void Translator::lexer(const std::string& expression) {
    terms.clear();
    bool status = 0; 
    std::string N;

    for (size_t i = 0; i < expression.size(); ++i) {
        char c = expression[i];

        if (!status) {
            if (c == '(') terms.push_back(Term(Term::OPEN_BRACKET));
            else if (c == ')') terms.push_back(Term(Term::CLOSE_BRACKET));
            else if (c == '+' || c == '-' || c == '*' || c == '/')
                terms.push_back(Term(Term::OPERATOR, 0, c));
            else if (isdigit((unsigned char)c) || c == '.') {
                status = 1;
                N = c;
            }
        }
        else {
            if (isdigit((unsigned char)c) || c == '.') {
                N += c;
            }
            else {
                terms.push_back(Term(Term::NUMBER, std::stod(N)));
                N.clear();
                status = 0;
                --i; 
            }
        }
    }
    if (status) {
        terms.push_back(Term(Term::NUMBER, std::stod(N)));
    }
}

bool Translator::syntax_analysis() {
    if (terms.empty()) return false;
  
    if (terms[0].type == Term::CLOSE_BRACKET || terms[0].type == Term::OPERATOR) return false;

    int bc = 0;
    for (size_t i = 0; i < terms.size(); ++i) {
        if (terms[i].type == Term::OPEN_BRACKET) ++bc;
        if (terms[i].type == Term::CLOSE_BRACKET) --bc;
        if (bc < 0) return false; 
    }
    if (bc != 0) return false; 

    for (size_t i = 0; i + 1 < terms.size(); ++i) {
        auto t1 = terms[i].type, t2 = terms[i + 1].type;
        if (t1 == Term::NUMBER && (t2 == Term::NUMBER || t2 == Term::OPEN_BRACKET)) return false;
        if (t1 == Term::OPERATOR && (t2 == Term::OPERATOR || t2 == Term::CLOSE_BRACKET)) return false;
        if (t1 == Term::OPEN_BRACKET && (t2 == Term::OPERATOR || t2 == Term::CLOSE_BRACKET)) return false;
    }
    return true;
}


void Translator::convert_to_polish_notation() {
    polish_notation.clear();
    Stack<Term> st; 

    for (size_t i = 0; i < terms.size(); ++i) {
        Term cur = terms[i];

        if (cur.type == Term::NUMBER) {
            polish_notation.push_back(cur); 
        }
        else if (cur.type == Term::OPEN_BRACKET) {
            st.push(cur); 
        }
        else if (cur.type == Term::CLOSE_BRACKET) {
            
            while (!st.empty() && st.top().type != Term::OPEN_BRACKET) {
                polish_notation.push_back(st.top());
                st.pop();
            }
            st.pop(); 
        }
        else if (cur.type == Term::OPERATOR) {
            
            while (!st.empty() && st.top().type == Term::OPERATOR &&
                cur.getPriority() <= st.top().getPriority()) {
                polish_notation.push_back(st.top());
                st.pop();
            }
            st.push(cur);
        }
    }
    
    while (!st.empty()) {
        polish_notation.push_back(st.top());
        st.pop();
    }
}

double Translator::evaluate(const std::string& expression) {
    lexer(expression);
    if (!syntax_analysis()) {
        throw std::runtime_error("Syntax error");
    }

    convert_to_polish_notation();

    Stack<double> s;
    for (size_t i = 0; i < polish_notation.size(); ++i) {
        Term t = polish_notation[i];

        if (t.type == Term::NUMBER) {
            s.push(t.value);
        }
        else if (t.type == Term::OPERATOR) {
            
            double b = s.top(); s.pop();
            double a = s.top(); s.pop();
            double r = 0;

            if (t.op == '+') r = a + b;
            if (t.op == '-') r = a - b;
            if (t.op == '*') r = a * b;
            if (t.op == '/') r = a / b;

            s.push(r); 
        }
    }
    return s.top();
}