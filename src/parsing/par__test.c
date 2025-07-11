

#include "../../minishell.h"


void	print_string_array(char **arr, const char *label)
{
    int	i;

    if (!arr)
    {
        printf("  %s: NULL\n", label);
        return ;
    }
    printf("  %s: ", label);
    i = 0;
    while (arr[i])
    {
        printf("'%s' ", arr[i]);
        i++;
    }
    printf("\n");
}

void	print_parsed_commands(t_cmd *cmds)
{
    t_cmd	*current;
    int		cmd_num;

    printf("\n=== PARSED COMMANDS DEBUG ===\n");
    current = cmds;
    cmd_num = 1;
    
    if (!current)
    {
        printf("❌ No commands parsed!\n");
        printf("=== END PARSED COMMANDS ===\n\n");
        return ;
    }
    
    while (current)
    {
        printf("🔸 Command %d:\n", cmd_num);
        
        // Print arguments
        print_string_array(current->args, "Args");
        
        // Print input file
        if (current->infile)
            printf("  Input file: '%s'\n", current->infile);
        else
            printf("  Input file: NULL\n");
        
        // Print output files
        print_string_array(current->outfile, "Output files");
        
        // Print heredoc
        print_string_array(current->heredoc, "Heredoc");
        
        // Print command path
        if (current->cmd_path)
            printf("  Command path: '%s'\n", current->cmd_path);
        else
            printf("  Command path: NULL\n");
        
        // Print flags
        printf("  Pipe: %s\n", current->pipe ? "YES" : "NO");
        printf("  Append: %s\n", current->append ? "YES" : "NO");
        printf("  PID: %d\n", current->pid);
        
        printf("  ---\n");
        current = current->next;
        cmd_num++;
    }
    printf("=== END PARSED COMMANDS ===\n\n");
}

void	print_tokens_debug(t_token *tokens)
{
    t_token	*current;
    int		token_num;
    const char *type_names[] = {
        "WORD", "PIPE", "REDIR_OUT", "REDIR_IN", 
        "REDIR_APPEND", "HEREDOC", "OR", "AND"
    };

    printf("\n=== TOKENS DEBUG ===\n");
    current = tokens;
    token_num = 1;
    
    if (!current)
    {
        printf("❌ No tokens created!\n");
        printf("=== END TOKENS ===\n");
        return;
    }
    
    while (current)
    {
        printf("Token %d: '%s' (Type: %s)\n", 
            token_num, 
            current->value ? current->value : "NULL", 
            type_names[current->type]);
        current = current->next;
        token_num++;
    }
    printf("=== END TOKENS ===\n");
}



