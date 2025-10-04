/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: byeolee <byeolee@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 18:22:59 by byeolee           #+#    #+#             */
/*   Updated: 2025/09/27 18:25:50 by byeolee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	set_env(t_shell *sh, char *key, char *value)
{
	int		i;
	int		key_len;
	char	*new_var;
	char	*temp;

	i = 0;
	key_len = ft_strlen(key);
	while (sh->envp[i])
	{
		if (ft_strncmp(sh->envp[i], key, key_len) == 0 && \
			(sh->envp[i][key_len] == '=' || sh->envp[i][key_len] == '\0'))
		{
			free(sh->envp[i]);
			temp = ft_strjoin(key, "=");
			new_var = ft_strjoin(temp, value);
			free(temp);
			sh->envp[i] = new_var;
			return ;
		}
		i++;
	}
	add_new_env(sh, key, value);
}

static int	validate_cd_args(char **argv)
{
	if (argv[1] && argv[2])
	{
		ft_putstr_fd("minishell: cd: too many arguments\n", 2);
		g_shell_sig = 1;
		return (0);
	}
	return (1);
}

static void	change_directory(t_shell *sh, char *path, char *old_pwd)
{
	char	new_pwd[1024];

	if (chdir(path) != 0)
	{
		ft_putstr_fd("minishell: cd: ", 2);
		perror(path);
		g_shell_sig = 1;
		return ;
	}
	set_env(sh, "OLDPWD", old_pwd);
	if (getcwd(new_pwd, sizeof(new_pwd)) != NULL)
		set_env(sh, "PWD", new_pwd);
	else
	{
		perror("minishell: cd: getcwd");
		g_shell_sig = 1;
		return ;
	}
	g_shell_sig = 0;
}

void	ft_cd(t_shell *sh, char **argv)
{
	char	old_pwd[1024];
	char	*path;

	if (!validate_cd_args(argv))
		return ;
	if (getcwd(old_pwd, sizeof(old_pwd)) == NULL)
	{
		perror("minishell: cd: getcwd");
		g_shell_sig = 1;
		return ;
	}
	path = cd_get_path(sh, argv);
	if (path == NULL)
		return ;
	change_directory(sh, path, old_pwd);
}
