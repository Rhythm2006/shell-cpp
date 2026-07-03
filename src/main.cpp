#include <iostream>
#include <string>

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  // TODO: Uncomment the code below to pass the first stage
  std::cout << "$ ";
  std::string userInp;
  std::getline(std::cin,userInp);
  std::cout << userInp << ": " << "command not found" << std::endl; 
}
