#include "Log.h"
#include<iostream>

std::unique_ptr<ExpAST> log_error(const std::string& error) {
	std::cerr << "error: " << error << std::endl;
//?	exit(404);
	return nullptr;
}
std::unique_ptr<PrototypeAST> log_error_p(const std::string& error) {
	log_error(error);
	return nullptr;
}