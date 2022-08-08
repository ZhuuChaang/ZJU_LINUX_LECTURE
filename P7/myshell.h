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
#include<vector>


#define YELLOW "\e[0;33m"
#define BLUE "\e[1;34m"
#define CYAN "\e[0;36m"
#define WHITE "\e[1;37m"
#define RED "\e[0;31m"
#define GREEN "\e[1;32m"
#define CLEAR "\033c"
#define DELIM " \n\t"
#define P_DELIM "|\n"
#define max_str_len 1024
#define max_process 128


using namespace std;

enum Error{
    SUCCESS,
    COMMON_ERROR,
    ARG_ERROR,
    EMPTY_ERROR,
    RANGE_ERROR,
    OUT_ERROR,
};

enum pstatus{
    RUN,
    SUSPEND,
    DONE,
};

enum ptype{
    BG,
    FG,
};

enum o_indicator{
    NONE,
    APPEND,
    OBLITERATE,
};

enum i_indicator{
    NOPUT,
    INPUT,
};

enum pipe_type{
    head,
    middle,
    tail,
};

class process{
    pid_t pid;
    string name;
    ptype type;
    pstatus status;
public:
    friend class process_table;
    friend void signal_handler(int sig_no);
    process(pid_t pid,string name,ptype type,pstatus status):pid(pid),name(name),type(type),status(status){}
    void init();
    void set(pid_t pid,string name,ptype type,pstatus status);
    void display(ptype atype);
    pair<ptype,pstatus> getinfo(){
        return pair<ptype,pstatus>(type,status);
    }
    void run(ptype type);
    void done();
};

class process_table{
    process * table;
    int * number;
    int shm_id;
public:
    friend Error cmd_jobs(int cnt,int count,process_table &table);
    friend Error cmd_BG(int cnt,int count,process_table &table);
    friend Error cmd_FG(int cnt,int count,process_table &table);
    friend void signal_handler(int sig_no);
    Error init();
    Error add_p(pid_t pid,string name,ptype type,pstatus status); 
    Error delete_p(pid_t pid);
    void shrink_to_fit();
    process* find_pid(pid_t pid);
    ~process_table();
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


class redirector{
    i_indicator i_id=NOPUT;
    o_indicator o_id=NONE;
    string i_path;
    string o_path;
    int i_fd;
    int o_fd;
public:
    friend class cmd_words;
    void init();
    void set(int op,string path);
    void heat();
    void anneal();
    void pipe_adjust(pipe_type p_t);
};

class exec_s{
public:
    bool is_bg=false;
    bool is_pipe=false;
};


class MY_PIPE{
    int number=0;
    vector<pipe_type> pipes;
    vector<string> pipe_buffer;
public:
    bool is_pipe();
    void init();
    Error pipe_parser();
    Error pipe_exec_command(cmd_words &words,int cnt,int count);
    Error pipe_executor(cmd_words &words,int cnt,int count,pipe_type p_t);
};

extern char** environ;
string buffer;
string weekdays[7]={"日","一","二","三","四","五","六"};
cmd_words words;
process_table p_table;
exec_s Exec_status;
struct sigaction receiver;
redirector r_direct;
int stdin_fd;
int stdout_fd;
int pipe_stdin_fd;
int pipe_stdout_fd;
MY_PIPE Pipes;



void print_prompt();
void get_command();
Error parser(cmd_words &words);
Error exec_command(cmd_words &words,int cnt,int count);
Error exec_innercmd(const cmd_words &words,int cnt,int count);
Error exec_outercmd(cmd_words &words,int cnt,int count);
void pipe_copy();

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
Error cmd_jobs(int cnt,int count,process_table &table);
Error cmd_BG(int cnt,int count,process_table &table);
Error cmd_FG(int cnt,int count,process_table &table);

void signal_handler(int sig_no);
void SIGCHLD_Handler(int sig_no,siginfo_t *info,void * vcontext);
void CHLD_init(struct sigaction &receiver);




#endif