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
		
	if(env_p)
		printf("Your %s is %s\n", name, env_p);


	return (0);
}



if (input[i] != '\0')
{
	char *ptr = (char *)input + i;
	while (ptr[j])
	{
		if (ptr[j] == ' ')
		{
			while (ptr[j] == ' ')
				j++;
			if (ptr[j] != '\0')
				write(1, " ", 1);
		}
		else if (ptr[j] == '\\')
		{
			int count = 0;
			while (ptr[j + count] == '\\')
				count++;

			int k = 0;
			while (k < count / 2)
			{
				write(1, "\\", 1);
				k++;
			}

			j += count;
			if (count % 2 != 0 && ptr[j] != '\0')
				j++; // skip unmatched single backslash
		}
		else
		{
			write(1, &ptr[j], 1);
			j++;
		}
	}
}
