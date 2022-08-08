#include "myshell.h"
_MYSHELL_H_
using namespace std;

Error process_table::init()
{
    Error ret;
    this->shm_id = shmget((key_t)1234, max_process * sizeof(process) + sizeof(int), 0666 | IPC_CREAT);
    if (this->shm_id == -1)
    {
        fputs("allocate shared memory failed\n", stderr);
        ret = COMMON_ERROR;
    }
    else
    {
        void *shm = shmat(this->shm_id, 0, 0);
        if (shm == (void *)(-1))
        {
            ret = COMMON_ERROR;
            fputs("connect to shared memory failed\n", stderr);
        }
        else
        {
            table = (process *)shm;
            number = (int *)((char *)shm + sizeof(process) * max_process);
            (*number) = 0;
            for (int i = 0; i < (*number); i++)
            {
                table[i].init();
            }
            (*number)++;
            table[0].set(getpid(), "toyshell", FG, RUN);
        }
    }
    return ret;
}

process_table::~process_table()
{
    shmdt(table);
    shmctl(shm_id, IPC_RMID, NULL);
}

void process::init()
{
    pid = -1;
}

void process::display(ptype atype)
{
    if (type == atype)
    {
        cout << pid << " ";
        cout << name << " ";
        switch (status)
        {
        case RUN:
            cout << "RUN" << endl;
            break;
        case DONE:
            cout << "DONE" << endl;
            break;
        case SUSPEND:
            cout << "SUSPEND" << endl;
            break;
        default:
            break;
        }
    }
}

void process::set(pid_t pid, string name, ptype type, pstatus status)
{
    this->name = name;
    this->pid = pid;
    this->status = status;
    this->type = type;
}

void process::run(ptype type)
{
    if (type == BG)
    {
        status = RUN;
        this->type = FG;
        cout << name << " is running now" << endl;
        kill(pid, SIGCONT);
    }
    else
    {
        int temp_status;
        this->type = FG;
        cout << name << " is running now" << endl;
        if (status != RUN)
        {
            status = RUN;
            kill(pid, SIGCONT);
        }
        waitpid(pid, &temp_status, 0);
    }
}

void process::done()
{
    status = DONE;
}

Error process_table::add_p(pid_t pid, string name, ptype type, pstatus status)
{
    if ((*number) >= max_process)
    {
        fputs("the process stack is full\n", stderr);
        return RANGE_ERROR;
    }
    else
    {
        table[*number].set(pid, name, type, status);
        (*number)++;
        return SUCCESS;
    }
}

Error process_table::delete_p(pid_t pid)
{
    int count = -1;
    for (int i = 0; i < (*number); i++)
    {
        if (table[i].pid = pid)
        {
            count = i;
        }
        if (count != -1 && i < ((*number) - 1))
        {
            table[i] = table[i + 1];
        }
    }
    if (count == -1)
    {
        return EMPTY_ERROR;
    }
    else
    {
        (*number)--;
        return SUCCESS;
    }
}

void process_table::shrink_to_fit()
{
    for (int i = 0; i < (*number); i++)
    {
        if (table[i].status == DONE)
        {
            this->delete_p(table[i].pid);
        }
    }
}

process *process_table::find_pid(pid_t pid)
{
    int count = -1;
    for (int i = 0; i < (*number); i++)
    {
        if (pid == table[i].pid)
        {
            count = i;
            break;
        }
    }
    if (count == -1)
    {
        return NULL;
    }
    else
    {
        return table + count;
    }
}

void signal_handler(int sig_no)
{
    cout << endl
         << "received"
         << " " << sig_no << endl;
    int count = (*p_table.number) - 1;
    for (int i = count; i >= 0; i--)
    {
        if (p_table.table[i].type == FG)
        {
            p_table.table[i].type = BG;
            p_table.table[i].status = SUSPEND;
            kill(p_table.table[i].pid, SIGSTOP);
            cout << "stop run: ";
            p_table.table[i].display(BG);
            break;
        }
    }
}

