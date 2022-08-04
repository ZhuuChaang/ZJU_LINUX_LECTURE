#ifndef _MYSHELL_H_
#define _MYSHELL_H_
#include<iostream>
#include<stdio.h>
#include<stdlib.h>
#include<stddef.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<sys/wait.h>
#include<sys/shm.h>
#include<signal.h>
#include<pwd.h>
#include<time.h>
#include<ctype.h>
#include<unistd.h>
#include<dirent.h>
#include<fcntl.h>
#include<string>
#include<cstring>
#include<fstream>
#include<iomanip>

#define YELLOW "\e[0;33m"
#define BLUE "\e[1;34m"
#define CYAN "\e[0;36m"
#define WHITE "\e[1;37m"
#define RED "\e[0;31m"
#define GREEN "\e[1;32m"
#define CLEAR "\033c"
#define DELIM " \n\t"
#define max_str_len 1024

using namespace std;

enum Error{
    SUCCESS,
    COMMON_ERROR,
    ARG_ERROR,
    EMPTY_ERROR,
    RANGE_ERROR,
};

class process{
    pid_t pid;
    string name;
    int type;
    int status;
};

class cmd_words{
    string words[128];
    int size=0;
    
    public:
    friend Error parser(cmd_words &words);
    friend Error exec_innercmd(const cmd_words &words,int cnt,int count);
    void refresh(){
        for(int i=0;i<size;i++){
            words[i].clear();
            words[i].shrink_to_fit();
        }
        size=0;
    }
    Error read_buffer();
    void get_word(char* s,int cnt,int count){
        strcpy(s,words[cnt+count-1].c_str());
    }
    int get_usage(){
        return size;
    }
    void dgb_diplay(){
        for(int i=0;i<size;i++){
            cout<<words[i]<<endl;
        }
    }
};

extern char** environ;
string buffer;
string weekdays[7]={"日","一","二","三","四","五","六"};
cmd_words words;

void print_prompt();
void get_command();
Error parser(cmd_words &words);
Error exec_command(cmd_words &words,int cnt,int count);
Error exec_innercmd(const cmd_words &words,int cnt,int count);

void cmd_exit();
void cmd_set();
Error cmd_cd(int cnt,int count);
void cmd_clear();
Error cmd_pwd();
Error cmd_time();
Error cmd_dir(int cnt,int count);
void dir_display(const string &path);
Error cmd_echo(int cnt,int count);
void cmd_help();
Error cmd_umask(int cnt,int count);
Error cmd_test(int cnt,int count);
Error cmd_exec(int cnt,int count);

#endif