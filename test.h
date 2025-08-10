#pragma once
#include<string>
#include "Exp.h" 
#include "Log.h"
#include <iostream>
#include<cctype>
#include <cstdlib> 
#include <map>
#include "llvm/ADT/APFloat.h"
#include "llvm/ADT/STLExtras.h"
#include "llvm/IR/BasicBlock.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/DerivedTypes.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Type.h"
#include "llvm/IR/Verifier.h"
#include "llvm/IR/Value.h"
#include "llvm/IR/Instructions.h"
enum Token {
	TOK_EOF = -1,
	TOK_DEF = -2,
	TOK_EXTERN = -3,
	TOK_IDENTIFIER = -4,
	TOK_NUMBER = -5,
	TOK_EXIT =-6
};	

int get_tok();
int get_next_token();
std::unique_ptr<ExpAST> parse_number_expr();
std::unique_ptr<ExpAST> parse_expr();
std::unique_ptr<ExpAST> parse_paran_expr();
std::unique_ptr<ExpAST> parse_number_expr();
std::unique_ptr<ExpAST> parse_identifier_expr();
std::unique_ptr<ExpAST> parse_primary_expr();
std::unique_ptr<ExpAST> parse_bin_op_rhs(int precedence, std::unique_ptr<ExpAST> LHS);
std::unique_ptr<PrototypeAST> parse_prototype();
std::unique_ptr<PrototypeAST> parse_extern();
std::unique_ptr<FunctionAST> parse_definition();
std::unique_ptr<FunctionAST> parse_top_level_expr();
void handle_definition();
void handle_extern();
void handle_top_level_expr();
void  main_loop();
int get_token_precedence();



