#include "antlr4-runtime.h"
#include "SimpleProgramLexer.h"
#include "SimpleProgramParser.h"
#include "SimpleProgramBaseVisitor.h"

#include <map>
#include <iostream>
#include <string>
#include <any>

using namespace std;

class TableData {
    map<string, double> data;

public:
    void set(string key, double value) {
        data[key] = value;
    }

    double get(string key) {
        if (data.find(key) == data.end()) {
            throw invalid_argument("Variable not found: " + key);
        }
        return data[key];
    }

    void Print(){
        cout << "═══════════════════════" << endl;
        for (const auto& [key, value] : data) {
            cout << key << " : " << value << endl;
        }
        cout << "═══════════════════════" << endl;
    
    }
};

class InterpreterVisitor : public SimpleProgramBaseVisitor {
    TableData data;

public:
    virtual std::any visitProgram(SimpleProgramParser::ProgramContext *ctx) override {
        cout << "[DEBUG] Entering program" << endl;
        for (auto stmt : ctx->statement()) {
            visit(stmt);
        }
        cout << "[DEBUG] Exiting program" << endl;
        return nullptr;
    }

    virtual std::any visitAssignStmt(SimpleProgramParser::AssignStmtContext *ctx) override {
        string name = ctx->ID()->getText();
        double value = any_cast<double>(visit(ctx->expression()));
        data.set(name, value);
        cout << "[DEBUG] Saved: " << name << " = " << value << endl;
        return nullptr;
    }

    virtual std::any visitIfStmt(SimpleProgramParser::IfStmtContext *ctx) override {
        bool state = any_cast<bool>(visit(ctx->condition()));
        
        if (state) {
            cout << "[DEBUG] IF condition TRUE -> executing THEN branch" << endl;
            visit(ctx->program(0));
        } else {
            cout << "[DEBUG] IF condition FALSE -> executing ELSE branch" << endl;
            visit(ctx->program(1));
        }
        
        return nullptr;
    }

    virtual std::any visitWhileStmt(SimpleProgramParser::WhileStmtContext *ctx) override {
        cout << "[DEBUG] Entering while loop" << endl;
        int iter = 0;
        while (any_cast<bool>(visit(ctx->condition()))) {
            iter++;
            cout << "[DEBUG] While iteration " << iter << endl;
            visit(ctx->program());
        }
        cout << "[DEBUG] Exiting while loop after " << iter << " iterations" << endl;
        return nullptr;
    }

    virtual std::any visitForStmt(SimpleProgramParser::ForStmtContext *ctx) override {
        string varName = ctx->ID()->getText();
        double start = any_cast<double>(visit(ctx->expression(0)));
        double end = any_cast<double>(visit(ctx->expression(1)));
        double step = 1.0;
        
        if (ctx->STEP()) {
            step = any_cast<double>(visit(ctx->expression(2)));
        }
        
        cout << "[DEBUG] For loop: " << varName << " from " << start 
             << " to " << end << " step " << step << endl;
        
        int iter = 0;
        if (step > 0) {
            for (double i = start; i <= end; i += step) {
                iter++;
                data.set(varName, i);
                cout << "[DEBUG] For iteration " << iter << ": " << varName << " = " << i << endl;
                visit(ctx->program());
            }
        } else {
            for (double i = start; i >= end; i += step) {
                iter++;
                data.set(varName, i);
                cout << "[DEBUG] For iteration " << iter << ": " << varName << " = " << i << endl;
                visit(ctx->program());
            }
        }
        cout << "[DEBUG] For loop finished after " << iter << " iterations" << endl;
        
        return nullptr;
    }

    virtual std::any visitCondition(SimpleProgramParser::ConditionContext *ctx) override {
        bool result = any_cast<bool>(visit(ctx->comparison(0)));
        
        for (size_t i = 1; i < ctx->comparison().size(); i++) {
            bool next = any_cast<bool>(visit(ctx->comparison(i)));
            string op = ctx->children[2 * i - 1]->getText();
            
            if (op == "and") {
                result = result && next;
            } else if (op == "or") {
                result = result || next;
            }
        }
        
        return result;
    }

    virtual std::any visitComparison(SimpleProgramParser::ComparisonContext *ctx) override {
        if (ctx->NOT()) {
            bool value = any_cast<bool>(visit(ctx->comparison()));
            return !value;
        }
        
        double left = any_cast<double>(visit(ctx->expression(0)));
        double right = any_cast<double>(visit(ctx->expression(1)));
        
        string op;
        for (auto child : ctx->children) {
            string text = child->getText();
            if (text == ">" || text == "<" || text == ">=" || 
                text == "<=" || text == "==" || text == "!=") {
                op = text;
                break;
            }
        }
        
        cout << "[DEBUG] Comparison: " << left << " " << op << " " << right << endl;
        
        if (op == ">") return left > right;
        if (op == "<") return left < right;
        if (op == ">=") return left >= right;
        if (op == "<=") return left <= right;
        if (op == "==") return left == right;
        if (op == "!=") return left != right;
        
        return false;
    }

    virtual std::any visitExpression(SimpleProgramParser::ExpressionContext *ctx) override {
        double result = any_cast<double>(visit(ctx->term(0)));

        for (size_t i = 1; i < ctx->term().size(); i++) {
            double termValue = any_cast<double>(visit(ctx->term(i)));
            string op = ctx->children[2 * i - 1]->getText();
            if (op == "+") {
                result += termValue;
            } else if (op == "-") {
                result -= termValue;
            }
        }
        return result;
    }

    virtual std::any visitTerm(SimpleProgramParser::TermContext *ctx) override {
        double result = any_cast<double>(visit(ctx->factor(0)));

        for (size_t i = 1; i < ctx->factor().size(); i++) {
            double factorValue = any_cast<double>(visit(ctx->factor(i)));
            string op = ctx->children[2 * i - 1]->getText();
            
            if (op == "*") {
                result *= factorValue;
            } else if (op == "/") {
                if (factorValue == 0.0) {
                    throw invalid_argument("Division by zero");
                }
                result /= factorValue;
            }
        }
        return result;
    }

    virtual std::any visitFactor(SimpleProgramParser::FactorContext *ctx) override {
        if (ctx->ID()) {
            return data.get(ctx->ID()->getText());
        } else if (ctx->NUMBER()) {
            return stod(ctx->NUMBER()->getText());
        } else if (ctx->expression()) {
            return any_cast<double>(visit(ctx->expression()));
        }
        return 0.0;
    }

    virtual std::any visitPrint(SimpleProgramParser::PrintContext *ctx) override {
        double value = any_cast<double>(visit(ctx->expression()));
        cout << "  PRINT: " << value << endl;
        return nullptr;
    }

    void Print() {
        data.Print();
    }
};

int main(int argc, const char* argv[]) {
    cout << "----------------------------------------" << endl;
    
    stringstream buffer;
    string line;
    
    while (getline(cin, line)) {
        buffer << line << endl;
    }
    
    cout << "----------------------------------------" << endl;
    cout << endl;
    
    antlr4::ANTLRInputStream inputStream(buffer.str());
    SimpleProgramLexer lexer(&inputStream);
    antlr4::CommonTokenStream tokens(&lexer);
    
    SimpleProgramParser parser(&tokens);
    SimpleProgramParser::ProgramContext* tree = parser.program();
    
    cout << "=== Parse tree ===" << endl;
    cout << tree->toStringTree(&parser) << endl;
    cout << endl;
    
    cout << "=== Execution ===" << endl;
    InterpreterVisitor visitor;
    visitor.visit(tree);
    visitor.Print();
    
    return 0;
}