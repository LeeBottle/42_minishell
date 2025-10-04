/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cd2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: byeolee <byeolee@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 18:18:58 by byeolee           #+#    #+#             */
/*   Updated: 2025/09/27 18:24:45 by byeolee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static char	*get_env_value(t_shell *sh, char *key)
{
	int	i;
	int	key_len;

	i = 0;
	key_len = ft_strlen(key);
	if (!sh || !sh->envp || !key)
		return (NULL);
	while (sh->envp[i])
	{
		if (ft_strncmp(sh->envp[i], key, key_len) == 0 \
			&& sh->envp[i][key_len] == '=')
			return (sh->envp[i] + key_len + 1);
		i++;
	}
	return (NULL);
}

static char	*get_home_path(t_shell *sh)
{
	char	*path;

	path = get_env_value(sh, "HOME");
	if (path == NULL)
	{
		ft_putstr_fd("minishell: cd: HOME not set\n", 2);
		g_shell_sig = 1;
		return (NULL);
	}
	return (path);
}

static char	*get_oldpwd_path(t_shell *sh)
{
	char	*path;

	path = get_env_value(sh, "OLDPWD");
	if (path == NULL)
	{
		ft_putstr_fd("minishell: cd: OLDPWD not set\n", 2);
		g_shell_sig = 1;
		return (NULL);
	}
	ft_putendl_fd(path, 1);
	return (path);
}

char	*cd_get_path(t_shell *sh, char **argv)
{
	if (argv[1] == NULL || ft_strncmp(argv[1], "~", 2) == 0)
		return (get_home_path(sh));
	else if (ft_strncmp(argv[1], "-", 2) == 0)
		return (get_oldpwd_path(sh));
	else
		return (argv[1]);
}
