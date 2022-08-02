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

Error exec_command(cmd_words &words){
    Error ret;
    ret=exec_innercmd(words,0);
    return ret;
}

Error exec_innercmd(const cmd_words &words,int cnt){
    Error ret=COMMON_ERROR;
    const string cmd=words.words[cnt];
    if(cmd.compare("clear")==0){
        cmd_clear();
        return SUCCESS;
    }else if(cmd.compare("set")==0){
        cmd_set();
        return SUCCESS;
    }else if(cmd.compare("pwd")==0){
        ret=cmd_pwd();
    }else if(cmd.compare("time")==0){
        ret=cmd_time();
    }
    return ret;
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

Error cmd_pwd(){
    char path[1024];
    getcwd(path,1024);
    cout<<path<<endl;
    return SUCCESS;
}

Error cmd_time(){
    timespec time;
    clock_gettime(CLOCK_REALTIME,&time);
    tm now_time;
    localtime_r(&time.tv_sec,&now_time);
    cout<<(now_time.tm_year+1900)<<"年"<<(now_time.tm_mon+1)<<"月"<<now_time.tm_mday<<"日 ";
    cout<<now_time.tm_hour<<":"<<now_time.tm_min<<":"<<now_time.tm_sec<<" ";
    cout<<"星期";    
    cout<<weekdays[now_time.tm_wday]<<" ";
    cout<<now_time.tm_zone<<endl;
    return SUCCESS;
}