void SIGCHLD_Handler(int sig_no, siginfo_t *info, void *vcontext)
{
    process *pro = NULL;
    pid_t pid = info->si_pid;
    pro = p_table.find_pid(pid);
    if (pro != NULL)
    {
        pro->done();
    }
}

void CHLD_init(struct sigaction &receiver)
{
    memset(&receiver, 0, sizeof(receiver));
    receiver.sa_sigaction = SIGCHLD_Handler;
    sigemptyset(&receiver.sa_mask);
    receiver.sa_flags = SA_RESTART | SA_SIGINFO;
    sigaction(SIGCHLD, &receiver, NULL);
}

void print_prompt()
{
    char path[1024];
    char hostname[128];
    getcwd(path, 1024);
    gethostname(hostname, 128);
    cout << GREEN << "[toyshell]" << getlogin() << "@" << hostname;
    cout << WHITE ":";
    cout << BLUE << path;
    cout << WHITE "$ ";
}

void redirector::init()
{
    i_id = NOPUT;
    o_id = NONE;
    i_path.clear();
    i_path.shrink_to_fit();
    o_path.clear();
    o_path.shrink_to_fit();
}

void redirector::set(int op, string path)
{
    switch (op)
    {
    case 0:
        i_id = INPUT;
        i_path = path;
        break;

    case 1:
        o_id = APPEND;
        o_path = path;
        break;

    case 2:
        o_id = OBLITERATE;
        o_path = path;
        break;

    default:
        break;
    }
}

void redirector::heat()
{
    int ret;
    if (i_id == INPUT)
    {
        i_fd = open(i_path.c_str(), O_RDONLY, 0666);
        ret = dup2(i_fd, fileno(stdin));
        close(i_fd);
    }
    if (o_id == APPEND)
    {
        o_fd = open(o_path.c_str(), O_RDWR|O_CREAT | O_APPEND, 0666);
        ret = dup2(o_fd, fileno(stdout));
        close(o_fd);
    }
    else if (o_id == OBLITERATE)
    {
        o_fd = open(o_path.c_str(), O_RDWR| O_CREAT | O_TRUNC, 0666);
        ret = dup2(o_fd, fileno(stdout));
        close(o_fd);
    }
}

void redirector::anneal()
{
    int ret = 0;
    if (i_id == INPUT)
    {
        ret = dup2(stdin_fd, fileno(stdin));
        ret = close(stdin_fd);
    }
    if (o_id == APPEND || o_id == OBLITERATE)
    {
        ret = dup2(stdout_fd, fileno(stdout));
        ret = close(stdout_fd);
    }
    this->init();
}

void redirector::pipe_adjust(pipe_type p_t){
    if(p_t==head){
        o_id=OBLITERATE;
        o_path="pipe_out";
    }else if(p_t==tail){
        i_id=INPUT;
        i_path="pipe";       
    }else{
        i_id=INPUT;
        i_path="pipe";     
        o_id=OBLITERATE;
        o_path="pipe_out";    
    }
}

Error cmd_words::read_buffer()
{
    char *bite = NULL;
    bite = strtok(buffer.data(), DELIM);
    if (bite == NULL)
    {
        return EMPTY_ERROR;
    }
    words[size++] = bite;
    while (bite = strtok(NULL, DELIM))
    {
        if (size < 128)
        {
            if (strcmp(bite, "&") == 0)
            {
                Exec_status.is_bg = true;
            }
            else if (strcmp(bite, "<") == 0)
            {
                bite = strtok(NULL, DELIM);
                r_direct.set(0, bite);
            }
            else if (strcmp(bite, ">>") == 0)
            {
                bite = strtok(NULL, DELIM);
                r_direct.set(1, bite);
            }
            else if (strcmp(bite, ">") == 0)
            {
                bite = strtok(NULL, DELIM);
                r_direct.set(2, bite);
            }
            else
            {
                words[size++] = bite;
            }
        }
        else
        {
            return RANGE_ERROR;
        }
    }
    buffer.clear();
    buffer.shrink_to_fit();
    return SUCCESS;
}

