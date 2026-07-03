#include <iostream>
#include <string>
#include <sstream>
#include <unistd.h>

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

    } else if(userInp.substr(0,5) == "type "){

      if(userInp.substr(5)=="echo" || userInp.substr(5)=="exit" || userInp.substr(5)=="type"){
        std::cout << userInp.substr(5) << " is a shell builtin\n";

      } else {

        // functions used getenv(),access(),


        char *env_variable = "PATH";
        char *value;
        value = getenv(env_variable);
        std::string pathString = value;
        std::stringstream ss(pathString);
        std::string token;
        bool isExec = false;
        while(std::getline(ss,token,':')){
          std::string pathAccess = token + "/" + userInp.substr(5);
          if(access(pathAccess.c_str(),X_OK)==0){
            isExec = true;
            break;
          }
        }

        if(isExec){
          std::cout << token << "/" << userInp.substr(5) << std::endl;
        } else {
          std::cout << userInp.substr(5) << ": not found\n";
        }

        
      }
    }
    else{
      std::cout << userInp << ": " << "command not found" << std::endl;
    }
    
  }
   
}
