#include <iostream>
#include <string>
#include <sstream>
#include <unistd.h>
#include <vector>
#include <sys/wait.h>

std::string findExecutable(const std::string& command){

        const char *env_variable = "PATH";
        char *value;
        value = getenv(env_variable);
        std::string pathString = value;
        std::stringstream ss(pathString);
        std::string token;
        bool isExec = false;
        while(std::getline(ss,token,':')){
          std::string pathAccess = token + "/" + command;
          if(access(pathAccess.c_str(),X_OK)==0){
            isExec = true;
            break;
          }
        }

        if(isExec){
          return token + "/" + command;
        } else {
          return "";
        }

}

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


        std::string isExec = findExecutable(userInp.substr(5));

        if(isExec != ""){
          std:: cout << userInp.substr(5) << " is " <<isExec << "\n";
        } else {
          std::cout << userInp.substr(5) <<": not found\n";
        }





        
      }
    }
    else{
      std::stringstream us(userInp);
      std::string fileEx;
      std::getline(us,fileEx,' ');
      std::vector<std::string> args;
      std::string isFileEx;
      isFileEx = findExecutable(fileEx);
      if(isFileEx != ""){
        do{
          args.push_back(fileEx);

        }while(std::getline(us,fileEx,' '));
        
        std::vector<char*> argv;

        for(std::string &arg : args){
          argv.push_back(const_cast<char*>(arg.c_str()));
        }

        argv.push_back(nullptr);

        pid_t pid = fork();

        if(pid == 0){
          execvp(isFileEx.c_str(),argv.data());
          perror("execvp");
          exit(EXIT_FAILURE);

        } else if(pid > 0){
          int status;
          waitpid(pid,&status,0);
        }

      } else {
        std::cout << userInp << ": " << "command not found" << std::endl;
      }

      
    }
    
  }
   
}
