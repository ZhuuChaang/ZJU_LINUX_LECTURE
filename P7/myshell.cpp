#include"myshell.h"
#include"command.cpp"
_MYSHELL_H_
using namespace std;

int main(int argc, char** argv){
    p_table.init();
    cmd_clear();
    setenv("SHELL","/home/zhuchang/ZJU_LINUX_LECTURE/P7/myshell",1);
    signal(SIGTSTP,signal_handler);
    while(1){
        print_prompt();
        get_command();
        parser(words);
        exec_command(words,0,words.get_usage());
        // words.dgb_diplay();
    }
}