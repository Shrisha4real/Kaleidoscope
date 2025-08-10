// test.cpp
//#include <llvm/IR/LLVMContext.h>
//#include <llvm/IR/Module.h>
//#include <llvm/IR/IRBuilder.h>
//#include <llvm/Support/raw_ostream.h>
#include"test.h"
#include <fstream>

static inline std::ostream& debugStream() {
    static std::ofstream file("debug.log");
    return file; // Or return std::cout for console
}

#define DEBUG_LOG(x) debugStream() << x << std::endl;


static std::string IdentifierStr;
static double NumVal;
static int cur_tok;
static std::map<char, int> BinopPrecedence;
static std::unique_ptr<llvm::LLVMContext> TheContext;
static std::unique_ptr<llvm::IRBuilder<>> Builder;
static std::unique_ptr<llvm::Module> TheModule;
static std::map<std::string, llvm::Value*> NamedValues;

static int get_tok() {
    static int last_char = ' ';
    while (std::isspace(static_cast<unsigned char>(last_char)))
        last_char = std::getchar();
    if (std::isalpha(static_cast<unsigned char>(last_char))) {
        IdentifierStr = last_char;
        while (std::isalnum(static_cast<unsigned char>(last_char = std::getchar()))) {
            IdentifierStr += last_char;

        }
        if (IdentifierStr == "def")
            return Token::TOK_DEF;
        if (IdentifierStr == "extern")
            return Token::TOK_EXTERN;
        if (IdentifierStr == "exit") {
            return Token::TOK_EXIT;
        }
        return Token::TOK_IDENTIFIER;

    }
    if (isdigit(last_char) || last_char == '.') {
        std::string NumStr;
        do {
            NumStr += last_char;
            last_char = getchar();
        } while (isdigit(last_char) || last_char == '.');
        NumVal = std::strtod(NumStr.c_str(), 0);
        return Token::TOK_NUMBER;
    }
    if (last_char == '#') {
        do {
            last_char = getchar();
        } while (last_char != EOF && last_char != '\n' && last_char != '\r');
        if (last_char != EOF) {
            return get_tok();
        }
    }
    if (last_char == EOF) {
        return Token::TOK_EOF;
    }
    int this_char = last_char;
    last_char = getchar();
    return this_char;
}


static int get_next_token() {
    return cur_tok = get_tok();
}

static std::unique_ptr<ExpAST> parse_number_expr() {
    DEBUG_LOG("--- in parse_number_expression ---\n");
    //std::cout << "in parse_number_expression -> \n";
    auto result = std::make_unique<NumericalAST>(NumVal);
    get_next_token();
    std::string i = "token after the number = " + std::to_string(cur_tok) + "\n";
    DEBUG_LOG(i);

    //std::cout << "token after the number = " << cur_tok << std::endl;
    return std::move(result);
}

static std::unique_ptr<ExpAST>parse_paran_expr() {
    // debug
    DEBUG_LOG("\n--- in parse_parenth_exp ---\n ");

    //std::cout << "in parse_parenth_exp\n ";
     get_next_token();
     std::string i = "token = " + std::to_string(cur_tok) + "\n";
     DEBUG_LOG(i);

    //std::cout << "next token = " << cur_tok << std::endl;
    //end debug
    auto v = parse_expr();
    if (!v)
        return nullptr;
    if (cur_tok != ')') return log_error("parenthesis expression should end in a ')' ");
    get_next_token();
    return v;


}
static std::unique_ptr<ExpAST> parse_identifier_expr() {
    DEBUG_LOG("\n ---in parse_identifier ---\n");

    //std::cout << "in parse_identifier ";
    std::string id = IdentifierStr;
    get_next_token();
    if (cur_tok != '(')
        return std::make_unique<VariableAST>(id);
    get_next_token();
    std::vector<std::unique_ptr<ExpAST>> Args;

    if (cur_tok != ')') {
        while (true) {
            if (auto it = parse_expr()) {
                Args.push_back(std::move(it));
            }
            else
                return nullptr;

            if (cur_tok == ')')
                break;
            if (cur_tok != ',') {
                return log_error("Expected ')' or ',' in argument list");
            }
            get_next_token();
        }
    }
    get_next_token();
    return std::make_unique<CallExpAST>(id, std::move(Args));
}


static std::unique_ptr<ExpAST> parse_primary_expr() {
    char c = static_cast<char>(cur_tok);
    std::string i = "\n --- in parse_prim_expr -> current_token = " + std::to_string(cur_tok) + "\n";
    DEBUG_LOG(i);

    //std::cout << "in parse_prim_expr -> current_token = " << cur_tok << std::endl;
    switch (cur_tok) {
    default: {  

        return log_error("unknown token when expecting an expression");
    }
    case(Token::TOK_IDENTIFIER):{
        return parse_identifier_expr();
    }
    case(Token::TOK_NUMBER) :{
        return parse_number_expr();

         }
    case('('): {
        return parse_paran_expr();
       }
    

    }
    return nullptr;
}

