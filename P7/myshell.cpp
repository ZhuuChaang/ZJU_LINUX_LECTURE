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

    int dbg_sh=0;


    FILE* fp=NULL;
    if(argc>1){
        fp=fopen(argv[1],"r");
        if(!fp){
            fputs("open script failed\n",stderr);
            exit(1);
        }
    }

    if(dbg_sh){
        fp=fopen("sp.sh","r");
    }

    while(1){
        print_prompt();
        if(argc>1||dbg_sh){
            fgets(buffer.data(),1024,fp);
            buffer=string(buffer.data());
            if(feof(fp)){
                fclose(fp);
                dbg_sh=0;
                break;
            }
        }else{
            get_command();
        }
        if((argc>1||dbg_sh)&&buffer.size()==0||buffer=="\n"){
            cout<<'\n';
            continue;
        }
        if(Pipes.is_pipe()){
            Pipes.pipe_parser();
            Pipes.pipe_exec_command(words,0,words.get_usage());
        }else{
            parser(words);
            exec_command(words,0,words.get_usage());
        }
        Pipes.init();
        // p_table.shrink_to_fit();
        // words.dgb_diplay();
    }
    p_table.~process_table();
    cmd_exit();
}