void get_command()
{
    fgets(buffer.data(), 1023, stdin);
    buffer = string(buffer.data());
}

Error parser(cmd_words &words)
{
    Error ret = SUCCESS;
    words.refresh();
    ret = words.read_buffer();
    return ret;
}

Error exec_command(cmd_words &words, int cnt, int count)
{
    Error ret;
    stdin_fd=dup(fileno(stdin));
    stdout_fd=dup(fileno(stdout));
    r_direct.heat();
    ret = exec_innercmd(words, cnt, count);
    if (ret == OUT_ERROR)
    {
        exec_outercmd(words, cnt, count);
    }
    r_direct.anneal();
    return ret;
}

Error exec_outercmd(cmd_words &words, int cnt, int count)
{
    int ret = 0, wcnt = 0;
    char cmd[128];
    char *content[16];
    words.get_word(cmd, cnt, 1);
    for (int i = 1; i <= count; i++)
    {
        content[wcnt] = new char[16];
        words.get_word(content[wcnt++], cnt, i);
    }
    content[wcnt] = NULL;
    pid_t pid_f = fork();
    if (pid_f == 0)
    {
        char *p = new char[128];
        strcpy(p, "PARENT=/home/zhuchang/ZJU_LINUX_LECTURE/P7/myshell");
        putenv(p);
        ret = execvp(cmd, content);
        if (ret)
        {
            fputs("execute out command failed\n", stderr);
        }
        else
        {
            cout << "out cmd successed" << endl;
        }
        delete[] p;
        exit(EXIT_SUCCESS);
    }
    else if (pid_f > 0)
    {
        int status = 0;
        if (Exec_status.is_bg)
        {
            p_table.add_p(pid_f, cmd, BG, RUN);
            cout << cmd << " is running in background\n";
            waitpid(pid_f, &status, WNOHANG);
        }
        else
        {
            p_table.add_p(pid_f, cmd, FG, RUN);
            waitpid(pid_f, &status, WUNTRACED);
        }
    }
    else
    {
        fputs("fork a new process failed\n", stderr);
        for (int i = 0; i <= wcnt; i++)
        {
            delete[] content[i];
        }
        return COMMON_ERROR;
    }
    for (int i = 0; i <= wcnt; i++)
    {
        delete[] content[i];
    }
    return SUCCESS;
}

Error exec_innercmd(const cmd_words &words, int cnt, int count)
{
    Error ret = SUCCESS;
    const string cmd = words.words[cnt];
    bool virgin = true;
    if (cmd.compare("clear") == 0)
    {
        cmd_clear();
        virgin = false;
    }
    else if (cmd.compare("set") == 0)
    {
        cmd_set();
        virgin = false;
    }
    else if (cmd.compare("pwd") == 0)
    {
        ret = cmd_pwd();
        virgin = false;
    }
    else if (cmd.compare("time") == 0)
    {
        ret = cmd_time();
        virgin = false;
    }
    else if (cmd.compare("dir") == 0)
    {
        ret = cmd_dir(cnt, count);
        virgin = false;
    }
    else if (cmd.compare("cd") == 0)
    {
        ret = cmd_cd(cnt, count);
        virgin = false;
    }
    else if (cmd.compare("exit") == 0)
    {
        cmd_exit();
        virgin = false;
    }
    else if (cmd.compare("echo") == 0)
    {
        ret = cmd_echo(cnt, count);
        virgin = false;
    }
    else if (cmd.compare("help") == 0)
    {
        cmd_help();
        virgin = false;
    }
    else if (cmd.compare("umask") == 0)
    {
        ret = cmd_umask(cnt, count);
        virgin = false;
    }
    else if (cmd.compare("test") == 0)
    {
        ret = cmd_test(cnt, count);
        virgin = false;
    }
    else if (cmd.compare("exec") == 0)
    {
        ret = cmd_exec(cnt, count);
        virgin = false;
    }
    else if (cmd.compare("jobs") == 0)
    {
        ret = cmd_jobs(cnt, count, p_table);
        virgin = false;
    }
    else if (cmd.compare("bg") == 0)
    {
        ret = cmd_BG(cnt, count, p_table);
        virgin = false;
    }
    else if (cmd.compare("fg") == 0)
    {
        ret = cmd_FG(cnt, count, p_table);
        virgin = false;
    }
    if (virgin == true)
    {
        return OUT_ERROR;
    }
    return ret;
}