static int get_token_precedence() {
    if (!isascii(cur_tok)) return -1;
    auto it = BinopPrecedence.find(static_cast<char>(cur_tok));
    if (it == BinopPrecedence.end()) return -1;
    int token_prec = it->second;
    if (token_prec <= 0) return -1;
    return token_prec;
}
static std::unique_ptr<ExpAST>parse_expr() {
    std::unique_ptr<ExpAST> LHS = parse_primary_expr();
    DEBUG_LOG("parsed LHS of parse_expression");
    if (!LHS) return nullptr;
    return parse_bin_op_rhs(0, std::move(LHS));
}
static std::unique_ptr<ExpAST>parse_bin_op_rhs(int exp_prec, std::unique_ptr<ExpAST> LHS) {
    std::string i = "\n --- in parsing binary expression : Expected precedence -> " + std::to_string(exp_prec ) +  "\n";
    DEBUG_LOG(i);
    //std::cout << "\n --- in parsing binary expression : Expected precedence -> " << exp_prec << std::endl;
    while (true) {
        int cur_prec = get_token_precedence();
        i = "current precendence " + std::to_string(cur_prec) + "\n";
        DEBUG_LOG(i);
        //std::cout << "current precedence " << cur_prec << std::endl;
        if (exp_prec > cur_prec) {
            return LHS;
        }
        int Bin_op = cur_tok;
        get_next_token();
        auto RHS = parse_primary_expr();
        if (!RHS) {
            return nullptr;
        }
        int next_prec = get_token_precedence();
        i = "next precendence " + std::to_string(next_prec) + "\n";
        DEBUG_LOG(i);
        DEBUG_LOG("check if next_prec > cur_prec \n");
        if (next_prec > cur_prec) {
            DEBUG_LOG("next_prec > cur_prec \n");
            RHS = parse_bin_op_rhs(cur_prec + 1, std::move(RHS));
            if (!RHS) {
                return nullptr;
            }
        }
        DEBUG_LOG("end of while loop\n");
        LHS = std::make_unique<BinaryAST>(Bin_op, std::move(LHS), std::move(RHS));
      
    }
}

static std::unique_ptr<PrototypeAST> parse_prototype() {
    if (cur_tok != Token::TOK_IDENTIFIER)
        return log_error_p("Invalid function identifier");
    std::string FnName = IdentifierStr;

    get_next_token();
    if (cur_tok != '(') return log_error_p("Missing (");
   
    std::vector<std::string> Args;
    while (get_next_token() == Token::TOK_IDENTIFIER) {
        Args.push_back(IdentifierStr);
        
    }
    if (cur_tok != ')') return log_error_p("fucntion call should end with )");
    get_next_token();

    return std::make_unique<PrototypeAST>(FnName, std::move(Args));
}

static std::unique_ptr<FunctionAST> parse_definition() {
    DEBUG_LOG("\n --- in parse function --- \n");
    //std::cout << "\n --- in parse function --- \n";
    get_next_token();
    auto proto = parse_prototype();
    
    if (!proto) return nullptr;
    DEBUG_LOG("function prototype parsed\n");

    //std::cout << "function prototype parsed\n";
    if (auto it = parse_expr()) {
        DEBUG_LOG("Parsed expression\n");

        //std::cout << "Parsed expression\n";
        return std::make_unique<FunctionAST>(std::move(proto), std::move(it));
    }
    DEBUG_LOG("couldnt parse the expression\n");

    //std::cout <<;
    return nullptr;
}

static std::unique_ptr<PrototypeAST> parse_extern() {
    get_next_token();
    return parse_prototype();
}
static std::unique_ptr<FunctionAST> parse_top_level_expr() {
    if (auto E = parse_expr()) {
        
        auto Proto = std::make_unique<PrototypeAST>("", std::vector<std::string>());
        return std::make_unique<FunctionAST>(std::move(Proto), std::move(E));
    }
    return nullptr;
}
static void handle_definition() {
    std::cout << "in handle definition\n";
    if (parse_definition()) std::cout << "Parsed the function definition\n";
    else {
        get_next_token();
        std::cout << "couldnt parse the function\n";
    }
}
static void handle_extern() {
    if (parse_extern()) std::cout << "Parsed the extern\n";
    else get_next_token();
}
static void handle_top_level_expr() {
    if (parse_top_level_expr()) std::cout << "Parsed the top level expresion\n";
    else get_next_token();
}
static void main_loop() {
    while (true) {
        std::cout << "ready > ";
        switch (cur_tok) {
        case(Token::TOK_DEF): {
            handle_definition();
            break;
        }
        case(Token::TOK_EXTERN): {
            handle_extern();
            break;
        }
        case(';'):{
            get_next_token();
            break;
        }
        case(Token::TOK_EOF): {
            return;
        }
        case(Token::TOK_EXIT): {
            std::exit(1);
        }
        default:
            handle_top_level_expr();
            break;
        }
    }
}
int main() {
    BinopPrecedence = {
    {'<', 10},
    {'>', 10},
    {'=', 5},
    {'+', 20},
    {'-', 20},
    {'*', 40},
    {'/', 40},
    {'%', 40},
    {'&', 5},
    {'|', 5},
    {'^', 5},
    };

    fprintf(stderr, "ready> ");
    get_next_token();
    main_loop();
    return 200;

    //llvm::LLVMContext context;
    //llvm::Module module("test", context);
    //llvm::IRBuilder<> builder(context);

    //// int main() { return 0; }
    //llvm::FunctionType* funcType = llvm::FunctionType::get(builder.getInt32Ty(), false);
    //llvm::Function* mainFunc =
    //    llvm::Function::Create(funcType, llvm::Function::ExternalLinkage, "main", module);

    //llvm::BasicBlock* entry = llvm::BasicBlock::Create(context, "entry", mainFunc);
    //builder.SetInsertPoint(entry);
    //builder.CreateRet(builder.getInt32(0));

    //module.print(llvm::outs(), nullptr);
    //return 0;

}
