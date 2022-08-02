#include"myshell.h"
#include"command.cpp"
_MYSHELL_H_
using namespace std;


int main(int argc, char** argv){
    cmd_clear();
    cmd_words words;
    while(1){
        print_prompt();
        get_command();
        parser(words);
        exec_command(words);
        // words.dgb_diplay();
    }
}