void cmd_set()
{
    for (int i = 0; environ[i] != nullptr; i++)
    {
        cout << environ[i] << endl;
    }
}

Error cmd_cd(int cnt, int count)
{
    char new_path[1024];
    Error ret = SUCCESS;
    if (count == 1)
    {
        cmd_pwd();
    }
    else if (count == 2)
    {
        words.get_word(new_path, cnt, count);
        struct stat sbuffer;
        if (access(new_path, F_OK) != F_OK)
        {
            ret = EMPTY_ERROR;
            fputs("the path doesn't exsit\n", stderr);
        }
        else if (stat(new_path, &sbuffer) != 0 || S_ISDIR(sbuffer.st_mode) == 0)
        {
            ret = ARG_ERROR;
            int a = stat(new_path, &sbuffer);
            fputs("the path is not a directory \n", stderr);
        }
        else
        {
            ret = SUCCESS;
            setenv("PWD", new_path, 1);
            chdir(new_path);
        }
    }
    else
    {
        ret = ARG_ERROR;
        fputs("the you have input too much paths \n", stderr);
    }
    return ret;
}

void cmd_clear()
{
    fputs(CLEAR, stdout);
}

Error cmd_pwd()
{
    char path[1024];
    getcwd(path, 1024);
    cout << path << endl;
    return SUCCESS;
}

Error cmd_time()
{
    timespec time;
    clock_gettime(CLOCK_REALTIME, &time);
    tm now_time;
    localtime_r(&time.tv_sec, &now_time);
    cout << (now_time.tm_year + 1900) << "年" << (now_time.tm_mon + 1) << "月" << now_time.tm_mday << "日 ";
    cout << now_time.tm_hour << ":" << now_time.tm_min << ":" << now_time.tm_sec << " ";
    cout << "星期";
    cout << weekdays[now_time.tm_wday] << " ";
    cout << now_time.tm_zone << endl;
    return SUCCESS;
}

Error cmd_dir(int cnt, int count)
{
    char path[1024];
    if (count == 1)
    {
        getcwd(path, 1024);
        dir_display(path);
    }
    else if (count == 2)
    {
        words.get_word(path, cnt, count);
        dir_display(path);
    }
    else
    {
        for (int i = 2; i <= count; i++)
        {
            words.get_word(path, cnt, i);
            cout << path << " :" << endl;
            dir_display(path);
        }
    }
    return SUCCESS;
}

void dir_display(const string &path)
{
    DIR *dir = NULL;
    struct dirent *it;

    dir = opendir(path.c_str());
    if (dir == NULL)
    {
        fputs("the directory doesn't exsit\n", stderr);
    }
    else
    {
        while ((it = readdir(dir)) != NULL)
        {
            if (strcmp(it->d_name, ".") == 0 || strcmp(it->d_name, "..") == 0)
            {
                continue;
            }
            cout << it->d_name << "  ";
        }
        cout << endl;
    }
    closedir(dir);
}

void cmd_exit()
{
    p_table.~process_table();
    exit(0);
}

Error cmd_echo(int cnt, int count)
{
    Error ret = SUCCESS;
    if (count == 1)
    {
        cout << endl;
        ret = SUCCESS;
    }
    else
    {
        char content[128];
        for (int i = 2; i <= count; i++)
        {
            words.get_word(content, cnt, i);
            cout << content << " ";
        }
        cout << endl;
        ret = SUCCESS;
    }
    return ret;
}

