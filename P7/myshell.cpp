#include"myshell.h"
#include"command.cpp"
_MYSHELL_H_
using namespace std;

int main(int argc, char** argv){
    p_table.init();
    r_direct.init();
    Pipes.init();
    cmd_clear();
    setenv("SHELL","/home/zhuchang/ZJU_LINUX_LECTURE/P7/myshell",1);

    CHLD_init(receiver);
    signal(SIGTSTP,signal_handler);
    signal(SIGSTOP,signal_handler);

    while(1){
        print_prompt();
        get_command();
        if(Pipes.is_pipe()){
            Pipes.pipe_parser();
        }else{
            parser(words);
            exec_command(words,0,words.get_usage());
        }
        // p_table.shrink_to_fit();
        // words.dgb_diplay();
    }
    p_table.~process_table();
}