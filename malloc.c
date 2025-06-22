# include <stdio.h>
# include <stdlib.h>
# include <string.h>



char *ft_strdup(char *src)
{
	int i = 0;
	char *dup;

	dup = (char *)malloc(3);        //  |000000|000000|000000|000000|000000|000000|
	if (!dup)
		return NULL;
	while (src[i])
	{
		dup[i] = src[i];
		i++;
	}
	dup[3] = '\0';
	return(dup);	
}

int main ()
{
	
	char *strd;

	strd = ft_strdup("1337");
	printf("%p\n", strd);
	//free(strd);
}
