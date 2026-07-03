#include <iostream>
#include <string>

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  // TODO: Uncomment the code below to pass the first stage

  while(true){
    std::cout << "$ ";
    std::string userInp;
    std::getline(std::cin,userInp);
    if(userInp == "exit"){
      break;
    } else if(userInp.substr(0,5) == "echo "){
      std::string echoInp = userInp.substr(5);
      std::cout << echoInp << "\n";
    }
    else{
      std::cout << userInp << ": " << "command not found" << std::endl;
    }
    
  }
   
}
