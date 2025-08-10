#pragma once
#include<memory>
#include<string>
#include "Exp.h"
std::unique_ptr<ExpAST> log_error(const std::string& s);
std::unique_ptr<PrototypeAST> log_error_p(const std::string& error);