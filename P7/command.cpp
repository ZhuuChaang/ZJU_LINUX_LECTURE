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

Error cmd_words::read_buffer(){
    char * bite=NULL;
    bite=strtok(buffer.data(),DELIM);
    if(bite==NULL){
        return EMPTY_ERROR;
    }
    words[size++]=bite;
    while(bite=strtok(NULL,DELIM)){
        if(size<128){
            words[size++]=bite;
        }else{
            return RANGE_ERROR;
        }
    }
    return SUCCESS;
}

void get_command(){
    fgets(buffer.data(),1023,stdin);
    buffer=string(buffer.data());
}

Error parser(cmd_words &words){
    Error ret=SUCCESS;
    words.refresh();
    ret=words.read_buffer();
    return ret;
}

void exc_command(){
    
}

void cmd_set(){
    for(int i=0;environ[i]!=nullptr;i++){
        cout<<environ[i]<<endl;
    }
}

Error cmd_cd(){
    char now_path[1024];
    getcwd(now_path,1024);
    return SUCCESS;
    
}

void cmd_clear(){
    fputs(CLEAR,stdout);
}