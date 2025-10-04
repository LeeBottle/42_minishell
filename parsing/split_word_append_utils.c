/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_word_append_utils.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: byeolee <byeolee@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 13:55:24 by ****              #+#    #+#             */
/*   Updated: 2025/10/04 17:16:36 by byeolee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	env_append(char **acc, t_token_list *list, char **parts)
{
	int	i;

	if (*acc)
	{
		append_expanded_val(acc, parts[0]);
		word_node(list, *acc);
		*acc = NULL;
	}
	else
	{
		if (*acc)
			free(*acc);
		*acc = ft_strdup(parts[0]);
	}
	i = 1;
	while (parts[i])
	{
		if (*parts[i])
			word_node(list, ft_strdup(parts[i]));
		i++;
	}
}

void	handle_unclosed_quote(char **acc)
{
	if (*acc)
	{
		free(*acc);
		*acc = NULL;
	}
	ft_putendl_fd("double quote error", 2);
}