void cmd_help()
{
    ifstream fp;
    fp.open("help", ifstream::in);
    char line[256];
    while (fp.getline(line, 256))
    {
        cout << line << endl;
    }
    fp.close();
}

Error cmd_umask(int cnt, int count)
{
    Error ret = SUCCESS;
    mode_t tmp;
    tmp = umask(0);
    if (count == 1)
    {
        ret = SUCCESS;
        umask(tmp);
        cout << setw(4) << setfill('0') << tmp << endl;
    }
    else if (count == 2)
    {
        char new_mask[128];
        words.get_word(new_mask, cnt, count);
        int len = 0;
        if ((len = strlen(new_mask)) > 4)
        {
            fputs("out of range\n", stderr);
            ret = RANGE_ERROR;
        }
        else
        {
            for (int i = 0; i < len; i++)
            {
                if (new_mask[i] > '7' || new_mask[i] < '0')
                {
                    fputs("out of range\n", stderr);
                    ret = RANGE_ERROR;
                    break;
                }
            }
            if (ret == SUCCESS)
            {
                umask(atoi(new_mask) % 1000);
            }
        }
    }
    else
    {
        fputs("too much arguments\n", stderr);
        ret = ARG_ERROR;
    }
    return ret;
}

Error cmd_test(int cnt, int count)
{
    Error ret = SUCCESS;
    if (count == 4)
    {
        struct stat sbuff1;
        struct stat sbuff2;
        char path1[128];
        char path2[128];
        words.get_word(path1, cnt, 2);
        words.get_word(path2, cnt, 4);
        if (stat(path1, &sbuff1) != 0)
        {
            ret = COMMON_ERROR;
            fputs("file or path not existing\n", stderr);
        }
        else if (stat(path2, &sbuff2) != 0)
        {
            ret = COMMON_ERROR;
            fputs("file or path not existing\n", stderr);
        }
        else
        {
            char option[16];
            words.get_word(option, cnt, 3);
            if (strcmp(option, "-ef") == 0)
            {
                ret = SUCCESS;
                if (sbuff1.st_ino == sbuff2.st_ino && sbuff1.st_dev == sbuff1.st_dev)
                {
                    cout << "true" << endl;
                }
                else
                {
                    cout << "false" << endl;
                }
            }
            else if (strcmp(option, "-nt") == 0)
            {
                ret = SUCCESS;
                if (sbuff1.st_mtim.tv_sec > sbuff2.st_mtim.tv_sec)
                {
                    cout << "true" << endl;
                }
                else
                {
                    cout << "false" << endl;
                }
            }
            else if (strcmp(option, "-ot") == 0)
            {
                ret = SUCCESS;
                if (sbuff1.st_mtim.tv_sec < sbuff2.st_mtim.tv_sec)
                {
                    cout << "true" << endl;
                }
                else
                {
                    cout << "false" << endl;
                }
            }
            else
            {
                ret = COMMON_ERROR;
                fputs("unknow option,see help\n", stderr);
            }
        }
    }
    else if (count == 3)
    {
        struct stat sbuffer;
        char path[128];
        char option[16];
        words.get_word(path, cnt, 3);
        words.get_word(option, cnt, 2);
        if (stat(path, &sbuffer) != 0)
        {
            cout << "false" << endl;
            ret = SUCCESS;
        }
        else
        {
            if (strcmp(option, "-e") == 0)
            {
                ret = SUCCESS;
                cout << "true" << endl;
            }
            else if (strcmp(option, "-d") == 0)
            {
                ret = SUCCESS;
                if (S_ISDIR(sbuffer.st_mode))
                {
                    cout << "true" << endl;
                }
                else
                {
                    cout << "false" << endl;
                }
            }
            else
            {
                ret = COMMON_ERROR;
                fputs("unknow option,see help\n", stderr);
            }
        }
    }
    else
    {
        ret = ARG_ERROR;
        fputs("wrong number of arguments\n", stderr);
    }
    return ret;
}

