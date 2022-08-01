#include"myshell.h"
#include"command.cpp"
_MYSHELL_H_
using namespace std;


int main(int argc, char** argv){
    cmd_clear();
    print_prompt();
    int test;
    while(scanf("%d",&test)){

    }
    // while(1){
    //     print_prompt();
    //     get_command();
    //     parser();
    //     exc_command();
    // }
}