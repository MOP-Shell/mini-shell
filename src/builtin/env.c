// #include "../../libft/libft.h"
// #include "../../includes/env.h"

// void	builtin_env(t_list *env, int fd[2])
// {
// 	t_entry	*node;

// 	while (env)
// 	{
// 		node = env->content;
// 		if (node->value && *node->value)
// 		{
// 			ft_putstr_fd(node->key, fd[1]);
// 			ft_putstr_fd("=", fd[1]);
// 			ft_putstr_fd(node->value, fd[1]);
// 			ft_putstr_fd("\n", fd[1]);
// 		}
// 		env = env->next;
// 	}
// }
