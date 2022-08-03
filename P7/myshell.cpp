#include"myshell.h"
#include"command.cpp"
_MYSHELL_H_
using namespace std;

int main(int argc, char** argv){
    cmd_clear();
    while(1){
        print_prompt();
        get_command();
        parser(words);
        exec_command(words,0,words.get_usage());
        // words.dgb_diplay();
    }
}