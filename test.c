#include "minishell.h"


int main(int argc, char **argv)
{
	(void)argv;
	(void)argc;
	char *input;
	char *cwd;
	const char *name = "PATH";
	const char *env_p = getenv(name);
	
	//input = readline("Minishell>$ ");
		
	// if(env_p)
	// 	printf("Your %s is %s\n", name, env_p);
	char **inp;
	while(1)
	{
		input = readline("test> ");
		add_history(input);
		inp = ft_split(input, ' ');
		execvp("ping",inp);
	}
	

	return (0);
}