Error cmd_exec(int cnt, int count)
{
    Error ret;
    if (count != 2)
    {
        ret = ARG_ERROR;
        fputs("wrong number of arguments\n", stderr);
    }
    else
    {
        char cmd[128];
        words.get_word(cmd, cnt, 2);
        char *p = strtok(cmd, "\n");
        char *arg[5] = {NULL};
        arg[0] = p;
        if (execvp(p, arg))
        {
            fputs("can not execute this command\n", stderr);
            ret = COMMON_ERROR;
        }
        else
        {
            ret = SUCCESS;
        }
    }
    return ret;
}

Error cmd_jobs(int cnt, int count, process_table &table)
{
    if (count != 1)
    {
        fputs("wrong number of arguments\n", stderr);
        return ARG_ERROR;
    }
    else
    {
        for (int i = 0; i < (*table.number); i++)
        {
            table.table[i].display(BG);
        }
    }
    table.shrink_to_fit();
    return SUCCESS;
}

Error cmd_BG(int cnt, int count, process_table &table)
{
    if (count == 1)
    {
        int end = *table.number;
        for (int i = end - 1; i >= 0; i--)
        {
            pair<ptype, pstatus> info;
            info = table.table[i].getinfo();
            if (info.first == BG && info.second == SUSPEND)
            {
                table.table[i].run(BG);
                break;
            }
        }
    }
    else
    {
        fputs("specific bg is coming soon", stderr);
        return COMMON_ERROR;
    }
    return SUCCESS;
}

Error cmd_FG(int cnt, int count, process_table &table)
{
    if (count == 1)
    {
        int end = *table.number;
        for (int i = end - 1; i >= 0; i--)
        {
            pair<ptype, pstatus> info;
            info = table.table[i].getinfo();
            if (info.first == BG)
            {
                table.table[i].run(FG);
                break;
            }
        }
    }
    else
    {
        fputs("specific fg is coming soon", stderr);
        return COMMON_ERROR;
    }
    return SUCCESS;
}


bool MY_PIPE::is_pipe(){

    pipe_type p_t=head;
    for(int i=0;i<buffer.length();i++){
        if(buffer[i-1]==' '&&buffer[i]=='|'&&buffer[i+1]==' '){
            pipes.push_back(p_t);
            if(p_t==head){
                p_t=middle;
            }
        }
    }
    pipes.push_back(tail);
    number=pipes.size();
    if(p_t==head){
        return false;
    }else{
        return true;
    }
}

void MY_PIPE::init(){
    this->pipe_buffer.clear();
    this->pipe_buffer.shrink_to_fit();
    this->pipes.clear();
    this->pipes.shrink_to_fit();
}

Error MY_PIPE::pipe_exec_command(cmd_words &words,int cnt,int count){
    words.refresh();
    for(int i=0;i<this->number;i++){
        buffer.clear();
        buffer.shrink_to_fit();
        buffer=pipe_buffer[i];
        parser(words);
        r_direct.pipe_adjust(this->pipes[i]);
        exec_command(words,0,words.get_usage());
        pipe_copy();
    }
    return SUCCESS;
}

Error MY_PIPE::pipe_parser(){
    char * bite=NULL;
    bite=strtok(buffer.data(),P_DELIM);
    if(bite==NULL){
        return EMPTY_ERROR;
    }
    pipe_buffer.push_back(string(bite));
    while(bite=strtok(NULL,P_DELIM)){
        pipe_buffer.push_back(string(bite));
    }
    buffer.clear();
    buffer.shrink_to_fit();
    return SUCCESS;
}

void pipe_copy(){
    char buff[1024];
    int len;
    int fd1,fd2;
    fd1=open("pipe_out",O_RDONLY,0666);
    fd2=open("pipe",O_RDWR|O_CREAT|O_TRUNC,0666);
    while(len=(read(fd1,buff,1024))){
        write(fd2,buff,len);
    }
}