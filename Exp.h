#pragma once
#include <string>
#include<vector>
#include <memory>
#include<iostream>
#include "llvm/IR/Value.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/Instructions.h"

class ExpAST {
public:
	virtual ~ExpAST() = default;
	virtual void print() = 0;
};

class NumericalAST :public ExpAST{
	double Val;
public: 
	NumericalAST(double Val) : Val(Val) {};
	void print() override {
		std::cout << Val;
	}
};

class VariableAST:public ExpAST {
	std::string Name;
public :
	VariableAST(std::string Name) :Name(Name) {};
	void print() override {
		std::cout << Name;
	}
};

class BinaryAST:public ExpAST {
	char Op;
	std::unique_ptr<ExpAST> LHS, RHS;
public:
	BinaryAST(char Op, std::unique_ptr<ExpAST> LHS, std::unique_ptr<ExpAST> RHS) :
		Op(Op), LHS(std::move(LHS)), RHS(std::move(RHS)) {};
	void print() override {
		
		std::cout <<"(" <<Op;
		LHS->print();
		RHS->print();
		std::cout << ")";

	}
};

class CallExpAST :public ExpAST{
	std::string callee;
	std::vector<std::unique_ptr<ExpAST>> Args;
public:
	CallExpAST(const std::string &callee, std::vector<std::unique_ptr<ExpAST>> Args) :
		callee(callee), Args(std::move(Args)) {};
	void print() override {
		std::cout << callee << "(";
		for (const std::unique_ptr<ExpAST>& it : Args) {
			it->print();
		}
	}
};

class PrototypeAST {
	std::string callee;
	std::vector<std::string> Args;
public:
	PrototypeAST(const std::string& callee, 
		std::vector<std::string> Args) 
		:		callee(callee), Args(std::move(Args)) {
	};
	const std::string& get_name() { return callee; };
};
class FunctionAST {
	std::unique_ptr<PrototypeAST> Proto;
	std::unique_ptr<ExpAST> Body; 
public:
	FunctionAST(std::unique_ptr<PrototypeAST> Proto,
		std::unique_ptr<ExpAST> Body)
		:		Proto(std::move(Proto)), Body(std::move(Body)) {};


};