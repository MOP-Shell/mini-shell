#include "../../includes/minishell.h"
#include "../../libft/libft.h"
#include "../../includes/utils.h"
#include "limits.h"
#include "../../includes/char_classification.h"

#define COLOR_GREEN "\033[1;32m"
#define COLOR_BLUE  "\033[1;34m"
#define COLOR_RESET "\033[0m"

char	*ft_str_arr_join(char **str_list, unsigned int str_count)
{
	unsigned int	total_len;
	unsigned int	result_len;
	unsigned int	i;
	char			*result;

	i = 0;
	total_len = 0;
	if (!str_list)
		return (NULL);
	while (i < str_count)
	{
		total_len += ft_strlen(str_list[i]);
		i++;
	}
	if (total_len == 0)
		return (ft_strdup(""));
	result = (char *)malloc(sizeof(char) * (total_len + 1));
	if (!result)
		return (NULL);
	i = -1;
	result_len = 0;
	while (++i < str_count && str_list[i])
		result_len += ft_strlcpy(&result[result_len], str_list[i], UINT_MAX);
	return (result);
}


int	str_arr_size(char **strings)
{
	int	i;

	if (!strings)
		return (-1);
	i = 0;
	while (strings[i])
		i++;
	return (i);
}

char *get_prompt(void)
{
    char *path = getcwd(NULL, 0);
    char *prompt;

    if (!path)
        return strdup(COLOR_GREEN "$ " COLOR_RESET);

    // Calculate total length for color codes + path + "$ " + reset + '\0'
    prompt = malloc(strlen(COLOR_BLUE) + strlen(path) + strlen(COLOR_GREEN) + 2 + strlen(COLOR_RESET) + 1);
    if (!prompt) {
        free(path);
        return NULL;
    }

    sprintf(prompt, COLOR_BLUE "%s" COLOR_GREEN "$ " COLOR_RESET, path);

    free(path);
    return prompt;
}
