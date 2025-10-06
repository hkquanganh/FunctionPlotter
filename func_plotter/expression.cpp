#include "expression.h"
#include <cctype>
#include <cmath>
#include <cstring>
#include <stdexcept>

using namespace std;

struct ParseResult {
    const char* next; // Pointer
    EvalFn fn;

};

static const char* skip_whitespace(const char* p) {
    while (*p==' ' || *p=='\t' || *p=='\n') {
        ++p;
    }
    return p;
}

// expr    := term (('+' | '-') term)*
// term    := factor (('*' | '/') factor)*
// factor  := '-' factor | primary
// primary := INT | 'x' | 'sin' '(' expr ')' | '(' expr ')'
static ParseResult parse_expr (const char* in);
static ParseResult parse_term (const char* in);
static ParseResult parse_factor (const char* in);
static ParseResult parse_primary (const char* in);


static ParseResult parse_primary(const char* in) {
    const char* p = skip_whitespace(in);

#define SYNTAX(ptr,msg) throw runtime_error( string(msg) + \" at pos " + to_string(size_t((ptr)-begin)) )

    if (isdigit(*p)) {
        long value = 0;
        while (isdigit(*p)) {
            value = value * 10 + (*p - '0');
            ++p;
        }
        return { p, [value](double) { return static_cast<double>(value); } };    }
    
    if (*p == 'x') { 
    
        ++p;
        return {p, [](double x) {return x;} };
    }

    if (strncmp(p, "sin(", 4) == 0) {
        ParseResult inner = parse_expr(p+4);
        if (!inner.next || *inner.next != ')')
            return {nullptr, {}};
        return { inner.next + 1, 
            [inner_fn = inner.fn](double x) {return sin(inner_fn(x));}};
    }

    if (*p == '(') {
        ParseResult inner = parse_expr(p+1);
        if (!inner.next || *inner.next != ')')
            return { nullptr, {}};
        return { inner.next + 1, inner.fn};
    }   

    return { nullptr, {}};    
}

static ParseResult parse_factor(const char* in) {
    const char* p = skip_whitespace(in);

    // Unary Minus
    if (*p == '-') {
        ParseResult inner = parse_factor(p+1);
        if (!inner.next)
            return {nullptr, {}};
        return {inner.next, [inner_fn = inner.fn](double x) {return -inner_fn(x);}};
    }
    return parse_primary(p);
}

static ParseResult parse_term(const char* in) {
    ParseResult left = parse_factor(in);
    if (!left.next) 
        return {nullptr, {}};
    const char* p = skip_whitespace(left.next);

    while (*p == '*' || *p == '/') {
        char op = *p++;
        ParseResult right = parse_factor(p);
    if (!right.next) 
        return {nullptr, {}};
    
    EvalFn L = left.fn;
    EvalFn R = right.fn;

    if (op == '*') 
        left.fn = [L,R](double x) {return L(x) * R(x);};
    else 
        left.fn = [L,R](double x) {return (R(x) == 0) ? NAN : L(x) / R(x);};
    p = skip_whitespace(right.next);
    left.next = p;
    }
    return left;
}

static ParseResult parse_expr(const char* in) {
    ParseResult left = parse_term(in);
    if (!left.next) 
        return {nullptr, {}};
    
        const char* p = skip_whitespace(left.next);
        while (*p == '+' || *p == '-') {
            char op = *p++;
            ParseResult right = parse_term(p);
            if (!right.next)
                return {nullptr, {}};
            
            EvalFn L = left.fn;
            EvalFn R = right.fn;

            if (op == '+')
                left.fn = [L,R](double x) {return L(x) + R(x);};
            else 
                left.fn = [L,R](double x) {return L(x) - R(x);};
            p = skip_whitespace(right.next);
            left.next = p;
        }   
        return left;
}

EvalFn compile_expr(const string& src) {
    ParseResult res = parse_expr(src.c_str());

    if (!res.next)
        throw runtime_error("Syntaxfehler in \""+ src + "\"");

    const char* rest = skip_whitespace(res.next);
    if (*rest != 0) 
        throw runtime_error("Syntaxfehler in \""+ src + "\"(unerwartete Zeichen)");

    return res.fn;    
}