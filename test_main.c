// filepath: test_main.c
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_main.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: test                                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/XX XX:XX:XX by test              #+#    #+#             */
/*   Updated: 2025/01/XX XX:XX:XX by test             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <assert.h>
#include <string.h>

// Test colors for output
#define GREEN "\033[0;32m"
#define RED "\033[0;31m"
#define YELLOW "\033[1;33m"
#define BLUE "\033[0;34m"
#define NC "\033[0m"

// Test counters
static int tests_run = 0;
static int tests_passed = 0;
static int tests_failed = 0;

// Test helper macros
#define TEST_ASSERT(condition, test_name) \
	do { \
		tests_run++; \
		if (condition) { \
			printf(GREEN "[PASS] " NC "%s\n", test_name); \
			tests_passed++; \
		} else { \
			printf(RED "[FAIL] " NC "%s\n", test_name); \
			tests_failed++; \
		} \
	} while(0)

#define TEST_START(module_name) \
	printf(BLUE "\n=== Testing %s ===\n" NC, module_name)

#define TEST_END() \
	printf(YELLOW "\nTests run: %d | Passed: %d | Failed: %d\n" NC, \
		   tests_run, tests_passed, tests_failed)

// Test Environment Functions
void test_environment_functions(void)
{
	TEST_START("Environment Functions");
	
	t_env *env = NULL;
	char *test_env[] = {"PATH=/usr/bin", "HOME=/home/test", "USER=testuser", NULL};
	
	// Test environment initialization
	int result = ft_envinit(&env, test_env);
	TEST_ASSERT(result == 1, "Environment initialization");
	TEST_ASSERT(env != NULL, "Environment list created");
	
	// Test getting environment values
	char *home = get_env_value(env, "HOME");
	TEST_ASSERT(home && strcmp(home, "/home/test") == 0, "Get HOME environment variable");
	
	char *path = get_env_value(env, "PATH");
	TEST_ASSERT(path && strcmp(path, "/usr/bin") == 0, "Get PATH environment variable");
	
	char *nonexistent = get_env_value(env, "NONEXISTENT");
	TEST_ASSERT(nonexistent == NULL, "Get non-existent environment variable");
	
	// Test environment size
	int size = env_size(env);
	TEST_ASSERT(size == 3, "Environment size calculation");
	
	// Test environment to string array conversion
	char **env_array = env_to_str(env);
	TEST_ASSERT(env_array != NULL, "Environment to string array conversion");
	TEST_ASSERT(env_array[0] != NULL, "First environment string exists");
	
	// Test shell level increment
	ft_shell_lvl(&env);
	char *shlvl = get_env_value(env, "SHLVL");
	TEST_ASSERT(shlvl != NULL, "SHLVL variable exists after increment");
	
	printf("Environment tests completed\n");
}

// Test Parsing Functions
void test_parsing_functions(void)
{
	TEST_START("Parsing Functions");
	
	t_env *env = NULL;
	char *test_env[] = {"HOME=/home/test", "PATH=/usr/bin", NULL};
	ft_envinit(&env, test_env);
	
	// Test quote detection
	int unclosed1 = has_unclosed_quotes("echo \"hello world\"");
	TEST_ASSERT(unclosed1 == 0, "Properly closed double quotes");
	
	int unclosed2 = has_unclosed_quotes("echo \"hello");
	TEST_ASSERT(unclosed2 != 0, "Unclosed double quotes detection");
	
	int unclosed3 = has_unclosed_quotes("echo 'hello world'");
	TEST_ASSERT(unclosed3 == 0, "Properly closed single quotes");
	
	// Test command parsing
	t_cmd *cmds = parce("echo hello", &env);
	TEST_ASSERT(cmds != NULL, "Basic command parsing");
	
	// Test empty input
	t_cmd *empty_cmds = parce("", &env);
	TEST_ASSERT(empty_cmds == NULL, "Empty input parsing");
	
	// Test input with only spaces
	t_cmd *space_cmds = parce("   ", &env);
	TEST_ASSERT(space_cmds == NULL, "Space-only input parsing");
	
	printf("Parsing tests completed\n");
}

// Test Tokenizer Functions
void test_tokenizer_functions(void)
{
	TEST_START("Tokenizer Functions");
	
	t_env *env = NULL;
	char *test_env[] = {"HOME=/home/test", "VAR=value", NULL};
	ft_envinit(&env, test_env);
	
	// Test special character detection
	TEST_ASSERT(is_special_char("hello|world", 5) == 1, "Pipe character detection");
	TEST_ASSERT(is_special_char("hello>world", 5) == 1, "Redirect out detection");
	TEST_ASSERT(is_special_char("hello<world", 5) == 1, "Redirect in detection");
	TEST_ASSERT(is_special_char("helloworld", 5) == 0, "Regular character detection");
	
	// Test token type identification
	int i = 0;
	t_tk_type type1 = get_token_type(">>test", &i);
	TEST_ASSERT(type1 == TOKEN_REDIR_APPEND, "Append redirection token");
	
	i = 0;
	t_tk_type type2 = get_token_type("<<test", &i);
	TEST_ASSERT(type2 == TOKEN_HEREDOC, "Heredoc token");
	
	i = 0;
	t_tk_type type3 = get_token_type("|test", &i);
	TEST_ASSERT(type3 == TOKEN_PIPE, "Pipe token");
	
	printf("Tokenizer tests completed\n");
}

// Test Error Handling
void test_error_handling(void)
{
	TEST_START("Error Handling");
	
	// Test unsupported syntax detection
	int syntax1 = check_unsupported_syntax("echo hello; echo world");
	TEST_ASSERT(syntax1 == 1, "Semicolon syntax detection");
	
	int syntax2 = check_unsupported_syntax("echo hello ||| echo world");
	TEST_ASSERT(syntax2 == 1, "Triple pipe syntax detection");
	
	int syntax3 = check_unsupported_syntax("echo hello | echo world");
	TEST_ASSERT(syntax3 == 0, "Valid pipe syntax");
	
	// Test redirection errors
	int redir1 = redirect_errors("echo hello >");
	TEST_ASSERT(redir1 != 0, "Incomplete redirection detection");
	
	int redir2 = redirect_errors("echo hello > file.txt");
	TEST_ASSERT(redir2 == 0, "Valid redirection");
	
	printf("Error handling tests completed\n");
}

// Test Built-in Utilities
void test_builtin_utilities(void)
{
	TEST_START("Built-in Utilities");
	
	// Test variable name extraction
	char *var1 = get_var_name("HOME=/home/test");
	TEST_ASSERT(var1 && strcmp(var1, "HOME") == 0, "Extract variable name");
	if (var1) free(var1);
	
	char *var2 = get_var_name("PATH=/usr/bin:/bin");
	TEST_ASSERT(var2 && strcmp(var2, "PATH") == 0, "Extract PATH variable name");
	if (var2) free(var2);
	
	char *var3 = get_var_name("VAR+=value");
	TEST_ASSERT(var3 && strcmp(var3, "VAR") == 0, "Extract variable with += assignment");
	if (var3) free(var3);
	
	// Test string trimming
	char *trimmed1 = env_trim("  hello  ");
	TEST_ASSERT(trimmed1 && strcmp(trimmed1, "hello") == 0, "Trim spaces from string");
	if (trimmed1) free(trimmed1);
	
	char *trimmed2 = env_trim("");
	TEST_ASSERT(trimmed2 && strcmp(trimmed2, "") == 0, "Trim empty string");
	if (trimmed2) free(trimmed2);
	
	printf("Built-in utility tests completed\n");
}

// Test String Utilities
void test_string_utilities(void)
{
	TEST_START("String Utilities");
	
	// Test ft_lockstr function
	char **arr = NULL;
	char **new_arr = ft_lockstr(arr, "hello");
	TEST_ASSERT(new_arr != NULL, "Create new string array");
	TEST_ASSERT(new_arr[0] && strcmp(new_arr[0], "hello") == 0, "First element added");
	TEST_ASSERT(new_arr[1] == NULL, "Array null terminated");
	
	// Add another string
	char **newer_arr = ft_lockstr(new_arr, "world");
	TEST_ASSERT(newer_arr != NULL, "Expand string array");
	TEST_ASSERT(newer_arr[1] && strcmp(newer_arr[1], "world") == 0, "Second element added");
	TEST_ASSERT(newer_arr[2] == NULL, "Expanded array null terminated");
	
	// Test alloc_result function
	char *result1 = alloc_result(ft_strdup("hello"), ft_strdup(" world"));
	TEST_ASSERT(result1 && strcmp(result1, "hello world") == 0, "String concatenation");
	if (result1) free(result1);
	
	char *result2 = alloc_result(NULL, ft_strdup("test"));
	TEST_ASSERT(result2 && strcmp(result2, "test") == 0, "Concatenation with NULL first string");
	if (result2) free(result2);
	
	printf("String utility tests completed\n");
}

// Test Linked List Operations
void test_linked_list_operations(void)
{
	TEST_START("Linked List Operations");
	
	// Test token list operations
	t_token *token_list = NULL;
	push_back(ft_strdup("hello"), &token_list, TOKEN_WORD);
	TEST_ASSERT(token_list != NULL, "Token added to empty list");
	TEST_ASSERT(token_list->value && strcmp(token_list->value, "hello") == 0, "Token value correct");
	
	push_back(ft_strdup("world"), &token_list, TOKEN_WORD);
	TEST_ASSERT(token_list->next != NULL, "Second token added");
	TEST_ASSERT(token_list->next->value && strcmp(token_list->next->value, "world") == 0, "Second token value correct");
	
	// Test command list operations
	t_cmd *cmd_list = NULL;
	t_cmd *cmd1 = command_init();
	TEST_ASSERT(cmd1 != NULL, "Command initialization");
	TEST_ASSERT(cmd1->args == NULL, "Command args initialized to NULL");
	TEST_ASSERT(cmd1->pipe == 0, "Command pipe flag initialized");
	
	cmd_push_back(&cmd_list, cmd1);
	TEST_ASSERT(cmd_list == cmd1, "Command added to list");
	
	// Cleanup
	free_token_list(&token_list);
	TEST_ASSERT(token_list == NULL, "Token list freed");
	
	printf("Linked list tests completed\n");
}

// Integration Tests
void test_integration(void)
{
	TEST_START("Integration Tests");
	
	t_env *env = NULL;
	char *test_env[] = {"HOME=/home/test", "PATH=/usr/bin", "USER=testuser", NULL};
	ft_envinit(&env, test_env);
	ft_shell_lvl(&env);
	
	// Test complete parsing flow
	t_cmd *cmds1 = parce("echo hello world", &env);
	TEST_ASSERT(cmds1 != NULL, "Complete parsing of simple command");
	
	t_cmd *cmds2 = parce("echo $HOME", &env);
	TEST_ASSERT(cmds2 != NULL, "Complete parsing with environment variable");
	
	t_cmd *cmds3 = parce("echo \"hello world\"", &env);
	TEST_ASSERT(cmds3 != NULL, "Complete parsing with quoted string");
	
	// Test error cases
	t_cmd *cmds4 = parce("echo \"unclosed", &env);
	TEST_ASSERT(cmds4 == NULL, "Error handling for unclosed quotes");
	
	t_cmd *cmds5 = parce("echo hello;", &env);
	TEST_ASSERT(cmds5 == NULL, "Error handling for unsupported syntax");
	
	printf("Integration tests completed\n");
}

// Performance Tests
void test_performance(void)
{
	TEST_START("Performance Tests");
	
	t_env *env = NULL;
	char *test_env[] = {"HOME=/home/test", "PATH=/usr/bin", NULL};
	ft_envinit(&env, test_env);
	
	// Test with large input
	char large_input[1000];
	strcpy(large_input, "echo ");
	for (int i = 0; i < 100; i++) {
		strcat(large_input, "arg ");
	}
	
	t_cmd *large_cmd = parce(large_input, &env);
	TEST_ASSERT(large_cmd != NULL, "Parsing large input");
	
	// Test with many environment variables
	t_env *large_env = NULL;
	char *large_env_array[100];
	char env_vars[100][50];
	for (int i = 0; i < 99; i++) {
		sprintf(env_vars[i], "VAR%d=value%d", i, i);
		large_env_array[i] = env_vars[i];
	}
	large_env_array[99] = NULL;
	
	int result = ft_envinit(&large_env, large_env_array);
	TEST_ASSERT(result == 1, "Initialize large environment");
	
	int size = env_size(large_env);
	TEST_ASSERT(size == 99, "Large environment size");
	
	printf("Performance tests completed\n");
}

// Main test runner
void run_all_tests(void)
{
	printf(BLUE "\n======================================\n");
	printf("       MINISHELL TEST SUITE\n");
	printf("======================================\n" NC);
	
	test_environment_functions();
	test_parsing_functions();
	test_tokenizer_functions();
	test_error_handling();
	test_builtin_utilities();
	test_string_utilities();
	test_linked_list_operations();
	test_integration();
	test_performance();
	
	printf(BLUE "\n======================================\n");
	printf("         TEST SUMMARY\n");
	printf("======================================\n" NC);
	TEST_END();
	
	if (tests_failed == 0) {
		printf(GREEN "\nAll tests passed! 🎉\n" NC);
	} else {
		printf(RED "\nSome tests failed. Please check the implementation.\n" NC);
	}
}

// Manual test commands for shell testing
void print_manual_test_commands(void)
{
	printf(YELLOW "\n======================================\n");
	printf("      MANUAL TEST COMMANDS\n");
	printf("======================================\n" NC);
	
	printf("\n" BLUE "Basic Commands:\n" NC);
	printf("echo hello world\n");
	printf("pwd\n");
	printf("env\n");
	
	printf("\n" BLUE "Environment Variables:\n" NC);
	printf("echo $HOME\n");
	printf("echo $PATH\n");
	printf("echo $?\n");
	printf("echo $NONEXISTENT\n");
	
	printf("\n" BLUE "Quotes:\n" NC);
	printf("echo \"hello world\"\n");
	printf("echo 'hello world'\n");
	printf("echo \"$HOME\"\n");
	printf("echo '$HOME'\n");
	
	printf("\n" BLUE "Redirection:\n" NC);
	printf("echo test > output.txt\n");
	printf("cat output.txt\n");
	printf("echo append >> output.txt\n");
	printf("cat < output.txt\n");
	
	printf("\n" BLUE "Pipes:\n" NC);
	printf("echo hello | cat\n");
	printf("env | grep PATH\n");
	printf("ls | head -5\n");
	
	printf("\n" BLUE "Error Cases:\n" NC);
	printf("echo \"unclosed quote\n");
	printf("|\n");
	printf("echo test >\n");
	printf("echo hello; echo world\n");
	printf("echo hello |||\n");
	
	printf("\n" BLUE "Tilde Expansion:\n" NC);
	printf("echo ~\n");
	printf("echo ~/Desktop\n");
	
	printf("\n" BLUE "Complex Commands:\n" NC);
	printf("echo \"$HOME/test\" | cat > ~/output.txt\n");
	printf("cat ~/output.txt | grep test\n");
	printf("echo test | cat | cat | cat\n");
	
	printf(YELLOW "\n======================================\n" NC);
}

// Test main function - can be called from your main.c
int test_main(void)
{
	printf("Starting Minishell Test Suite...\n");
	
	// Run automated tests
	run_all_tests();
	
	// Print manual test commands
	print_manual_test_commands();
	
	return (tests_failed == 0) ? 0 : 1;
}

// Alternative: Individual test functions that can be called separately
void test_env_only(void)
{
	tests_run = tests_passed = tests_failed = 0;
	test_environment_functions();
	TEST_END();
}

void test_parsing_only(void)
{
	tests_run = tests_passed = tests_failed = 0;
	test_parsing_functions();
	TEST_END();
}

void test_tokenizer_only(void)
{
	tests_run = tests_passed = tests_failed = 0;
	test_tokenizer_functions();
	TEST_END();
}

// Quick test function for debugging
void quick_test(void)
{
	printf("Running quick test...\n");
	
	t_env *env = NULL;
	char *test_env[] = {"HOME=/home/test", NULL};
	ft_envinit(&env, test_env);
	
	printf("Environment initialized: %s\n", env ? "YES" : "NO");
	
	char *home = get_env_value(env, "HOME");
	printf("HOME value: %s\n", home ? home : "NULL");
	
	t_cmd *cmd = parce("echo hello", &env);
	printf("Command parsed: %s\n", cmd ? "YES" : "NO");
	
	printf("Quick test completed.\n");
}