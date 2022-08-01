#include"myshell.h"
_MYSHELL_H_
using namespace std;

void print_prompt(){
    char path[1024];
    char hostname[128];
    getcwd(path,1024);
    gethostname(hostname,128);
    cout<<GREEN<<"[toyshell]"<<getlogin()<<"@"<<hostname;
    cout<< WHITE ":";
    cout<<BLUE<<path;
    cout<< WHITE "$ ";
}

void get_command(){

}

void parser(){

}

void exc_command(){
    
}

void cmd_set(){
    for(int i=0;environ[i]!=nullptr;i++){
        cout<<environ[i]<<endl;
    }
}

int cmd_cd(){
    char now_path[1024];
    getcwd(now_path,1024);
    
}

void cmd_clear(){
    fputs(CLEAR,stdout);
}