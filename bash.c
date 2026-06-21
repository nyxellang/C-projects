#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <dirent.h>
#include <stdio.h>

char *bash_readline(void)
{
    char *line = nullptr;
    size_t bufsize = 0;

    if (getline(&line, &bufsize, stdin) == -1)
    {
        if (feof(stdin))
        {
            exit(EXIT_SUCCESS);
        }
        else
        {
            perror("Readline");
            exit(EXIT_FAILURE);
        }
    }
    return line;
}

#define BASH_TOK_BUFSIZE 64
#define BASH_TOK_DELIM " \t\r\n\a"

char **bash_split_line(char *line)
{
    int bufsize = BASH_TOK_BUFSIZE, position = 0;
    char **tokens = malloc(bufsize * sizeof(char*));
    char *token;

    if (!tokens)
    {
        fprintf(stderr, "BASH: Allocation error");
        exit (EXIT_FAILURE);
    }
    token = strtok(line, BASH_TOK_DELIM);
    while (token != nullptr)
    {
        tokens[position] = token;
        position++;

        if (position >= bufsize)
        {
            bufsize += BASH_TOK_BUFSIZE;
            char **tmp = realloc(tokens, bufsize * sizeof(char*));
            if (!tmp) {
                fprintf(stderr, "BASH: Allocation Error\n");
                free(tokens);
                exit(EXIT_FAILURE);
            }
            tokens = tmp;
        }
        token = strtok(nullptr, BASH_TOK_DELIM);
    }

    tokens[position] = nullptr;
    return tokens;
}

int bash_launch(char **args)
{
    pid_t pid, wpid;
    (void) wpid;
    int status;

    pid = fork();

    if (pid == 0)
    {
        if (execvp(args[0], args) == -1)
        {
            perror("Bash");
        }
        exit(EXIT_FAILURE);
    }
    else
    {
        do{
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
    return 1;
}

int bash_ls(char **args);
int bash_cd(char **args);
int bash_exit(char **args);
int bash_help(char **args);

char *builtin_str[] = {
  "cd",
  "help",
  "exit",
  "ls"
};

int (*builtin_func[]) (char **) = {
  &bash_cd,
  &bash_help,
  &bash_exit,
  &bash_ls
};

int bash_command_num() {
  return sizeof(builtin_str) / sizeof(char *);
}

int bash_cd(char **args)
{
    if (args[1] == nullptr)
    {
        fprintf(stderr, "Bash: expected argument to \"cd\"\n");
    }
    else
    {
        if (chdir(args[1]) != 0)
        {
            perror("Bash");
        }
    }

    return 1;
}

int bash_help(char **args)
{
    int i;
    (void)args;
    printf("Welcome to my Test BASH\n");
    printf("enter a command and watch it run\n");
    printf("the commands are as the follow\n");

    for (i = 0; i < bash_command_num(); i++)
    {
        printf("%s\n", builtin_str[i]);
    }

    return 1;
}

int bash_ls(char **args)
{
    DIR *dir = opendir(args[1] ? args[1] : ".");
    if (!dir)
    {
        perror("ls");
        return 1;
    }

    struct dirent *e;
    while ((e = readdir(dir)))
        printf("%s  ", e->d_name);

    printf("\n");
    closedir(dir);
    return 1;
}
int bash_exit(char **args)
{
    (void)args;
    return 0;
}
int bash_run(char **args)
{
    int i;

    if (args[0] == nullptr)
    {
        return 1;
    }

    for (i = 0; i < bash_command_num(); i++)
    {
        if (strcmp(args[0], builtin_str[i]) == 0)
        {
            return (*builtin_func[i])(args);
        }
    }

    return bash_launch(args);
}

void bash_loop(void)
{
    char cwd[1024];
    char *line;
    char **args;
    int status;
    signal(SIGINT, SIG_IGN);
    do {
        printf("⋊> %s ", getcwd(cwd, sizeof(cwd)));
        line = bash_readline();
        args = bash_split_line(line);
        status = bash_run(args);

        free (line);
        free (args);
    } while (status);
}

int main(int argc, char **argv)
{
    bash_loop();
    (void)argc;
    (void) argv;

    return 0;
}
